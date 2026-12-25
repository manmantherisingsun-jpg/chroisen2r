/*
 * node:test checks for the clang port targets: tools/src/wasm-object.ts, tools/src/port-units.ts, tools/src/port-web.ts
 * and tools/src/port-ios.ts. The wasm object is built by hand; no compiler, matched object or APK is read.
 */
import assert from 'node:assert/strict'
import { spawnSync } from 'node:child_process'
import { existsSync, mkdirSync, mkdtempSync, readFileSync, rmSync, writeFileSync } from 'node:fs'
import { tmpdir } from 'node:os'
import { join } from 'node:path'
import { test } from 'node:test'
import { DEVICE_SCRIPT } from './port-ios-test.js'
import { buildScript, unitWrapper } from './port-ios.js'
import { GAME_ZLIB, narrowFunctions, replayDifferences, type PortUnit } from './port-units.js'
import { serve } from './port-web-server.js'
import { parseScript } from './port-web-test.js'
import { adapterSource, checkPage, linkEdits } from './port-web.js'
import { FLAG_WEAK, SYMTAB_DATA, SYMTAB_FUNCTION, uleb, WasmObject } from './wasm-object.js'

const name = (value: string): number[] => [value.length, ...Buffer.from(value)]
const list = (...items: number[][]): number[] => [items.length, ...items.flat()]
const section = (id: number, body: number[]): number[] => [id, ...uleb(body.length), ...body]
const [I32, I64] = [0x7f, 0x7e]

/** `callee` is imported with `declared` parameters, `defined` is defined with `own`, `flag` is 4 bytes of data. */
function object(
  callee: string,
  declared: number[],
  defined: string,
  own: number[],
  segment = '.bss.flag'
): WasmObject {
  return new WasmObject(
    Buffer.from([
      ...[0, 0x61, 0x73, 0x6d, 1, 0, 0, 0],
      ...section(
        1,
        list([0x60, declared.length, ...declared, 0], [0x60, own.length, ...own, 1, I32])
      ),
      ...section(2, list([...name('env'), ...name(callee), 0, 0])),
      ...section(3, list([1])),
      ...section(10, list([4, 0, 0x41, 7, 0x0b])),
      ...section(0, [
        ...name('linking'),
        2,
        ...section(5, list([...name(segment), 2, 0])),
        ...section(
          8,
          list(
            [SYMTAB_FUNCTION, 0x10, 0],
            [SYMTAB_FUNCTION, 0, 1, ...name(defined)],
            [SYMTAB_DATA, 0, ...name('flag'), 0, 0, 4]
          )
        )
      ])
    ])
  )
}

void test('a wasm object keeps every byte until a symbol is edited, and edits survive a round trip', () => {
  const original = object('Draw', [I32], 'Touch', [I32, I32])
  assert.deepEqual(new WasmObject(original.bytes()).bytes(), original.bytes())
  assert.deepEqual(original.undefinedFunctions()[0]?.signature, { params: ['i32'], results: [] })
  original.rename('Draw', 'C2R_orig_Draw')
  original.rename('Touch', 'Tap')
  original.weaken('Tap')
  const edited = new WasmObject(original.bytes())
  assert.deepEqual(
    edited.symbols.map((s) => s.name),
    ['C2R_orig_Draw', 'Tap', 'flag']
  )
  assert.equal(edited.symbols[1].flags & FLAG_WEAK, FLAG_WEAK)
  assert.throws(() => new WasmObject(Buffer.from('not wasm at all')), /not a wasm object/)
})

void test('a call that disagrees with its definition goes through an adapter; equal calls stay direct', () => {
  const input = (tag: string, o: WasmObject): Parameters<typeof linkEdits>[0][number] => ({
    tag,
    weaken: [],
    rename: [],
    path: '',
    object: o
  })
  const caller = object('Touch', [I64], 'Caller', [])
  const definer = object('Caller', [], 'Touch', [I32, I32])
  const { mismatches, commons } = linkEdits([input('caller', caller), input('definer', definer)])
  assert.equal(mismatches.size, 2) // the result `Caller` returns is unused by its declaration, also a mismatch
  const touch = [...mismatches.values()].find((m) => m.name === 'Touch')
  assert.ok(touch)
  assert.deepEqual(touch.units, ['caller'])
  assert.match(caller.symbols[0].name, /^C2R_sig_Touch__i64_to/)
  // The missing second argument is 0, the 64-bit one is cut to the definition's word.
  assert.match(adapterSource(touch), /C2R_target_Touch\(\(int\)a0, 0\)/)
  assert.deepEqual(commons, ['flag'])
  assert.equal([caller, definer].filter((o) => o.symbols[2].flags & FLAG_WEAK).length, 1)
  assert.throws(
    () =>
      linkEdits(
        [1, 2].map((i) => input(String(i), object('X', [], `f${String(i)}`, [], '.data.flag')))
      ),
    /initialized definitions/
  )
})

void test('definitions with byte or halfword parameters or results get a word-sized thunk', () => {
  const source = `#include "x.h"
/* _Bool Commented(short a) { */
_Bool IsOpen(intptr_t  value) { return value != -1; }
void Plain(int a, char *text) { if (a) { Other(a); } }
extern short Declared(short a);
void SetArea(short x, unsigned short y, Byte kind, const char *label)
{ }`
  const thunks = narrowFunctions(source, ['Commented', 'IsOpen', 'Plain', 'Declared', 'SetArea'])
  assert.deepEqual(
    thunks.map((f) => f.thunk(f.name)),
    [
      'int IsOpen(intptr_t a0) { return C2R_narrow_IsOpen(a0); }',
      'void SetArea(int a0, int a1, int a2, const char *a3) { C2R_narrow_SetArea(a0, a1, a2, a3); }'
    ]
  )
})

void test('the iOS wrapper renames, weakens and defines before it includes the unit', () => {
  const unit: PortUnit = {
    source: 'matching/a.c',
    tag: '001-a',
    args: ['-DMODE=2', '-w'],
    weaken: ['Copy'],
    rename: [
      ['crc32', 'C2R_game_crc32'],
      ['IsOpen', 'C2R_orig_IsOpen']
    ],
    selected: ['IsOpen']
  }
  const lines = unitWrapper(unit, '_Bool IsOpen(int a) { return a; }').split('\n')
  const include = lines.indexOf('#include "../../matching/a.c"')
  for (const line of [
    '#define MODE 2',
    '#define crc32 C2R_game_crc32',
    '#define IsOpen C2R_narrow_IsOpen',
    '#pragma weak Copy'
  ])
    assert.ok(lines.indexOf(line) >= 0 && lines.indexOf(line) < include, line)
  assert.ok(
    lines.indexOf('int C2R_orig_IsOpen(int a0) { return C2R_narrow_IsOpen(a0); }') > include
  )
  assert.throws(() => unitWrapper({ ...unit, args: ['-O0'] }, ''), /unsupported argument/)
})

void test('the page folder may hold only the built files', () => {
  const dist = mkdtempSync(join(tmpdir(), 'c2r-page-'))
  try {
    mkdirSync(join(dist, 'licenses'))
    for (const file of ['index.html', 'chroisen2r.wasm', 'licenses/SDL3.txt'])
      writeFileSync(join(dist, file), '')
    checkPage(dist)
    writeFileSync(join(dist, 'chroisen2-1.0.6.apk'), '')
    assert.throws(() => {
      checkPage(dist)
    }, /chroisen2-1\.0\.6\.apk/)
  } finally {
    rmSync(dist, { recursive: true, force: true })
  }
})

void test('replay rows are compared by name, value and tick', () => {
  const dir = mkdtempSync(join(tmpdir(), 'c2r-replay-'))
  try {
    const line = { kind: 'shot' as const, name: '01-title', value: 'dacf719a', tick: 100 }
    const receipt = join(dir, 'replay.json')
    writeFileSync(receipt, JSON.stringify({ parts: [{ lines: [line] }] }))
    assert.deepEqual(replayDifferences([[line]], receipt, 'web'), [])
    assert.equal(replayDifferences([[{ ...line, tick: 101 }]], receipt, 'web').length, 1)
    assert.equal(replayDifferences([[]], receipt, 'web').length, 2)
  } finally {
    rmSync(dir, { recursive: true, force: true })
  }
  assert.deepEqual(parseScript('# note\ntap 400 300\n\nshot 01-title'), [
    { verb: 'tap', numbers: [400, 300], name: '400' },
    { verb: 'shot', numbers: [NaN], name: '01-title' }
  ])
  assert.ok(GAME_ZLIB.test('inflate_table') && !GAME_ZLIB.test('GetItCount'))
})

void test('the local server answers broken and outside addresses without stopping', async (t) => {
  const directory = mkdtempSync(join(tmpdir(), 'c2r-serve-'))
  t.after(() => rmSync(directory, { recursive: true, force: true }))
  writeFileSync(join(directory, 'index.html'), 'page')
  const { server, url } = await serve(directory, 0)
  t.after(() => server.close())
  assert.equal((await fetch(`${url}%`)).status, 400)
  assert.equal((await fetch(`${url}..%2f..%2fetc%2fpasswd`)).status, 404)
  assert.equal(await (await fetch(url)).text(), 'page')
})

void test('the iOS build keeps Xcode derived data inside its own folder', () => {
  for (const device of [false, true]) {
    const sdk = device ? 'iphoneos' : 'iphonesimulator'
    const lines = buildScript('my work/ios', '.', { device, jobs: 3 }).split('\n')
    // Xcode gets a home folder in the work folder, as an absolute path, before the first cmake call.
    const home = lines.indexOf(`export CFFIXED_USER_HOME="$(cd 'my work/ios/xcode-home' && pwd)"`)
    assert.ok(home > lines.indexOf("mkdir -p 'my work/ios/xcode-home'"))
    assert.ok(home < lines.findIndex((line) => line.startsWith('cmake ')))
    assert.ok(
      lines.some((line) =>
        /^cmake --build .* -- -quiet -jobs 3 CODE_SIGNING_ALLOWED=NO /.test(line)
      )
    )
    // Every file the script names is in the work folder.
    const written = [...lines.join('\n').matchAll(/(?:> |-B |-S |mkdir -p )'([^']+)'/g)]
    assert.ok(written.length >= 5)
    for (const match of written) assert.ok(match[1].startsWith('my work/ios/'), match[1])
    assert.equal(
      lines.at(-1),
      `echo BUILT 'my work/ios/build-${sdk}/Release-${sdk}/Chroisen2R.app'`
    )
  }
})

void test('a failed iOS test run leaves no APK and no booted simulator', () => {
  const folder = mkdtempSync(join(tmpdir(), 'port-ios-test-'))
  try {
    // Stands in for Xcode's xcrun: records each call, and the app install fails.
    mkdirSync(join(folder, 'bin'))
    writeFileSync(
      join(folder, 'bin/xcrun'),
      '#!/bin/bash\necho "$*" >> "$C2R_CALLS"\ncase "$*" in *" create "*) echo FAKE-ID;; *" install "*) exit 1;; esac\n',
      { mode: 0o755 }
    )
    mkdirSync(join(folder, 'work'))
    writeFileSync(join(folder, 'work/chroisen2.apk'), 'not a real one')
    const calls = join(folder, 'calls')
    const run = spawnSync('bash', ['-s'], {
      cwd: join(folder, 'work'),
      input: DEVICE_SCRIPT,
      encoding: 'utf8',
      env: {
        ...process.env,
        PATH: `${join(folder, 'bin')}:${process.env.PATH ?? ''}`,
        C2R_CALLS: calls
      }
    })
    assert.equal(run.status, 1)
    assert.ok(!run.stdout.includes('@@done'))
    assert.ok(!existsSync(join(folder, 'work/chroisen2.apk')))
    const lines = readFileSync(calls, 'utf8').trim().split('\n')
    assert.match(lines.at(-2) ?? '', / uninstall FAKE-ID io\.github\.chroisen2r\.port$/)
    assert.match(lines.at(-1) ?? '', / shutdown FAKE-ID$/)
    // Only the test's own device set is used for devices.
    for (const line of lines)
      if (!/^simctl list (runtimes|devicetypes)$/.test(line))
        assert.ok(line.startsWith(`simctl --set ${join(folder, 'work')}/sims `), line)
  } finally {
    rmSync(folder, { recursive: true, force: true })
  }
})

void test('the iOS test run makes no sound on the Mac', () => {
  const silent = DEVICE_SCRIPT.indexOf('\nexport SIMCTL_CHILD_SDL_AUDIO_DRIVER=dummy\n')
  assert.ok(silent > 0 && silent < DEVICE_SCRIPT.indexOf('sim launch'))
})

void test('a finished iOS test run uninstalls the app and reports left APKs', () => {
  const end = DEVICE_SCRIPT.slice(DEVICE_SCRIPT.lastIndexOf('\ncleanup\n'))
  assert.equal(end, "\ncleanup\necho @@left\nfind . -name '*.apk' | wc -l\necho @@done\n")
})
