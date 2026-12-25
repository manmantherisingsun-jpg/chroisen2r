/*
 * `port-web.ts test`. A headless browser opens dist/port-web, chooses the user's APK, plays the
 * port/replays scripts through real clicks or touches on the canvas (new game, opening, walk, SAVE), reloads the
 * page and loads the saved slot. Screenshots and test.json go to out/port-web/test/.
 *
 * --touch uses touches instead of the mouse, and ends with two thumbs at once. --quick stops at the title and checks
 * only the page: import, storage, export and import of saves.
 *
 * The browser is Playwright's Chromium, or the program in C2R_CHROMIUM. --webkit uses Playwright's WebKit (Safari's
 * engine), or the program in C2R_WEBKIT. Nothing opens on screen.
 */
import assert from 'node:assert/strict'
import { createHash } from 'node:crypto'
import { mkdirSync, readFileSync, rmSync, writeFileSync } from 'node:fs'
import { join } from 'node:path'
import type { Page } from 'playwright'
import { serve } from './port-web-server.js'

/** The game's screen in the replay scripts. A viewport this size makes canvas and script coordinates equal. */
const VIEW = { width: 800, height: 480 }

interface Command {
  verb: string
  numbers: number[]
  name: string
}
export function parseScript(text: string): Command[] {
  return text
    .split('\n')
    .filter((line) => line.trim() && !line.startsWith('#'))
    .map((line) => {
      const [verb, ...rest] = line.trim().split(/\s+/)
      return { verb, numbers: rest.map(Number), name: rest[0] ?? '' }
    })
}

const sha = (bytes: Buffer | Uint8Array): string => createHash('sha256').update(bytes).digest('hex')
const ticks = (page: Page): Promise<number> =>
  page.evaluate<number>('globalThis.chroisen2r.module._c2r_web_ticks()')
const save = async (page: Page, name: string): Promise<Buffer | undefined> => {
  const bytes = await page.evaluate<number[] | null>(
    `(() => { try { return [...globalThis.chroisen2r.FS.readFile('/data/saves/${name}')] } catch { return null } })()`
  )
  return bytes ? Buffer.from(bytes) : undefined
}

export async function testWeb(
  root: string,
  apk: string,
  { touch, quick, webkit }: { touch: boolean; quick: boolean; webkit: boolean }
): Promise<void> {
  const engines = await import('playwright')
  if (webkit && touch)
    throw new Error('--touch needs Chromium: only it can send two touches at once')
  const kind = `${webkit ? '-webkit' : ''}${touch ? '-touch' : ''}${quick ? '-quick' : ''}`
  const out = join(root, 'out/port-web', `test${kind}`)
  rmSync(out, { recursive: true, force: true })
  mkdirSync(out, { recursive: true })
  const { server, url } = await serve(join(root, 'dist/port-web'), 0)
  const browser = webkit
    ? await engines.webkit.launch({ headless: true, executablePath: process.env.C2R_WEBKIT })
    : await engines.chromium.launch({
        headless: true,
        executablePath: process.env.C2R_CHROMIUM,
        args: ['--no-sandbox', '--autoplay-policy=user-gesture-required']
      })
  const log: string[] = []
  const requests: string[] = []
  const shots: Record<string, string> = {}
  const saves: Record<string, string> = {}
  try {
    const context = await browser.newContext({ viewport: VIEW, hasTouch: touch, isMobile: touch })
    const page = await context.newPage()
    page.on('console', (message) => log.push(message.text()))
    page.on('pageerror', (error) => log.push(`PAGE ERROR ${error.stack ?? error.message}`))
    page.on('request', (request) => {
      if (!request.url().startsWith('blob:')) requests.push(`${request.method()} ${request.url()}`)
    })
    const devtools = touch ? await context.newCDPSession(page) : undefined
    const press = async (type: 'Start' | 'End', x: number, y: number): Promise<void> => {
      if (touch)
        await devtools?.send('Input.dispatchTouchEvent', {
          type: `touch${type}`,
          touchPoints: type === 'Start' ? [{ x, y }] : []
        })
      else if (type === 'Start') {
        await page.mouse.move(x, y)
        await page.mouse.down()
      } else await page.mouse.up()
    }
    const wait = async (count: number): Promise<void> => {
      const target = (await ticks(page)) + count
      const deadline = Date.now() + 30_000 + count * 200
      while ((await ticks(page)) < target) {
        if (Date.now() > deadline)
          throw new Error(`the game stopped ticking\n${log.slice(-10).join('\n')}`)
        await page.waitForTimeout(20)
      }
    }
    const shot = async (name: string): Promise<void> => {
      const bytes = await page.screenshot({ path: join(out, `${name}.png`) })
      shots[name] = sha(bytes)
      console.log(`shot ${name} (tick ${String(await ticks(page).catch(() => -1))})`)
    }
    const play = async (script: string, until?: string): Promise<void> => {
      for (const { verb, numbers, name } of parseScript(readFileSync(join(root, script), 'utf8'))) {
        const [a, b, c] = numbers
        if (verb === 'tick') await wait(a)
        else if (verb === 'tap' || verb === 'hold') {
          await press('Start', a, b)
          await wait(c ?? (verb === 'tap' ? 2 : 30))
          await press('End', a, b)
        } else if (verb === 'shot') {
          await shot(name)
          if (name === until) return
        } else if (verb === 'hash') {
          const bytes = await save(page, name)
          saves[`${name} at ${String(await ticks(page))}`] = bytes ? sha(bytes) : 'missing'
        } else throw new Error(`port-web test: script command ${verb}`)
      }
    }
    /** One thumb holds the d-pad while the other presses attack: both must reach the game. */
    const twoThumbs = async (): Promise<void> => {
      const send = (
        type: string,
        touchPoints: { x: number; y: number; id: number }[]
      ): Promise<unknown> =>
        devtools?.send('Input.dispatchTouchEvent', { type, touchPoints } as never) ??
        Promise.resolve()
      const pad = { x: 169, y: 375, id: 1 }
      await send('touchStart', [pad])
      await wait(20)
      await shot('30-walking')
      await send('touchStart', [pad, { x: 730, y: 410, id: 2 }])
      await wait(4)
      await shot('31-walking-and-attack')
      await send('touchEnd', [pad])
      await wait(20)
      await shot('32-still-holding')
      await send('touchEnd', [])
      await wait(5)
    }
    const open = async (): Promise<void> => {
      await page.goto(url)
      await page.waitForFunction("!document.querySelector('#choose').disabled")
    }

    await open()
    await page.screenshot({ path: join(out, '00-page.png'), fullPage: true })
    const wrong = page.waitForEvent('filechooser')
    await page.click('#choose')
    await (await wrong).setFiles(join(root, 'package.json'))
    await page.waitForFunction(
      "document.querySelector('#status').textContent.includes('not the original')"
    )
    const chooser = page.waitForEvent('filechooser')
    await page.click('#choose')
    await (await chooser).setFiles(apk)
    await page.waitForFunction("!document.querySelector('#play').disabled", undefined, {
      timeout: 60_000
    })
    await page.click('#play')
    await page.waitForFunction('globalThis.chroisen2r?.module._c2r_web_ticks() > 0', undefined, {
      timeout: 60_000
    })
    await play('port/replays/m1-new-game.txt', quick ? '03-main-menu' : undefined)
    const kept = quick ? 'option.dat' : 'save0.dat'
    const saved = await save(page, kept)
    assert.ok(saved?.length, `the game wrote ${kept}`)

    // A new page load: only what reached the browser's storage is left.
    await open()
    assert.equal(
      await page.locator('#play').isEnabled(),
      true,
      'the APK is still there after a reload'
    )
    await page.click('#play')
    await page.waitForFunction('globalThis.chroisen2r?.module._c2r_web_ticks() > 0', undefined, {
      timeout: 60_000
    })
    assert.equal(sha((await save(page, kept)) ?? Buffer.alloc(0)), sha(saved), 'the save survived')
    if (!quick) {
      await play('port/replays/m1-reload.txt')
      assert.notEqual(
        shots['23-reloaded-field'],
        shots['22-reload-slots'],
        'the saved field was drawn'
      )
      if (touch) await twoThumbs()
    }
    const audio = log.find((line) => line.startsWith('SDL3 ')) ?? ''

    // Export from the page (the engine's own archive code), after another reload.
    await open()
    const download = page.waitForEvent('download')
    await page.click('#export')
    const zip = join(out, 'saves.zip')
    await (await download).saveAs(zip)
    const imported = page.waitForEvent('filechooser')
    await page.waitForFunction("!document.querySelector('#import').disabled")
    await page.click('#import')
    await (await imported).setFiles(zip)
    await page.waitForFunction("/^Imported/.test(document.querySelector('#status').textContent)")
    const importMessage = await page.textContent('#status')

    const outside = requests.filter((r) => !r.startsWith(`GET ${url}`))
    assert.deepEqual(outside, [], 'the page talks to its own server only, and only reads')
    const errors = log.filter((line) => /PAGE ERROR|signal|Aborted|unreachable/.test(line))
    assert.deepEqual(errors, [])
    writeFileSync(
      join(out, 'test.json'),
      JSON.stringify({ touch, shots, saves, audio, importMessage, requests, log }, null, 1)
    )
    console.log(
      `PASS web ${webkit ? 'WebKit ' : ''}${touch ? 'touch' : 'mouse'}: ${audio}; ${String(importMessage)}`
    )
  } catch (error) {
    writeFileSync(join(out, 'failure.json'), JSON.stringify({ requests, log }, null, 1))
    throw error
  } finally {
    await browser.close()
    server.close()
  }
}
