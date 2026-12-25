/* the web page around the engine. It keeps the player's APK and saves in this browser, and starts the
   engine (chroisen2r.mjs) with the same arguments the desktop launcher uses. Nothing is sent anywhere. */
import createEngine from './chroisen2r.mjs'
import { hasApk as storedApk, readApk, removeApk, writeApk } from './store.mjs'

/* The one supported original: Chroisen 2 1.0.6 (port/launcher/import.c checks the same hash). */
const APK_SHA256 = 'c439a0f488a1ae4f8a531b79c230999383abeb551df05014d6731edf3b3aaf8e'
const DATA = '/data'
const APK = '/chroisen2.apk'

const $ = (id) => document.getElementById(id)
const buttons = ['play', 'choose', 'remove', 'export', 'import'].map($)
let hasApk = false
let running = false

function status(text) {
  $('status').textContent = text
}
function refresh(busy = false) {
  for (const button of buttons) button.disabled = busy
  if (!hasApk) $('play').disabled = $('remove').disabled = true
}

/** Ask for one file. Resolves to undefined when the player cancels. */
function pick(accept) {
  return new Promise((done) => {
    const input = document.createElement('input')
    input.type = 'file'
    if (accept) input.accept = accept
    input.hidden = true
    input.addEventListener('change', () => done(input.files[0]), { once: true })
    input.addEventListener('cancel', () => done(undefined), { once: true })
    document.body.append(input)
    input.click()
    input.remove()
  })
}

function download(name, bytes) {
  const link = document.createElement('a')
  link.href = URL.createObjectURL(new Blob([bytes], { type: 'application/zip' }))
  link.download = name
  link.click()
  setTimeout(() => URL.revokeObjectURL(link.href), 60_000)
}

/** A fresh engine with the saved data folder mounted. Each run gets its own; C globals never carry over. */
async function engine(options = {}) {
  const lines = []
  const say = (line) => {
    lines.push(line)
    console.log(line)
  }
  const module = await createEngine({ noInitialRun: true, print: say, printErr: say, ...options })
  const { FS } = module
  FS.mkdir(DATA)
  /* autoPersist copies a file to IndexedDB as soon as the game closes it. */
  FS.mount(module.IDBFS, { autoPersist: true }, DATA)
  const sync = (load) =>
    new Promise((done, fail) => FS.syncfs(load, (error) => (error ? fail(error) : done())))
  await sync(true)
  if (!FS.analyzePath(`${DATA}/saves`).exists) FS.mkdir(`${DATA}/saves`)
  return { module, FS, lines, flush: () => sync(false) }
}

async function chooseApk() {
  const file = await pick('.apk,application/vnd.android.package-archive,application/octet-stream')
  if (!file) return
  refresh(true)
  status('Checking the APK…')
  try {
    if (!globalThis.crypto?.subtle) throw new Error('This page must be opened over https.')
    const bytes = await file.arrayBuffer()
    const digest = await crypto.subtle.digest('SHA-256', bytes)
    const hash = Array.from(new Uint8Array(digest), (b) => b.toString(16).padStart(2, '0')).join('')
    if (hash !== APK_SHA256)
      throw new Error('That is not the original Chroisen 2 1.0.6 APK. Repacked copies do not work.')
    await writeApk(bytes)
    hasApk = true
    /* Ask the browser not to evict the APK and the saves when space runs low. */
    await navigator.storage?.persist?.()
    status('Ready to play.')
  } catch (error) {
    status(error.message)
  }
  refresh()
}

function play() {
  /* One tab at a time: two games would overwrite each other's saves. */
  if (!navigator.locks) return start()
  return navigator.locks.request('chroisen2r-play', { ifAvailable: true }, (lock) => {
    if (lock) return start()
    status('The game is already open in another tab.')
    return undefined
  })
}

async function start() {
  if (running) return
  running = true
  refresh(true)
  status('Starting…')
  const canvas = document.createElement('canvas')
  canvas.id = 'canvas'
  canvas.tabIndex = 0
  canvas.addEventListener('contextmenu', (event) => event.preventDefault())
  $('game').replaceChildren(canvas)
  let wake
  const keepAwake = async () => {
    if (document.visibilityState === 'visible')
      wake = await navigator.wakeLock?.request('screen').catch(() => undefined)
  }
  let restart = false
  try {
    const apk = await readApk()
    if (!apk) throw new Error('The APK is missing. Choose it again.')
    let ended
    const finished = new Promise((done, fail) => {
      ended = { done, fail }
    })
    const { module, FS, lines, flush } = await engine({
      canvas,
      gameEnded: (code, again) => ended.done({ code, again }),
      onAbort: (reason) => ended.fail(new Error(`The game stopped: ${reason}`)),
      shareFile: (path) => download(path.split('/').pop(), FS.readFile(path)),
      pickFile: async () => {
        const file = await pick('.zip,application/zip')
        if (file) FS.writeFile('/import.zip', new Uint8Array(await file.arrayBuffer()))
        module.ccall('c2r_web_picked', null, ['string'], [file ? '/import.zip' : ''])
      }
    })
    FS.writeFile(APK, new Uint8Array(apk), { canOwn: true })
    $('manager').hidden = true
    $('game').hidden = false
    canvas.focus()
    void keepAwake()
    document.addEventListener('visibilitychange', keepAwake)
    let refused = false
    const failed = (event) => {
      const reason = event.error ?? event.reason
      /* A browser feature said no, for example sound without an audio device. The game goes on. */
      if (reason instanceof DOMException) {
        event.preventDefault()
        if (!refused) console.warn(reason)
        refused = true
      } else ended.fail(reason ?? new Error('The game stopped'))
    }
    addEventListener('error', failed)
    addEventListener('unhandledrejection', failed)
    globalThis.chroisen2r = { module, FS, lines } /* for tools/src/port-web-test.ts and the console */
    try {
      const code = module.callMain([
        '--apk',
        APK,
        '--saves',
        `${DATA}/saves`,
        '--out',
        '/frames',
        '--scale-mode',
        'letterbox,linear'
      ])
      /* main normally gives control back while it waits; a number means it already returned. */
      if (code) ended.done({ code, again: false })
      const result = await finished
      restart = result.again !== 0 && result.again !== false
      if (result.code) throw new Error(lines.at(-1) ?? 'The game could not start.')
      status('Ready to play.')
    } finally {
      removeEventListener('error', failed)
      removeEventListener('unhandledrejection', failed)
      await flush()
    }
  } catch (error) {
    console.error(error)
    status(error.message)
  } finally {
    document.removeEventListener('visibilitychange', keepAwake)
    await wake?.release()
    delete globalThis.chroisen2r
    $('game').hidden = true
    $('game').replaceChildren()
    $('manager').hidden = false
    running = false
    refresh()
  }
  if (restart) await start()
}

/** Run one of the engine's own save commands (port/app/app-cli.c) and return its last line. */
async function command(args, prepare) {
  const { module, FS, lines, flush } = await engine()
  await prepare?.(FS)
  const code = module.callMain([...args, '--data', DATA])
  await flush()
  const message = (lines.at(-1) ?? '').replace(/^(ok|error): /, '')
  if (code) throw new Error(message || 'That did not work.')
  return { message, FS }
}

async function exportSaves() {
  refresh(true)
  try {
    const { message, FS } = await command(['--app-export-saves'])
    const name = FS.readdir(`${DATA}/exports`)
      .filter((file) => file.endsWith('.zip'))
      .sort()
      .at(-1)
    if (!name) throw new Error(message)
    download(name, FS.readFile(`${DATA}/exports/${name}`))
    status(`Exported ${name}.`)
  } catch (error) {
    status(error.message)
  }
  refresh()
}

async function importSaves() {
  const file = await pick('.zip,application/zip')
  if (!file) return
  refresh(true)
  try {
    const bytes = new Uint8Array(await file.arrayBuffer())
    const { message } = await command(['--app-import-saves', '/import.zip'], (FS) =>
      FS.writeFile('/import.zip', bytes)
    )
    status(message)
  } catch (error) {
    status(error.message)
  }
  refresh()
}

async function remove() {
  if (!confirm('Remove the game files from this browser? Your saves stay.')) return
  await removeApk()
  hasApk = false
  status('Game files removed. Your saves are still here.')
  refresh()
}

$('play').addEventListener('click', play)
$('choose').addEventListener('click', chooseApk)
$('remove').addEventListener('click', remove)
$('export').addEventListener('click', exportSaves)
$('import').addEventListener('click', importSaves)
try {
  hasApk = await storedApk()
  status(hasApk ? 'Ready to play.' : 'Choose your APK to start.')
} catch {
  status('This browser does not allow storage here. Leave private browsing and try again.')
}
refresh()
