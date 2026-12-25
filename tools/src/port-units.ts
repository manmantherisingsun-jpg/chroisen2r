/*
 * the matched units a clang port target (tools/src/port-web.ts, tools/src/port-ios.ts) compiles, and the edits
 * each one needs. tools/src/port-build.ts makes the same choices for Linux/Windows and applies them with objcopy to
 * ELF/COFF objects; wasm-ld and Apple's linker have no such tool, so the edits are listed here as data and each
 * target applies them its own way (tools/src/wasm-object.ts rewrites symbols, iOS renames in the preprocessor).
 *
 * The selection is the relink placement (selectUnits) over the ARM objects in out/relink/units: one definition
 * per catalog function. `weaken` lists a unit's other global functions (donor copies kept for context) plus the
 * definitions the host replaces; `rename` lists references or definitions that must get another name.
 */
import { existsSync, readFileSync, readdirSync } from 'node:fs'
import { basename, join } from 'node:path'
import { ArmElf } from './elf.js'
import {
  DEFINITION_WRAPS,
  HOST_HOOK_UNITS,
  INTERPOSED,
  LIBGCC_UNITS,
  LUA_UNUSED,
  PASSTHROUGH_UNITS,
  portUnitArgs,
  selectUnits,
  SOURCE_SWAPS,
  type CatalogRow,
  type ConfigUnit,
  type ReplayLine
} from './port-build.js'
import { offlineNativeModSources } from './mod-manifests.js'

export interface PortUnit {
  /** Repository-relative C source. */
  source: string
  /** Object base name (config index + source name), unique per unit. */
  tag: string
  /** The unit's own -D/-U/-I/-w arguments; -I paths are repository-relative. */
  args: string[]
  weaken: string[]
  rename: [string, string][]
  /** Catalog functions this unit provides. */
  selected: string[]
}

/**
 * The matched source carries its own zlib. The host (APK reader, PNG writer, FreeType) uses the platform's copy,
 * so the game's exported zlib names get a prefix. tools/src/port-build.ts finds the same list by reading the host
 * libraries; a static link (web, iOS) has no such libraries to read, and there the internal names
 * (inflate_table, inflate_fast, zcalloc) must move too, or the platform's zlib would call the game's.
 */
export const GAME_ZLIB =
  /^(adler32|crc32|get_crc_table|(un)?compress|inflate|deflate|zlib(Version|CompileFlags)|zcalloc|zcfree|zError|z_errmsg)/
/** A pass-through rename that is an argument-layout repair (kept); the others are proven stale (port-build.ts). */
const LAYOUT_SHIMS = new Set(['WINE_SetTimer'])

/**
 * MC_* in obj29 reaches obj00's private Java reference by address (`.set javaObject, __bss_start + 4`), which only
 * an ELF link can express. The clang targets drop that line and define javaObject in their host file; the port's
 * fake JNIEnv ignores the reference.
 */
const UNIT_ARGS: Record<string, string[]> = { 'decomp/module-29/mc-grp-get-screen-frame-buffer.c': ['-D__asm__(text)='] }

/** All matched units and data objects of the port, with their edits. */
export function portUnits(root: string): PortUnit[] {
  const units = join(root, 'out/relink/units')
  if (!existsSync(units))
    throw new Error(`${units} is missing: build the matched objects first (pnpm decomp:relink)`)
  const config = JSON.parse(readFileSync(join(root, 'decomp/config.json'), 'utf8')) as {
    units: ConfigUnit[]
  }
  const catalog = JSON.parse(readFileSync(join(root, 'decomp/catalog.json'), 'utf8')) as {
    functions: CatalogRow[]
  }
  const symtabs = config.units.map((_, i) => {
    const elf = new ArmElf(readFileSync(join(units, `${String(i).padStart(3, '0')}.o`)))
    return elf.symbols(elf.section('.symtab'))
  })
  const selection = selectUnits(config.units, catalog.functions, symtabs)
  if (selection.missing.length)
    throw new Error(`No unit provides ${selection.missing.slice(0, 5).join(', ')}`)
  const libgcc = new Set(LIBGCC_UNITS)
  const used = selection.usedUnits.filter((i) => !libgcc.has(config.units[i].source))
  const zlib = [
    ...new Set(
      used.flatMap((i) =>
        symtabs[i]
          .filter((s) => s.binding !== 0 && s.sectionIndex && s.sectionIndex < 0xff00)
          .map((s) => s.name)
          .filter((name) => GAME_ZLIB.test(name))
      )
    )
  ].sort()
  const result = used.map((i): PortUnit => {
    const unit = config.units[i]
    const source = SOURCE_SWAPS[unit.source] ?? unit.source
    const selected = selection.placements.filter((p) => p.unitIndex === i).map((p) => p.name)
    return {
      source,
      tag: `${String(i).padStart(3, '0')}-${basename(source, '.c')}`,
      args: [...portUnitArgs(unit.args ?? []), ...(UNIT_ARGS[source] ?? [])],
      weaken: [...(selection.extraDefs.get(i) ?? []), ...INTERPOSED],
      rename: [
        ...(PASSTHROUGH_UNITS[source] ?? []).filter(([name]) => LAYOUT_SHIMS.has(name)),
        ...(HOST_HOOK_UNITS[source] ?? []),
        ...DEFINITION_WRAPS.filter((name) => selected.includes(name)).map(
          (name): [string, string] => [name, `C2R_orig_${name}`]
        ),
        ...zlib.map((name): [string, string] => [name, `C2R_game_${name}`])
      ],
      selected
    }
  })
  for (const name of readdirSync(join(root, 'decomp/data')).sort())
    if (/^module-\d\d\.c$/.test(name))
      result.push({
        source: `decomp/data/${name}`,
        tag: `data-${basename(name, '.c')}`,
        args: [],
        // The host defines gEntity behind a zeroed guard (port/shared/host-shared.c).
        weaken: ['gEntity'],
        rename: zlib.map((n): [string, string] => [n, `C2R_game_${n}`]),
        selected: []
      })
  return result
}

const NARROW = /^(const |register )*((un)?signed )?(char|short( int)?)( const)?$|^(_Bool|bool)$/
/** The matched source's names for them. Past the eighth parameter the callers use the same type (Apple packs those). */
const NARROW_NAMES = /^(Byte|[Pp]ixel|fast_byte)$/

export interface NarrowFunction {
  name: string
  /** A definition of `as` with word-sized parameters and result that calls C2R_narrow_<name>. */
  thunk: (as: string) => string
}

/**
 * The selected definitions in a unit that take or return a byte or halfword. Many retail callers declare those as
 * int, which AAPCS allows: the callee narrows its parameters and widens its result. On wasm and Apple targets
 * clang trusts the caller to have narrowed the arguments, and on x86_64 a _Bool result leaves the rest of the
 * register undefined. Each one is therefore compiled as C2R_narrow_<name> and reached through a thunk
 * (tools/src/port-build.ts widenThunks does the same for gcc's results on Linux and Windows).
 */
export function narrowFunctions(source: string, selected: string[]): NarrowFunction[] {
  const text = source.replace(/\/\*[^]*?\*\/|\/\/.*$/gm, ' ').replace(/^[ \t]*#.*$/gm, ' ')
  return selected.flatMap((name) => {
    const match = new RegExp(
      `(?:^|[;}])\\s*([A-Za-z_][\\w\\s*]*?[\\s*])${name}\\s*\\(([^()]*)\\)\\s*\\{`
    ).exec(text)
    if (!match) return []
    const clean = (value: string): string => value.replace(/\s+/g, ' ').trim()
    const result = clean(match[1])
    const params = clean(match[2]) === 'void' ? [] : match[2].split(',').map(clean).filter(Boolean)
    const narrow = params.map((param, i) => {
      const type = param.replace(/ ?\w+$/, '')
      return NARROW.test(type) || (i < 8 && NARROW_NAMES.test(type))
    })
    if (!NARROW.test(result) && !narrow.includes(true)) return []
    const list = params
      .map((param, i) =>
        narrow[i] ? `int a${String(i)}` : param.replace(/\w+(?=(\[\w*\])?$)/, `a${String(i)}`)
      )
      .join(', ')
    const call = `C2R_narrow_${name}(${params.map((_, i) => `a${String(i)}`).join(', ')});`
    return [
      {
        name,
        thunk: (as: string): string =>
          `${NARROW.test(result) ? 'int' : result} ${as}(${list || 'void'}) { ${result === 'void' ? '' : 'return '}${call} }`
      }
    ]
  })
}

/** Clang flags for matched units on every clang port target (tools/src/port-android.ts uses the same set). */
export const CLANG_MATCHED_FLAGS = [
  '-std=gnu90',
  '-funsigned-char',
  '-fno-strict-aliasing',
  '-fwrapv',
  '-fno-delete-null-pointer-checks',
  '-w',
  '-Wno-error=int-conversion',
  '-Wno-error=incompatible-function-pointer-types',
  '-Wno-error=incompatible-pointer-types',
  '-Wno-error=implicit-function-declaration',
  '-Wno-error=implicit-int',
  '-Wno-error=return-type',
  '-DC2R_PORT=1'
]

const cFiles = (root: string, dir: string): string[] =>
  readdirSync(join(root, dir))
    .filter((name) => name.endsWith('.c'))
    .sort()
    .map((name) => `${dir}/${name}`)

/** Desktop-only host files; port/shared/host-shared.c supplies what the web and iOS builds need from them. */
export const DESKTOP_ONLY = [
  'port/host/testapi.c',
  'port/host/layout.c',
  'port/launcher/launcher-ui.c',
  'port/launcher/microui-unit.c',
  'port/app/app-direct.c'
]

/**
 * Host sources shared by the SDL3 desktop build, the web build and the iOS build: the port host with the SDL3
 * backend, the app shell and its in-game menu, the mod loader with the offline built-in mods, Lua and the text
 * planner. `without` drops files a target replaces.
 */
export function portHostSources(root: string, without: string[] = []): string[] {
  const drop = new Set(without)
  return [
    ...cFiles(root, 'port/host').filter((s) => !s.endsWith('/backend-sdl.c')),
    ...cFiles(root, 'port/launcher'),
    ...cFiles(root, 'port/app'),
    ...cFiles(root, 'port/mods'),
    ...offlineNativeModSources,
    ...cFiles(root, 'port/lua').filter((s) => !LUA_UNUSED.has(basename(s))),
    'port/recovered/text-paint.c',
    'port/recovered/text-style.c',
    'port/recovered/text-width.c',
    'port/shared/host-shared.c'
  ].filter((source) => !drop.has(source))
}

/** Built-in mod files the game reads at run time (manifests and Lua scripts), repository-relative. */
export function portModFiles(root: string): string[] {
  return readdirSync(join(root, 'mods/builtin'))
    .sort()
    .flatMap((id) => {
      const dir = join('mods/builtin', id)
      if (!existsSync(join(root, dir, 'mod.txt'))) return []
      return readdirSync(join(root, dir))
        .filter((name) => name === 'mod.txt' || name.endsWith('.lua'))
        .map((name) => join(dir, name))
    })
}

/**
 * Per-file defines of the touch platforms (web, iOS): the host's main gets another name because the platform has
 * its own, and the in-game Saves page hands files to the platform (port/shared/touch-host.c).
 */
export const TOUCH_DEFINES: Record<string, string[]> = {
  'port/host/main.c': ['main=C2R_port_main'],
  'port/app/app-saves.c': [
    'app_export_saves=C2R_touch_export_saves',
    'app_crash_report=C2R_touch_crash_report',
    'SDL_ShowOpenFileDialog=C2R_touch_open_dialog',
    'SDL_OpenURL=C2R_touch_open_folder'
  ]
}

/** Rows of a replay that differ from a native replay.json (port-build.ts `replay`): frames, saves and ticks. */
export function replayDifferences(parts: ReplayLine[][], receipt: string, label: string): string[] {
  const native = JSON.parse(readFileSync(receipt, 'utf8')) as { parts: { lines: ReplayLine[] }[] }
  const rows = (list: ReplayLine[][]): string[] =>
    list.flat().map((line) => `${line.kind} ${line.name} ${line.value} (tick ${String(line.tick)})`)
  const expected = rows(native.parts.map((part) => part.lines))
  const actual = rows(parts)
  const failures = expected.flatMap((row, i) =>
    row === actual[i] ? [] : [`native ${row}, ${label} ${actual[i] ?? 'nothing'}`]
  )
  if (expected.length !== actual.length) failures.push('different number of rows')
  return failures
}
