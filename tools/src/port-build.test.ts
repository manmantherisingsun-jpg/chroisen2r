/*
 * node:test checks for tools/src/port-build.ts: the relink placement on synthetic symbol tables,
 * the port's unit-argument filter, DWARF narrow-return, declaration and call-site parsing on readelf excerpts,
 * the stale-shim rule, the generated i386/x86_64 widening thunks, the SDL backend choice, compile-error
 * grouping, and the milestone-1 replay acceptance rules. No compiler, object or APK is read.
 */
import assert from 'node:assert/strict'
import { readFileSync } from 'node:fs'
import { test } from 'node:test'
import type { ElfSymbol } from './elf.js'
import {
  checkReplay,
  declaredParams,
  embeddedFiles,
  errorBuckets,
  hostCollisions,
  HOST_HOOK_UNITS,
  liveShims,
  missingLibraries,
  narrowReturns,
  parseReplay,
  PASSTHROUGH_UNITS,
  PORT_VERSION,
  portDir,
  portUnitArgs,
  replayArgs,
  scanSites,
  sdlBackend,
  sdlNote,
  selectUnits,
  soakScript,
  unitCalls,
  widenThunks
} from './port-build.js'

function sym(name: string, value: number, sectionIndex = 1, binding = 1): ElfSymbol {
  return { name, value, size: 4, type: 2, binding, sectionIndex } as ElfSymbol
}

void test('selectUnits keeps one definition per catalog function and lists donor copies', () => {
  const units = [
    { source: 'a.c', functions: ['Alpha'] },
    { source: 'b.c', functions: ['Beta'] }
  ]
  // a.c defines Alpha and a donor copy of Beta; b.c defines Beta. Module placement anchors on Alpha.
  const symtabs = [[sym('Alpha', 0x1), sym('Beta', 0x11)], [sym('Beta', 0x1)]]
  const catalog = [
    { addr: '0x1000', names: ['Alpha'] },
    { addr: '0x2000', names: ['Beta'] }
  ]
  const sel = selectUnits(units, catalog, symtabs)
  assert.deepEqual(
    sel.placements.map((p) => [p.name, p.unitIndex]),
    [
      ['Alpha', 0],
      ['Beta', 1]
    ]
  )
  assert.deepEqual(sel.usedUnits, [0, 1])
  assert.deepEqual(sel.extraDefs.get(0), ['Beta'])
  assert.equal(sel.extraDefs.get(1), undefined)
})

void test('selectUnits takes a same-section neighbour at the catalog address', () => {
  const units = [
    { source: 'a.c', functions: ['Alpha'] },
    { source: 'b.c', functions: ['Beta'] }
  ]
  // a.c holds Alpha at +0 and Beta at +0x10 in one section, matching the catalog gap.
  const symtabs = [[sym('Alpha', 0x1), sym('Beta', 0x11)], [sym('Beta', 0x1)]]
  const catalog = [
    { addr: '0x1000', names: ['Alpha'] },
    { addr: '0x1010', names: ['Beta'] }
  ]
  const sel = selectUnits(units, catalog, symtabs)
  assert.deepEqual(
    sel.placements.map((p) => [p.name, p.unitIndex]),
    [
      ['Alpha', 0],
      ['Beta', 0]
    ]
  )
  assert.deepEqual(sel.usedUnits, [0])
})

void test('portUnitArgs keeps source-selecting flags and drops NDK includes and code-generation flags', () => {
  assert.deepEqual(
    portUnitArgs([
      '-DFOO=1',
      '-Os',
      '-fno-ivopts',
      '-Iinclude',
      '-Ivendor/android-ndk-r9d/x',
      '-w',
      '-UBAR'
    ]),
    ['-DFOO=1', '-Iinclude', '-w', '-UBAR']
  )
})

const READELF = `
 <1><2d>: Abbrev Number: 5 (DW_TAG_subprogram)
    <2e>   DW_AT_external    : (flag_present) 1
    <2e>   DW_AT_name        : (strp) (offset: 0xe0): getCrossArea
    <35>   DW_AT_type        : (ref4) <0x120>, unsigned char
    <39>   DW_AT_low_pc      : (addr) 0
 <1><50>: Abbrev Number: 5 (DW_TAG_subprogram)
    <51>   DW_AT_external    : (flag_present) 1
    <52>   DW_AT_name        : (strp) (offset: 0xf0): GetTouchAreaEx
    <56>   DW_AT_type        : (ref4) <0x140>, Byte
    <5a>   DW_AT_low_pc      : (addr) 0x92
 <1><60>: Abbrev Number: 6 (DW_TAG_subprogram)
    <61>   DW_AT_external    : (flag_present) 1
    <62>   DW_AT_name        : (strp) (offset: 0x100): Declared
    <66>   DW_AT_type        : (ref4) <0x120>, unsigned char
    <6a>   DW_AT_declaration : (flag_present) 1
 <1><70>: Abbrev Number: 5 (DW_TAG_subprogram)
    <71>   DW_AT_external    : (flag_present) 1
    <72>   DW_AT_name        : (string) Wide
    <76>   DW_AT_type        : (ref4) <0x127>, int
    <7a>   DW_AT_low_pc      : (addr) 0x100
 <1><120>: Abbrev Number: 3 (DW_TAG_base_type)
    <121>   DW_AT_byte_size   : (data1) 1
    <122>   DW_AT_encoding    : (data1) 8	(unsigned char)
    <123>   DW_AT_name        : (strp) (offset: 0x16): unsigned char
 <1><127>: Abbrev Number: 8 (DW_TAG_base_type)
    <128>   DW_AT_byte_size   : (data1) 4
    <129>   DW_AT_encoding    : (data1) 5	(signed)
    <12a>   DW_AT_name        : (string) int
 <1><140>: Abbrev Number: 9 (DW_TAG_typedef)
    <141>   DW_AT_name        : (string) Byte
    <145>   DW_AT_type        : (ref4) <0x150>, signed char
 <1><150>: Abbrev Number: 3 (DW_TAG_base_type)
    <151>   DW_AT_byte_size   : (data1) 1
    <152>   DW_AT_encoding    : (data1) 6	(signed char)
    <153>   DW_AT_name        : (strp) (offset: 0x20): signed char
`

void test('narrowReturns finds sub-word definitions through typedefs and skips declarations', () => {
  assert.deepEqual(
    [...narrowReturns(READELF)],
    [
      ['getCrossArea', 'movzbl'],
      ['GetTouchAreaEx', 'movsbl']
    ]
  )
})

void test('widenThunks re-pushes 16 words on a 16-byte aligned stack and widens the result', () => {
  const asm = widenThunks(new Map([['getCrossArea', 'movzbl' as const]]))
  assert.match(asm, /^getCrossArea:$/m)
  assert.equal((asm.match(/pushl \d+\(%ebp\)/g) ?? []).length, 16)
  assert.match(asm, /sub \$8, %esp/)
  assert.match(asm, /call C2R_narrow_getCrossArea\n {2}movzbl %al, %eax/)
  assert.match(asm, /\.note\.GNU-stack/)
})

void test('widenThunks for x86_64 keeps register arguments and copies 16 stack words', () => {
  const asm = widenThunks(new Map([['FileOpen', 'movzwl' as const]]), 'x86_64')
  assert.match(asm, /push %rbp\n {2}mov %rsp, %rbp/)
  assert.equal((asm.match(/pushq \d+\(%rbp\)/g) ?? []).length, 16)
  assert.match(asm, /pushq 136\(%rbp\)\n/)
  assert.match(asm, /call C2R_narrow_FileOpen\n {2}movzwl %ax, %eax/)
  assert.doesNotMatch(asm, /%ebp|%esp/)
})

void test('portDir keeps the i386 milestone paths and separates x86_64', () => {
  assert.equal(portDir('/r', false), '/r/out/port/release')
  assert.equal(portDir('/r', true, 'i386'), '/r/out/port/debug')
  assert.equal(portDir('/r', false, 'x86_64'), '/r/out/port/x86_64-release')
})

void test('sdlBackend prefers SDL3 (launcher window), falls back to SDL2, per word size', () => {
  const have =
    (...found: string[]) =>
    (arch: string, library: string) =>
      found.includes(`${arch} ${library}`)
  const both = have('i386 libSDL3.so.0', 'x86_64 libSDL2-2.0.so.0', 'x86_64 libSDL3.so.0')
  assert.deepEqual(sdlBackend('i386', both), { version: 3, lib: '-l:libSDL3.so.0' })
  assert.equal(sdlBackend('x86_64', both)?.version, 3)
  assert.equal(sdlBackend('x86_64', both, 2)?.version, 2)
  assert.equal(
    sdlBackend('x86_64', have('i386 libSDL3.so.0', 'x86_64 libSDL2-2.0.so.0'))?.version,
    2
  )
  assert.equal(sdlBackend('i386', have('i386 libSDL3.so.0'), 2)?.version, 3)
  assert.equal(sdlBackend('i386', have()), undefined)
})

void test('a build without SDL3 says what to install, and offers the 64-bit build', () => {
  assert.equal(sdlNote('i386', 3), undefined)
  assert.match(String(sdlNote('i386', undefined)), /no 32-bit SDL3.*no launcher and no window/)
  assert.match(String(sdlNote('i386', undefined)), /lib32-sdl3[\s\S]*--arch x86_64/)
  assert.match(String(sdlNote('x86_64', 2)), /no 64-bit SDL3.*no launcher\.\n.*Arch: sdl3/)
})

void test('a PC without 32-bit libraries hears that before the build, not from the linker', () => {
  assert.equal(
    missingLibraries('i386', () => true),
    undefined
  )
  const none = String(missingLibraries('i386', () => false))
  assert.match(none, /libc\.so\.6, libgcc_s\.so\.1, libz\.so, libfreetype\.so/)
  assert.match(none, /lib32-zlib[\s\S]*--arch x86_64/)
  assert.match(
    String(missingLibraries('x86_64', (_, library) => library !== 'libz.so')),
    /find: libz\.so\n/
  )
})

void test('a changed launcher picture or font rebuilds the launcher', () => {
  const art = readFileSync('port/launcher/launcher-art.inc', 'utf8')
  const files = embeddedFiles('.').map((path) => path.replace('port/launcher/', ''))
  const named = [...art.matchAll(/"([\w/-]+\.(?:png|ttf))"/g)].map((match) => match[1])
  assert.ok(named.length >= 4, named.join(', '))
  for (const name of named) assert.ok(files.includes(name), name)
})

void test('the version is the newest one in the changelog', () => {
  const heading = /"## (\S+)/.exec(readFileSync('port/app/changelog.inc', 'utf8'))
  assert.equal(heading?.[1], PORT_VERSION)
})

void test('errorBuckets groups compile errors by masked message, widest first', () => {
  const buckets = errorBuckets([
    {
      source: 'a.c',
      errors: [
        'include/file.h:11:1: error: static assertion failed: "file allocation owner"',
        'a.c:5:22: error: conflicting types for ‘size_t’; have ‘unsigned int’'
      ]
    },
    {
      source: 'b.c',
      errors: ['include/file.h:11:1: error: static assertion failed: "file allocation owner"']
    }
  ])
  assert.deepEqual(
    buckets.map((b) => [b.units, b.count, b.cause]),
    [
      [2, 2, 'static assertion failed: "file allocation owner"'],
      [1, 1, "conflicting types for '_'; have '_'"]
    ]
  )
})

void test('pass-through units rename only to their own shims', () => {
  for (const [source, renames] of Object.entries(PASSTHROUGH_UNITS)) {
    assert.match(source, /^decomp\/.*\.c$/)
    for (const [from, to] of renames)
      assert.ok(to.startsWith(`C2R_${from}`), `${source}: ${from} -> ${to}`)
  }
})

const DECLS = `
 <1><6ea>: Abbrev Number: 11 (DW_TAG_subprogram)
    <6eb>   DW_AT_external    : (flag_present) 1
    <6eb>   DW_AT_name        : (strp) (offset: 0x2da): WINE_SetTimer
    <6f1>   DW_AT_prototyped  : (flag_present) 1
    <6f1>   DW_AT_declaration : (flag_present) 1
 <2><6f5>: Abbrev Number: 2 (DW_TAG_formal_parameter)
    <6f6>   DW_AT_type        : (ref4) <0x800>
 <2><6fa>: Abbrev Number: 2 (DW_TAG_formal_parameter)
    <6fb>   DW_AT_type        : (ref4) <0x810>, long long int
 <2><6ff>: Abbrev Number: 2 (DW_TAG_formal_parameter)
    <700>   DW_AT_type        : (ref4) <0x820>, int
 <2><704>: Abbrev Number: 0
 <1><705>: Abbrev Number: 11 (DW_TAG_subprogram)
    <706>   DW_AT_external    : (flag_present) 1
    <706>   DW_AT_name        : (strp) (offset: 0xa7): GetTouchArea
    <70c>   DW_AT_prototyped  : (flag_present) 1
    <70c>   DW_AT_type        : (ref4) <0x820>, int
    <70c>   DW_AT_declaration : (flag_present) 1
 <1><710>: Abbrev Number: 12 (DW_TAG_subprogram)
    <711>   DW_AT_external    : (flag_present) 1
    <711>   DW_AT_name        : (string) Unprototyped
    <715>   DW_AT_declaration : (flag_present) 1
 <1><720>: Abbrev Number: 13 (DW_TAG_subprogram)
    <721>   DW_AT_external    : (flag_present) 1
    <721>   DW_AT_name        : (string) Defined
    <725>   DW_AT_prototyped  : (flag_present) 1
    <725>   DW_AT_low_pc      : (addr) 0
 <2><72a>: Abbrev Number: 2 (DW_TAG_formal_parameter)
    <72b>   DW_AT_type        : (ref4) <0x820>, int
 <1><800>: Abbrev Number: 7 (DW_TAG_pointer_type)
    <801>   DW_AT_byte_size   : (implicit_const) 4
 <1><810>: Abbrev Number: 3 (DW_TAG_base_type)
    <811>   DW_AT_byte_size   : (data1) 8
    <812>   DW_AT_encoding    : (data1) 5	(signed)
    <813>   DW_AT_name        : (strp) (offset: 0x30): long long int
 <1><818>: Abbrev Number: 9 (DW_TAG_typedef)
    <819>   DW_AT_name        : (string) Int
    <81d>   DW_AT_type        : (ref4) <0x820>, int
 <1><820>: Abbrev Number: 8 (DW_TAG_base_type)
    <821>   DW_AT_byte_size   : (data1) 4
    <822>   DW_AT_encoding    : (data1) 5	(signed)
    <823>   DW_AT_name        : (string) int
`

void test('declaredParams reads prototyped declarations with their parameter sizes', () => {
  assert.deepEqual(
    [...declaredParams(DECLS)],
    [
      ['WINE_SetTimer', [4, 8, 4]],
      ['GetTouchArea', []]
    ]
  )
})

void test('liveShims drops a renamed reference whose declaration no longer needs it', () => {
  const timer: [string, string] = ['WINE_SetTimer', 'C2R_WINE_SetTimerCallerLayout']
  assert.deepEqual(liveShims('a.c', [timer], declaredParams(DECLS)), { keep: [timer], stale: [] })
  const fixed = liveShims('b.c', [timer], new Map([['WINE_SetTimer', [4, 4, 8]]]))
  assert.deepEqual(fixed.keep, [])
  assert.match(
    fixed.stale[0],
    /^b\.c: WINE_SetTimer\(4, 4, 8\) no longer needs its port shim \(dropped/
  )
  assert.match(liveShims('c.c', [timer], new Map()).stale[0], /WINE_SetTimer\(no declaration\)/)
})

void test('liveShims always keeps the host hook renames of a unit', () => {
  const hook: [string, string] = ['GetDpadFuncVal', 'C2R_GetDpadFuncValHud']
  assert.deepEqual(HOST_HOOK_UNITS['decomp/module-01/draw-special-popup.c'], [hook])
  assert.deepEqual(liveShims('decomp/module-01/draw-special-popup.c', [], new Map()), { keep: [hook], stale: [] })
  assert.deepEqual(liveShims('decomp/other.c', [], new Map()), { keep: [], stale: [] })
})

const CALLS = `
 <1><30>: Abbrev Number: 4 (DW_TAG_subprogram)
    <31>   DW_AT_external    : (flag_present) 1
    <31>   DW_AT_name        : (string) TouchTitleName
    <35>   DW_AT_prototyped  : (flag_present) 1
    <35>   DW_AT_low_pc      : (addr) 0
 <2><40>: Abbrev Number: 5 (DW_TAG_lexical_block)
 <3><44>: Abbrev Number: 6 (DW_TAG_call_site)
    <45>   DW_AT_call_return_pc: (addr) 0x9
    <49>   DW_AT_call_origin : (ref4) <0x60>
 <2><4d>: Abbrev Number: 6 (DW_TAG_call_site)
    <4e>   DW_AT_call_return_pc: (addr) 0x11
    <52>   DW_AT_call_origin : (ref4) <0x70>
 <1><60>: Abbrev Number: 7 (DW_TAG_subprogram)
    <61>   DW_AT_external    : (flag_present) 1
    <61>   DW_AT_name        : (string) GetTouchArea
    <65>   DW_AT_prototyped  : (flag_present) 1
    <65>   DW_AT_declaration : (flag_present) 1
 <1><70>: Abbrev Number: 8 (DW_TAG_subprogram)
    <71>   DW_AT_external    : (flag_present) 1
    <71>   DW_AT_name        : (string) KeyTitleName
    <75>   DW_AT_declaration : (flag_present) 1
`

void test('unitCalls and scanSites find a zero-argument call to a two-parameter definition', () => {
  const caller = unitCalls(CALLS)
  assert.deepEqual([...caller.defs], [['TouchTitleName', []]])
  assert.deepEqual(caller.calls, [
    { caller: 'TouchTitleName', callee: 'GetTouchArea', params: [] },
    { caller: 'TouchTitleName', callee: 'KeyTitleName', params: null }
  ])
  const callee = {
    defs: new Map([
      ['GetTouchArea', [4, 4]],
      ['KeyTitleName', [4]]
    ]),
    calls: []
  }
  const rows = scanSites([
    { object: 'a.o', strong: new Set(['TouchTitleName']), calls: caller },
    { object: 'b.o', strong: new Set(['GetTouchArea', 'KeyTitleName']), calls: callee }
  ])
  assert.deepEqual(
    rows.map((r) => [r.kinds, r.caller, r.callee, r.definedIn]),
    [
      [['fewer-args'], 'TouchTitleName', 'GetTouchArea', 'b.o'],
      [['unprototyped'], 'TouchTitleName', 'KeyTitleName', 'b.o']
    ]
  )
  const pointer = scanSites([
    {
      object: 'c.o',
      strong: new Set(['Caller']),
      calls: { defs: new Map(), calls: [{ caller: 'Caller', callee: 'Take', params: [8, 2] }] }
    },
    {
      object: 'd.o',
      strong: new Set(['Take']),
      calls: { defs: new Map([['Take', [4, 4]]]), calls: [] }
    }
  ])
  assert.deepEqual(pointer[0].kinds, ['wide#0', 'width#1'])
  // A donor copy (weakened, so not strong in its object) is not a live caller.
  assert.deepEqual(
    scanSites([
      { object: 'a.o', strong: new Set(), calls: caller },
      { object: 'b.o', strong: new Set(['GetTouchArea']), calls: callee }
    ]),
    []
  )
})

void test('hostCollisions renames game copies of host library exports but never the JNI entry points', () => {
  const host = new Set(['inflate', 'adler32', 'malloc', 'JNI_OnLoad'])
  assert.deepEqual(
    hostCollisions(['inflate', 'adler32', 'inflate', 'DrawMap', 'JNI_OnLoad'], host),
    ['adler32', 'inflate']
  )
})

void test('replayArgs keeps scripted replays headless unless --sdl asks for the window', () => {
  assert.deepEqual(replayArgs('port/replays/m1-reload.txt', 's', 'o', false), [
    '--script',
    'port/replays/m1-reload.txt',
    '--saves',
    's',
    '--out',
    'o'
  ])
  const sdl = replayArgs('port/replays/m1-reload.txt', 's', 'o', true)
  assert.deepEqual(sdl.slice(0, 5), [
    '--sdl-script',
    'port/replays/m1-reload.txt',
    '--sdl-no-input',
    '--sdl-shot',
    'o/m1-reload-window.bmp'
  ])
})

void test('checkReplay requires a SAVE that changes save0.dat and a reload that reads it', () => {
  const first = parseReplay(
    [
      'shot out/x/13-saved.png tick 3655 adler32 0000aaaa',
      'hash save0.dat 3273 B adler32 47ba1d1b at tick 3645',
      'hash save0.dat 3273 B adler32 89631d89 at tick 3655'
    ].join('\n')
  )
  const second = parseReplay(
    [
      'hash save0.dat 3273 B adler32 89631d89 at tick 730',
      'shot out/x/22-reload-slots.png tick 730 adler32 0000bbbb',
      'shot out/x/23-reloaded-field.png tick 882 adler32 0000cccc'
    ].join('\n')
  )
  assert.deepEqual(first[0], { kind: 'shot', name: '13-saved', value: '0000aaaa', tick: 3655 })
  assert.deepEqual(checkReplay(first, second), [])
  const stale = parseReplay(
    'hash save0.dat 3273 B adler32 47ba1d1b at tick 730\n' +
      'shot a.png tick 1 adler32 1\nshot b.png tick 2 adler32 2'
  )
  assert.deepEqual(checkReplay(first, stale), ['part 2: save0.dat is not the file part 1 saved'])
  const unsaved = [first[0], first[1], { ...first[2], value: first[1].value }]
  assert.ok(checkReplay(unsaved, second).includes('part 1: SAVE did not change save0.dat'))
})

void test('soakScript is reproducible from its seed and keeps the reload prefix', () => {
  const prefix =
    '# comment\ntick 100\ntap 400 300\nshot 20-reload-menu\nhash save0.dat\ntap 296 112\n'
  const a = soakScript(7, 120, prefix)
  assert.equal(a, soakScript(7, 120, prefix))
  assert.notEqual(a, soakScript(8, 120, prefix))
  const lines = a.trim().split('\n')
  assert.deepEqual(lines.slice(0, 3), ['tick 100', 'tap 400 300', 'tap 296 112'])
  assert.equal(lines.filter((l) => l.startsWith('shot soak-')).length, 2)
  assert.equal(lines[lines.length - 1], 'hash save0.dat')
  assert.ok(lines.every((l) => /^(tick|tap|hold|back|shot|hash)\b/.test(l)))
})
