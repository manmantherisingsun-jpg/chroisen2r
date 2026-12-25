/*
 * the exact-source port for the web (Emscripten, wasm32).
 *
 *   node --import tsx tools/src/port-web.ts build [--jobs N]     # dist/port-web: the page, the engine, no game files
 *   node --import tsx tools/src/port-web.ts replay [--compare FILE]   # the same engine headless in Node: port/replays m1
 *   node --import tsx tools/src/port-web.ts serve [--port N]     # http://127.0.0.1:4174/ for local play
 *   node --import tsx tools/src/port-web.ts test [--touch] [--quick]   # headless browser: import, new game, save, reload
 *
 * The game code is the same matched C the other ports compile (tools/src/port-units.ts). wasm-ld has no objcopy step, so
 * tools/src/wasm-object.ts weakens and renames symbols in clang's objects. Wasm also checks every call's signature: a
 * unit that declares a function differently from the unit that defines it would trap where ARM passed a stale
 * register or ignored a result. The build reads both signatures from the objects and generates one adapter per
 * difference (out/port-web/adapters.c); signatures.json lists them all.
 *
 * Needs the matched objects (pnpm decomp:relink), Python 3, curl and tar. The first build downloads Emscripten 4.0.15
 * into out/web-toolchain (pinned SHA-256); its own ports system fetches SDL3, FreeType and zlib by pinned hash.
 */
import { execFile, execFileSync } from 'node:child_process'
import { createHash } from 'node:crypto'
import {
  cpSync,
  existsSync,
  mkdirSync,
  readFileSync,
  readdirSync,
  rmSync,
  statSync,
  writeFileSync
} from 'node:fs'
import { join, resolve } from 'node:path'
import {
  checkReplay,
  embeddedFiles,
  parseReplay,
  PORT_VERSION,
  type ReplayLine
} from './port-build.js'
import { launcherIcon } from './launcher-icon.js'
import {
  CLANG_MATCHED_FLAGS,
  DESKTOP_ONLY,
  portHostSources,
  portModFiles,
  narrowFunctions,
  portUnits,
  replayDifferences,
  TOUCH_DEFINES
} from './port-units.js'
import { serve } from './port-web-server.js'
import { testWeb } from './port-web-test.js'
import {
  FLAG_LOCAL,
  FLAG_WEAK,
  signatureKey,
  SYMTAB_DATA,
  SYMTAB_FUNCTION,
  WasmObject,
  type Signature
} from './wasm-object.js'

export const EMSDK_VERSION = '4.0.15'
const EMSDK_SHA256 = '35be7626493e3bd22860ee2177147f9bca3b6ff871edeab27c5b061a9ed9d23d'
const NDK_INCLUDE = 'vendor/android-ndk-r10e/platforms/android-9/arch-arm/usr/include'

const sha = (value: string | Buffer): string => createHash('sha256').update(value).digest('hex')

/** The pinned Emscripten SDK, downloaded and installed on first use. Returns its folder. */
export function toolchain(root: string): string {
  const tools = join(root, 'out/web-toolchain')
  const sdk = join(tools, `emsdk-${EMSDK_VERSION}`)
  const run = (command: string, args: string[]): void => {
    execFileSync(command, args, { cwd: root, stdio: 'inherit' })
  }
  if (!existsSync(join(sdk, 'emsdk.py'))) {
    const archive = join(tools, 'downloads', `emsdk-${EMSDK_VERSION}.tar.gz`)
    mkdirSync(join(tools, 'downloads'), { recursive: true })
    if (!existsSync(archive))
      run('curl', [
        '-fL',
        '--retry',
        '2',
        '-o',
        archive,
        `https://codeload.github.com/emscripten-core/emsdk/tar.gz/refs/tags/${EMSDK_VERSION}`
      ])
    if (sha(readFileSync(archive)) !== EMSDK_SHA256)
      throw new Error(`${archive}: checksum mismatch; delete it and try again`)
    run('tar', ['-xzf', archive, '-C', tools])
  }
  if (!existsSync(join(sdk, 'upstream/emscripten/emcc.py')))
    run('python3', [join(sdk, 'emsdk.py'), 'install', EMSDK_VERSION])
  if (!existsSync(join(sdk, '.emscripten')))
    run('python3', [join(sdk, 'emsdk.py'), 'activate', EMSDK_VERSION])
  return sdk
}

function emcc(root: string, sdk: string, args: string[]): Promise<string> {
  return new Promise((done, fail) => {
    execFile(
      'nice',
      ['-n', '19', join(sdk, 'upstream/emscripten/emcc'), ...args],
      {
        cwd: root,
        maxBuffer: 64 << 20,
        env: {
          ...process.env,
          EM_CONFIG: join(sdk, '.emscripten'),
          EMCC_CORES: '4',
          BINARYEN_CORES: '4'
        }
      },
      (error, stdout, stderr) => {
        if (error) fail(new Error(stderr || error.message))
        else done(stdout + stderr)
      }
    )
  })
}

async function runJobs<T>(
  items: T[],
  jobs: number,
  work: (item: T) => Promise<void>
): Promise<void> {
  let next = 0
  await Promise.all(
    Array.from({ length: Math.max(1, jobs) }, async () => {
      while (next < items.length) await work(items[next++])
    })
  )
}

/** An output is current when its recorded stamp matches and no input is newer. */
function fresh(output: string, inputs: string[], stamp: string): boolean {
  if (!existsSync(output) || !existsSync(`${output}.stamp`)) return false
  if (readFileSync(`${output}.stamp`, 'utf8') !== stamp) return false
  const time = statSync(output).mtimeMs
  return inputs.every((input) => statSync(input).mtimeMs <= time)
}

const headersIn = (root: string, dirs: string[]): string[] =>
  dirs.flatMap((dir) =>
    existsSync(join(root, dir))
      ? readdirSync(join(root, dir))
          .filter((name) => /\.(h|inc)$/.test(name))
          .map((name) => join(root, dir, name))
      : []
  )

/** jni.h and the log header from the NDK, without the rest of bionic's headers beside Emscripten's own. */
function compatHeaders(root: string, out: string): string {
  const include = join(out, 'include')
  mkdirSync(join(include, 'android'), { recursive: true })
  mkdirSync(join(include, 'sys'), { recursive: true })
  if (!existsSync(join(root, NDK_INCLUDE)))
    throw new Error(`${join(root, NDK_INCLUDE)} is missing: run the setup with your APK first`)
  for (const name of ['jni.h', 'android/log.h']) {
    const bytes = readFileSync(join(root, NDK_INCLUDE, name))
    const target = join(include, name)
    if (!existsSync(target) || !readFileSync(target).equals(bytes)) writeFileSync(target, bytes)
  }
  const cdefs = join(include, 'sys/cdefs.h')
  if (!existsSync(cdefs))
    writeFileSync(cdefs, '/* Generated: jni.h includes it and needs nothing from it. */\n')
  return include
}

/** Compile every matched unit (clang output kept as .raw.o) and load the objects. */
async function compileMatched(
  root: string,
  sdk: string,
  out: string,
  include: string,
  jobs: number
): Promise<LinkInput[]> {
  const units = portUnits(root)
  const dir = join(out, 'objs')
  mkdirSync(dir, { recursive: true })
  const flags = [
    '-O2',
    ...CLANG_MATCHED_FLAGS,
    '-fno-common',
    '-include',
    join(root, 'port/host/shim.h'),
    '-idirafter',
    include
  ]
  const headers = headersIn(root, ['decomp/include', 'decomp/module-28/zlib', 'port/host'])
  const failures: string[] = []
  let compiled = 0
  await runJobs(units, jobs, async (unit) => {
    const raw = join(dir, `${unit.tag}.raw.o`)
    const args = [...flags, ...unit.args]
    const narrow = narrowFunctions(readFileSync(join(root, unit.source), 'utf8'), unit.selected)
    const wrapper = narrow.length
      ? [
          '/* Generated by tools/src/port-web.ts. */',
          ...narrow.map((f) => `#define ${f.name} C2R_narrow_${f.name}`),
          `#include "${join(root, unit.source)}"`,
          ...narrow.map((f) => `#undef ${f.name}\n${f.thunk(f.name)}`),
          ''
        ].join('\n')
      : ''
    const source = wrapper ? join(dir, `${unit.tag}.wrap.c`) : unit.source
    if (wrapper) writeFileSync(source, wrapper)
    const stamp = sha(JSON.stringify([args, wrapper]))
    if (fresh(raw, [join(root, unit.source), ...headers], stamp)) return
    try {
      await emcc(root, sdk, [...args, '-c', source, '-o', raw])
      writeFileSync(`${raw}.stamp`, stamp)
      compiled++
    } catch (error) {
      const lines = String(error).split('\n')
      failures.push(
        `${unit.source}: ${lines
          .filter((l) => /error/i.test(l))
          .slice(0, 3)
          .join(' | ')}`
      )
    }
  })
  if (failures.length)
    throw new Error(
      `${String(failures.length)} units fail to compile:\n${failures.sort().join('\n')}`
    )
  console.log(`web: ${String(units.length)} matched units (${String(compiled)} compiled)`)
  return units.map((unit) => ({
    tag: unit.tag,
    weaken: unit.weaken,
    rename: unit.rename,
    path: join(dir, `${unit.tag}.o`),
    object: new WasmObject(readFileSync(join(dir, `${unit.tag}.raw.o`)))
  }))
}

const C_TYPES: Record<string, string> = {
  i32: 'int',
  i64: 'long long',
  f32: 'float',
  f64: 'double'
}

export interface Mismatch {
  name: string
  declared: Signature
  defined: Signature
}

/** The adapter a unit's differing declaration is linked to. */
export const adapterName = (m: Mismatch): string =>
  `C2R_sig_${m.name}__${[...m.declared.params, 'to', ...m.declared.results].join('_')}`

/**
 * One adapter: takes what the unit passes, calls the definition with its own signature. Arguments are matched by
 * position. A missing argument is 0 (ARM passed whatever the register held; tools/src/port-build.ts `sites` lists those
 * calls), an extra one is dropped, and a result the definition does not return is 0.
 */
export function adapterSource(m: Mismatch): string {
  const c = (type: string | undefined): string => (type ? (C_TYPES[type] ?? type) : 'void')
  const params = m.declared.params.map((type, i) => `${c(type)} a${String(i)}`).join(', ') || 'void'
  const args = m.defined.params
    .map((type, i) => (i < m.declared.params.length ? `(${c(type)})a${String(i)}` : '0'))
    .join(', ')
  const result = m.declared.results.at(0)
  const call = `C2R_target_${m.name}(${args});`
  const body = !result ? call : m.defined.results.length ? `return ${call}` : `${call} return 0;`
  return (
    `extern ${c(m.defined.results.at(0))} C2R_target_${m.name}(${m.defined.params.map(c).join(', ') || 'void'}) ` +
    `__asm__("${m.name}");\n${c(result)} ${adapterName(m)}(${params}) { ${body} }\n`
  )
}

export interface LinkInput {
  /** Name in reports (a matched unit's tag, or the host file). */
  tag: string
  weaken: string[]
  rename: [string, string][]
  path: string
  object: WasmObject
}

/**
 * Apply the port's symbol edits to the objects, then give every reference whose declared signature differs from
 * the linked definition its adapter. Host files go through the same check: they declare matched functions too.
 */
export function linkEdits(inputs: LinkInput[]): {
  mismatches: Map<string, Mismatch & { units: string[] }>
  commons: string[]
} {
  for (const { weaken, rename, object } of inputs) {
    for (const name of weaken) object.weaken(name)
    for (const [from, to] of rename) object.rename(from, to)
  }
  const definitions = new Map<string, Signature>()
  for (const weak of [true, false])
    for (const { object } of inputs)
      for (const symbol of object.defined(SYMTAB_FUNCTION))
        if (((symbol.flags & FLAG_WEAK) !== 0) === weak && symbol.signature)
          definitions.set(symbol.name, symbol.signature)
  const mismatches = new Map<string, Mismatch & { units: string[] }>()
  for (const { tag, object } of inputs) {
    const seen = new Set<string>()
    for (const symbol of [...object.symbols]) {
      if (symbol.kind !== SYMTAB_FUNCTION || !symbol.signature || seen.has(symbol.name)) continue
      if (symbol.flags & FLAG_LOCAL) continue
      const defined = definitions.get(symbol.name)
      if (!defined || signatureKey(defined) === signatureKey(symbol.signature)) continue
      seen.add(symbol.name)
      const mismatch = { name: symbol.name, declared: symbol.signature, defined }
      const adapter = adapterName(mismatch)
      const entry = mismatches.get(adapter) ?? { ...mismatch, units: [] }
      entry.units.push(tag)
      mismatches.set(adapter, entry)
      object.rename(symbol.name, adapter)
    }
  }
  return { mismatches, commons: mergeCommons(inputs.map((i) => i.object)) }
}

/**
 * Retail's globals are C common symbols (gcc -fcommon): several units may each have a tentative definition and the
 * linker keeps the largest, or the initialized one. Wasm has no common symbols, so every copy but that one is weak.
 */
function mergeCommons(objects: WasmObject[]): string[] {
  const copies = new Map<string, { object: WasmObject; size: number; zero: boolean }[]>()
  for (const object of objects)
    for (const symbol of object.defined(SYMTAB_DATA)) {
      const zero = object.segments[symbol.segment ?? 0]?.name.startsWith('.bss') ?? false
      const list = copies.get(symbol.name) ?? []
      list.push({ object, size: symbol.size ?? 0, zero })
      copies.set(symbol.name, list)
    }
  const merged: string[] = []
  for (const [name, list] of copies) {
    if (list.length < 2) continue
    if (list.filter((c) => !c.zero).length > 1)
      throw new Error(`${name}: ${String(list.length)} initialized definitions`)
    merged.push(name)
    const keep = [...list].sort((a, b) => Number(a.zero) - Number(b.zero) || b.size - a.size)[0]
    for (const copy of list) if (copy !== keep) copy.object.weaken(name)
  }
  return merged.sort()
}

export type Flavor = 'page' | 'headless'

const PAGE_DEFINES: Record<string, string[]> = {
  ...TOUCH_DEFINES,
  // The loop hands control back to the browser here (port/web/web-main.c).
  'port/host/backend-sdl3.c': ['SDL_Delay=c2r_web_delay', 'SDL_RenderPresent=c2r_web_present']
}

/** Compile the host for a flavor: the page (SDL3) or headless Node (no SDL, for the replays). */
async function compileHost(
  root: string,
  sdk: string,
  out: string,
  include: string,
  flavor: Flavor,
  jobs: number
): Promise<LinkInput[]> {
  const dir = join(out, `host-${flavor}`)
  mkdirSync(dir, { recursive: true })
  const flags = [
    '-O2',
    '-std=gnu11',
    '-Wall',
    '-Wextra',
    '-Wno-unused-parameter',
    '-Werror',
    '-Wno-error=experimental', // emcc says this about its SDL3 port when it first builds it
    '-D_GNU_SOURCE',
    `-DC2R_HOST_SDL=${flavor === 'page' ? '3' : '0'}`,
    `-DC2R_RELEASE_VERSION="${PORT_VERSION}-dev"`,
    '-DC2R_LAUNCHER=1',
    '-DC2R_APP_SHELL=1',
    '-DC2R_ENTITY_GUARD=1',
    '-Iport/host',
    '-Iport/launcher',
    '-Iport/app',
    '-Iport/recovered',
    '-Ithird_party/lua/src',
    '-Iport/web/compat',
    '-idirafter',
    include,
    '-include',
    'port/host/shim.h',
    '-sUSE_FREETYPE=1',
    '-sUSE_ZLIB=1',
    ...(flavor === 'page' ? ['--use-port=sdl3', '-DC2R_TOUCH_HOST=1'] : [])
  ]
  const sources = [
    ...portHostSources(root, DESKTOP_ONLY),
    ...(flavor === 'page' ? ['port/shared/touch-host.c', 'port/web/web-main.c'] : [])
  ]
  const embedded = embeddedFiles(root)
  const headers = headersIn(root, [
    'port/host',
    'port/launcher',
    'port/app',
    'port/mods',
    'port/web',
    'port/web/compat',
    'port/shared',
    'mods/api',
    'port/input'
  ])
  const raw = (source: string): string =>
    join(dir, `${source.replace(/\.c$/, '').replaceAll('/', '-')}.raw.o`)
  await runJobs(sources, jobs, async (source) => {
    const object = raw(source)
    const defines = flavor === 'page' ? (PAGE_DEFINES[source] ?? []) : []
    const args = [...flags, ...defines.map((define) => `-D${define}`)]
    const stamp = sha(JSON.stringify(args))
    if (fresh(object, [join(root, source), ...headers, ...embedded], stamp)) return
    await emcc(root, sdk, [...args, '-c', source, '-o', object])
    writeFileSync(`${object}.stamp`, stamp)
  })
  return sources.map((source) => ({
    tag: source,
    weaken: [],
    rename: [],
    path: raw(source).replace(/\.raw\.o$/, '.o'),
    object: new WasmObject(readFileSync(raw(source)))
  }))
}

export async function build(root: string, flavor: Flavor, jobs: number): Promise<string> {
  const sdk = toolchain(root)
  const out = join(root, 'out/port-web')
  mkdirSync(out, { recursive: true })
  const include = compatHeaders(root, out)
  const matched = await compileMatched(root, sdk, out, include, jobs)
  const inputs = [...matched, ...(await compileHost(root, sdk, out, include, flavor, jobs))]
  const { mismatches, commons } = linkEdits(inputs)
  for (const { path, object } of inputs) writeFileSync(path, object.bytes())
  const list = [...mismatches.values()].sort((a, b) => a.name.localeCompare(b.name))
  const adapters = join(out, 'adapters.c')
  writeFileSync(
    adapters,
    `/* Generated by tools/src/port-web.ts: signature adapters (see its header). */\n${list.map(adapterSource).join('')}`
  )
  writeFileSync(
    join(out, 'signatures.json'),
    JSON.stringify(
      {
        commons,
        adapters: list.map((m) => ({
          name: m.name,
          declared: signatureKey(m.declared),
          defined: signatureKey(m.defined),
          units: m.units
        }))
      },
      null,
      1
    )
  )
  console.log(
    `web: ${String(list.length)} signature adapters, ${String(commons.length)} merged commons`
  )
  await emcc(root, sdk, ['-O2', '-c', adapters, '-o', join(out, 'adapters.o')])
  const objects = join(out, `link-${flavor}.rsp`)
  writeFileSync(
    objects,
    [...inputs.map((input) => input.path), join(out, 'adapters.o')]
      .map((path) => `"${path}"`)
      .join('\n')
  )
  const program = join(out, flavor, 'chroisen2r.mjs')
  rmSync(join(out, flavor), { recursive: true, force: true })
  mkdirSync(join(out, flavor), { recursive: true })
  await emcc(root, sdk, [
    `@${objects}`,
    '-O2',
    '-sUSE_FREETYPE=1',
    '-sUSE_ZLIB=1',
    '-Wl,--wrap=MC_grpCreateOffScreenFrameBuffer',
    '-Wl,--fatal-warnings',
    '-sSTACK_SIZE=4194304',
    '-sALLOW_MEMORY_GROWTH=1',
    '-sINITIAL_MEMORY=134217728',
    '-sMAXIMUM_MEMORY=1073741824',
    '-sEXPORT_ES6=1',
    '-sMODULARIZE=1',
    '-sINVOKE_RUN=0',
    ...(flavor === 'headless'
      ? HEADLESS_LINK
      : [
          ...PAGE_LINK,
          ...portModFiles(root).flatMap((file) => ['--embed-file', `${file}@/${file}`])
        ]),
    '-o',
    program
  ])
  return program
}

const HEADLESS_LINK = [
  '-sENVIRONMENT=node',
  '-sEXIT_RUNTIME=1',
  '-sNODERAWFS=1',
  '-sEXPORTED_RUNTIME_METHODS=["callMain"]'
]
/** Only these functions can be on the stack when the loop yields (web-main.c), so only they are instrumented. */
const YIELDING = [
  'main',
  '__main_argc_argv',
  '__original_main',
  'C2R_port_main',
  'backend_loop',
  'backend_run',
  'c2r_web_delay',
  'c2r_web_present'
]
const PAGE_LINK = [
  '--use-port=sdl3',
  '-lidbfs.js',
  '-sENVIRONMENT=web',
  '-sASYNCIFY=1',
  `-sASYNCIFY_ONLY=${JSON.stringify(YIELDING)}`,
  '-sASYNCIFY_STACK_SIZE=65536',
  '-sEXPORTED_RUNTIME_METHODS=["callMain","ccall","FS","IDBFS"]',
  '-sINCOMING_MODULE_JS_API=["canvas","print","printErr","noInitialRun","onAbort","locateFile"]'
]

/**
 * port/replays m1 on the wasm engine in Node: a new game until SAVE, then a fresh engine that loads it. The checks
 * are the desktop replay's own. `compare` names a replay.json written by `port-build.ts replay`: every frame and
 * save hash must then be equal.
 */
function replay(root: string, program: string, compare: string | undefined): void {
  const out = join(root, 'out/port-web/replay')
  rmSync(out, { recursive: true, force: true })
  mkdirSync(join(out, 'saves'), { recursive: true })
  // A process per part: the engine writes to the real stdout and keeps its state in C globals.
  const runner =
    'const [program, ...args] = process.argv.slice(1)\n' +
    'process.exitCode = (await (await import(program)).default()).callMain(args)'
  const parts: ReplayLine[][] = []
  for (const script of ['port/replays/m1-new-game.txt', 'port/replays/m1-reload.txt']) {
    const args = ['--script', script, '--saves', join(out, 'saves'), '--out', out]
    const stdout = execFileSync(
      process.execPath,
      ['--input-type=module', '-e', runner, program, ...args],
      { cwd: root, encoding: 'utf8', stdio: ['ignore', 'pipe', 'inherit'] }
    )
    parts.push(parseReplay(stdout))
  }
  const failures = checkReplay(parts[0], parts[1])
  if (compare) failures.push(...replayDifferences(parts, compare, 'web'))
  writeFileSync(join(out, 'replay.json'), JSON.stringify({ program, parts, failures }, null, 1))
  if (failures.length) throw new Error(`web replay:\n${failures.join('\n')}`)
  console.log(
    `PASS web replay: ${String(parts.flat().length)} frames and saves${compare ? `, equal to ${compare}` : ''}`
  )
}

/** Everything the page needs, in dist/port-web: static files for any web server. */
function packagePage(root: string, program: string): string {
  const dist = join(root, 'dist/port-web')
  rmSync(dist, { recursive: true, force: true })
  mkdirSync(join(dist, 'licenses'), { recursive: true })
  for (const name of ['index.html', 'app.css', 'app.mjs', 'store.mjs', 'manifest.webmanifest'])
    cpSync(join(root, 'port/web', name), join(dist, name))
  for (const name of ['chroisen2r.mjs', 'chroisen2r.wasm'])
    cpSync(join(program, '..', name), join(dist, name))
  for (const size of [180, 192, 512])
    writeFileSync(join(dist, `icon-${String(size)}.png`), launcherIcon(size))
  const emscripten = join(toolchain(root), 'upstream/emscripten')
  const port = (name: string, match: RegExp): string => {
    const dir = join(emscripten, 'cache/ports', name)
    const found = readdirSync(dir).find((entry) => match.test(entry))
    if (!found) throw new Error(`${dir} has no ${String(match)}`)
    return join(dir, found)
  }
  const licenses: [string, string][] = [
    ['Emscripten', join(emscripten, 'LICENSE')],
    ['SDL3', join(port('sdl3', /^SDL-release-3/), 'LICENSE.txt')],
    ['FreeType', join(port('freetype', /^freetype-VER/), 'docs/FTL.TXT')],
    ['zlib', join(port('zlib', /^zlib-1/), 'LICENSE')],
    ['Lua', join(root, 'third_party/lua/LICENSE')]
  ]
  for (const [name, source] of licenses) cpSync(source, join(dist, 'licenses', `${name}.txt`))
  writeFileSync(
    join(dist, 'licenses/index.txt'),
    'This page includes these libraries. Each licence is in the file named after it in this folder.\n\n' +
      licenses.map(([name]) => `${name}.txt\n`).join('')
  )
  checkPage(dist)
  return dist
}

/** The page must hold only what packagePage puts there: no APK, no extracted game file. */
export function checkPage(dist: string): void {
  const allowed =
    /^(index\.html|app\.css|(app|store|chroisen2r)\.mjs|manifest\.webmanifest|chroisen2r\.wasm|icon-(180|192|512)\.png|licenses\/\w+\.txt)$/
  const extra = readdirSync(dist, { recursive: true, withFileTypes: true })
    .filter((entry) => !entry.isDirectory())
    .map((entry) => join(entry.parentPath, entry.name).slice(dist.length + 1))
    .filter((name) => !allowed.test(name))
  if (extra.length) throw new Error(`Unexpected files in ${dist}: ${extra.join(', ')}`)
}

async function main(args: string[]): Promise<void> {
  const value = (name: string): string | undefined =>
    args.includes(name) ? args[args.indexOf(name) + 1] : undefined
  const root = process.cwd()
  const jobs = Number(value('--jobs') ?? 4)
  // Before the big Emscripten download, not after it.
  if ((args[0] === 'build' || args[0] === 'replay') && !existsSync(join(root, 'out/relink/units')))
    throw new Error('out/relink/units is missing: run `pnpm decomp:relink` first')
  if (args[0] === 'build') console.log(packagePage(root, await build(root, 'page', jobs)))
  else if (args[0] === 'replay')
    replay(root, await build(root, 'headless', jobs), value('--compare'))
  else if (args[0] === 'serve') {
    const page = join(root, 'dist/port-web')
    if (!existsSync(join(page, 'index.html')))
      throw new Error(`${page} is missing: run port:web:build first`)
    const { url } = await serve(page, Number(value('--port') ?? 4174))
    console.log(url)
  } else if (args[0] === 'test')
    await testWeb(root, resolve(value('--apk') ?? 'inputs/original/chroisen2-1.0.6.apk'), {
      touch: args.includes('--touch'),
      quick: args.includes('--quick'),
      webkit: args.includes('--webkit')
    })
  else {
    console.error('usage: port-web.ts build|replay|serve|test [--jobs N] [--port N]')
    process.exitCode = 2
  }
}

if (process.argv[1] && resolve(process.argv[1]) === resolve(import.meta.filename))
  main(process.argv.slice(2)).catch((error: unknown) => {
    console.error(error instanceof Error ? error.message : error)
    process.exitCode = 1
  })
