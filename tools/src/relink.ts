/*
 * `pnpm decomp:relink [--config path] [--output dir] [--vendor dir] [--jobs n] [--strip tool]` builds the whole
 * library from the registered matching units and compares the image with retail,
 * section by section. It is a measurement, not a match claim: per-function exactness
 * stays the scorer's job (tools/src/match-score.ts), and nothing here edits matches.json.
 *
 * Recipe:
 *   1.
 *   2. derive the original objects from retail's .ARM.exidx EXIDX_CANTUNWIND markers
 *      (gold emits one for every input object's empty .text);
 *   3. place every catalog row's section, cut each unit into runs of address-adjacent
 *      placed sections of one original object, and write one piece object per run
 *      (other placed sections removed and their globals made undefined, unselected
 *      global definitions removed, static helpers kept with the first run that
 *      references them, debug sections dropped);
 *   4. `ld.gold -r` the pieces of each original object in address order (in the libgcc
 *      region, the pieces of each unit: retail linked libgcc.a members one by one), then
 *      link crtbegin_so.o, obj00 [data00] .. obj32, crtend_so.o against the r10e android-9
 *      stub libraries with retail's gold flags, without --gc-sections;
 *   5. compare every allocated section, the placement and bytes of every catalog
 *      function (code bytes versus relocation words), the layout-independent target
 *      of every relocation word in placed code, and the dynsym data objects.
 *
 * Inputs that are scaffolds (the javaObject storage
 * word) are listed in the report as scaffolds. Outputs go to out/relink/ by default.
 */
import { createHash } from 'node:crypto'
import { spawn, spawnSync } from 'node:child_process'
import {
  copyFileSync,
  existsSync,
  mkdirSync,
  readFileSync,
  readdirSync,
  writeFileSync
} from 'node:fs'
import { dirname, join, relative, resolve } from 'node:path'
import { fileURLToPath } from 'node:url'
import { ArmElf, type ElfSection, type ElfSymbol } from './elf.js'
import { partitionStrings } from './relink-strings.js'
import { effectiveUnitArgs } from './match-profile.js'
import { missingSetup } from './match-score.js'

// ---------------------------------------------------------------------------------------
// Pins

/** Gold and objcopy from the pinned NDK r10 toolchain (binutils 2.24, gold 1.11). */
export const LINK_TOOLS = {
  'bin/arm-linux-androideabi-ld.gold':
    '1dd097866a81faf53895810454f146abb6853f7919be4b969a48ec1d4cd3e571',
  'bin/arm-linux-androideabi-objcopy':
    'bd851f3f40924fe93869f82a61d79657275651174778ce9aa56db215dfdc7522'
} as const

/**
 * Genuine NDK r10e android-9 arch-arm crt pair and stub libraries.
 * All 14 r10e platform levels carry the same crt pair, so API 9 is a reproducible choice only.
 */
export const VENDOR_INPUTS = {
  'crtbegin_so.o': 'bbc114f27667423333663dc9e49fdbe4cea2d518d643501df80c13d0e5743210',
  'crtend_so.o': '7a78a7e9cd3d4c9efeb3ed5d4c1ff23212bf8df79a876f3f2334381013277fd5',
  'liblog.so': 'f18bc610267bdd70385d7bf1184a3e0264a9672f35cb5c960f3e90ff610afe4a',
  'libstdc++.so': 'f2a5421ae3efbe00ecd24af9ce97b4e88a457dfb5d970520a140806b7aea54d8',
  'libm.so': '3f48c190d35e3f6986fcee0a43fc95e2d095aa8546313c22ed3c9f8bafaf7119',
  'libc.so': 'd648ab83a1bbba033e1bee0f83f6744a689d5e05f22a662ecd01787e45a7512d',
  'libdl.so': '94104680df67c31217f2ca473042822467e845cf36b209dc036fba454e97d254'
} as const
export const LIBGCC_ARCHIVE = {
  path: 'lib/gcc/arm-linux-androideabi/4.8/thumb/libgcc.a',
  sha256: '9e93ad80fb3097d5e76f16dbe34f70f767a00f269b33728a69b3d4dddf276735',
  members: [
    '_thumb1_case_uqi',
    '_thumb1_case_uhi',
    '_thumb1_case_si',
    '_udivsi3',
    '_divsi3',
    '_arm_addsubdf3',
    '_arm_muldivdf3',
    '_arm_fixdfsi',
    '_arm_truncdfsf2',
    '_arm_addsubsf3',
    '_arm_muldivsf3',
    '_arm_cmpsf2',
    '_arm_fixsfsi',
    '_aeabi_ldivmod',
    '_dvmd_lnx',
    '_muldi3',
    'bpabi',
    'unwind-arm',
    'libunwind',
    'pr-support',
    '_divdi3',
    '_udivdi3',
    '_clzsi2'
  ]
} as const
export const DEFAULT_VENDOR = 'vendor/android-ndk-r10e/platforms/android-9/arch-arm/usr/lib'
/**
 * Retail's strip step: r10e's arm-linux-androideabi-4.8 strip (binutils
 * 2.24.90; archive android-ndk-r10e-linux-x86_64.bin, SHA-256 102d6723...1d5a), run as
 * ndk-build runs it (`--strip-unneeded`). Of the strips at hand it is the only one that
 * sets retail's SHF_INFO_LINK on .rel.plt (r10's 2.24 and r9's 2.23.2 do not). Optional:
 * when the file is absent the stripped comparison is reported as not run.
 */
export const STRIP_TOOL = {
  path: 'vendor/android-ndk-r10e/toolchains/arm-linux-androideabi-4.8/prebuilt/linux-x86_64/bin/arm-linux-androideabi-strip',
  sha256: '15da7b50e3bdedd39d784de963a4bd6a038ef60706d4fd6907e90869be576f3e'
} as const

/** Retail's link flags. */
export const GOLD_FLAGS = [
  '-shared',
  '-soname',
  'libchroisen2native.so',
  '-dynamic-linker',
  '/system/bin/linker',
  '-Bsymbolic',
  '-z',
  'now',
  '-z',
  'relro',
  '-z',
  'noexecstack',
  '--hash-style=sysv'
]
export const NEEDED = ['-llog', '-lstdc++', '-lm', '-lc', '-ldl']

const sha = (value: Buffer | string): string => createHash('sha256').update(value).digest('hex')
const hex = (value: number): string => `0x${value.toString(16)}`

/** Throw unless every pinned file exists under `directory` with its SHA-256. */
export function verifyPinned(
  directory: string,
  pins: Record<string, string>,
  read: (path: string) => Buffer = readFileSync
): { path: string; sha256: string }[] {
  return Object.entries(pins).map(([path, expected]) => {
    const full = join(directory, path)
    let bytes: Buffer
    try {
      bytes = read(full)
    } catch {
      throw new Error(`Missing pinned relink input: ${full}`)
    }
    const actual = sha(bytes)
    if (actual !== expected) throw new Error(`Pinned relink input changed: ${full} (${actual})`)
    return { path: full, sha256: actual }
  })
}

// ---------------------------------------------------------------------------------------
// Original objects from .ARM.exidx

/** Decode .ARM.exidx into (function address, CANTUNWIND?) entries. */
export function exidxEntries(
  bytes: Buffer,
  sectionAddress: number
): { address: number; cantUnwind: boolean }[] {
  if (bytes.length % 8 !== 0) throw new Error('Malformed .ARM.exidx')
  const entries: { address: number; cantUnwind: boolean }[] = []
  for (let offset = 0; offset < bytes.length; offset += 8) {
    const word = bytes.readUInt32LE(offset)
    if (word & 0x80000000) throw new Error('Malformed .ARM.exidx prel31')
    const displacement = (word << 1) >> 1
    entries.push({
      address: (sectionAddress + offset + displacement) >>> 0,
      cantUnwind: bytes.readUInt32LE(offset + 4) === 1
    })
  }
  return entries
}

/**
 * Original object start addresses: the first catalog function, then every CANTUNWIND
 * marker after it. A marker inside a function body would contradict the model and fails.
 */
export function objectStarts(
  entries: { address: number; cantUnwind: boolean }[],
  functions: { address: number; size: number }[]
): number[] {
  const sorted = [...functions].sort((a, b) => a.address - b.address)
  if (!sorted.length) throw new Error('No catalog functions')
  const first = sorted[0].address
  const starts = [first]
  for (const entry of entries) {
    if (!entry.cantUnwind || entry.address <= first) continue
    const inside = sorted.find(
      (fn) => entry.address > fn.address && entry.address < fn.address + fn.size
    )
    if (inside) throw new Error(`CANTUNWIND marker inside a function at ${hex(entry.address)}`)
    if (!starts.includes(entry.address)) starts.push(entry.address)
  }
  return starts.sort((a, b) => a - b)
}

/** Index of the original object containing `address` (the last start not above it). */
export function objectOf(starts: number[], address: number): number {
  let index = -1
  for (let i = 0; i < starts.length && starts[i] <= address; i++) index = i
  if (index < 0) throw new Error(`Address before the first object: ${hex(address)}`)
  return index
}

// ---------------------------------------------------------------------------------------
// Runs

export interface PlacedSection {
  unit: number
  section: number
  address: number
  object: number
}

/**
 * Cut placed sections into link pieces. A run continues only while the next placed
 * section in retail address order comes from the same unit, the same original object,
 * and a later section index (ld -r keeps section-header order inside one input).
 */
export function cutRuns(placed: PlacedSection[]): PlacedSection[][] {
  const sorted = [...placed].sort((a, b) => a.address - b.address)
  const runs: PlacedSection[][] = []
  for (const entry of sorted) {
    const run = runs.at(-1)
    const last = run?.at(-1)
    if (
      run &&
      last &&
      last.unit === entry.unit &&
      last.object === entry.object &&
      entry.section > last.section
    )
      run.push(entry)
    else runs.push([entry])
  }
  return runs
}

export interface LinkPiece {
  index: number
  unit: number
  object: number
  address: number
}

/**
 * Final-link input groups, in address order. Below `archiveObject` each original object
 * (an exidx-marker run, every one starting with its empty `.text`) is one group. From
 * `archiveObject` on the inputs are archive members (retail's libgcc.a), each with a plain
 * non-empty `.text`: there the markers only show where a member without unwind entries
 * follows an unwound one, so every unit is its own group, which keeps each member's
 * exidx coverage gap visible to gold. A unit is one member, except decomp/libgcc/udivdi3.c.
 * A unit that spans objects or is not contiguous there fails, and so
 * does an object without pieces.
 */
export function linkGroups(
  pieces: LinkPiece[],
  objectCount: number,
  archiveObject: number,
  describe: (unit: number) => string = String
): { object: number; unit?: number; pieces: LinkPiece[] }[] {
  const groups: { object: number; unit?: number; pieces: LinkPiece[] }[] = []
  for (let object = 0; object < Math.min(objectCount, archiveObject); object++) {
    const members = pieces.filter((p) => p.object === object).sort((a, b) => a.address - b.address)
    if (!members.length) throw new Error(`Original object ${object} has no pieces`)
    groups.push({ object, pieces: members })
  }
  const archive = pieces
    .filter((p) => p.object >= archiveObject && p.object < objectCount)
    .sort((a, b) => a.address - b.address)
  for (const unit of new Set(archive.map((p) => p.unit))) {
    const first = archive.findIndex((p) => p.unit === unit)
    const last = archive.findLastIndex((p) => p.unit === unit)
    const members = archive.slice(first, last + 1)
    if (members.some((p) => p.unit !== unit))
      throw new Error(`Archive unit is not address-contiguous: ${describe(unit)}`)
    if (new Set(members.map((p) => p.object)).size !== 1)
      throw new Error(`Archive unit spans original objects: ${describe(unit)}`)
    groups.push({ object: members[0].object, unit, pieces: members })
  }
  for (let object = archiveObject; object < objectCount; object++)
    if (!groups.some((g) => g.object === object))
      throw new Error(`Original object ${object} has no pieces`)
  return groups
}

// ---------------------------------------------------------------------------------------
// Branch decoding and naming helpers

/** Destination of a Thumb BL/BLX pair at `address` (BLX lands word-aligned in ARM). */
export function thumbBranchTarget(bytes: Buffer, offset: number, address: number): number {
  const upper = bytes.readUInt16LE(offset)
  const lower = bytes.readUInt16LE(offset + 2)
  if ((upper & 0xf800) !== 0xf000 || ((lower & 0xe800) !== 0xe800 && (lower & 0xf800) !== 0xf800))
    throw new Error('Not a Thumb BL/BLX pair')
  const encoded = ((upper & 0x7ff) << 12) | ((lower & 0x7ff) << 1)
  const target = address + 4 + ((encoded << 9) >> 9)
  return (lower & 0x1000) === 0 ? target & ~3 : target
}

/** Destination of an ARM B/BL/BLX(imm) at `address`. */
export function armBranchTarget(word: number, address: number): number {
  const cond = word >>> 28
  if (((word >>> 25) & 7) !== 5) throw new Error('Not an ARM branch')
  const imm = ((word & 0xffffff) << 8) >> 6
  const half = cond === 15 ? ((word >>> 24) & 1) << 1 : 0
  return (address + 8 + imm + half) >>> 0
}

/**
 * Gold's position-independent Thumb-to-ARM veneer: `bx pc; nop; ldr ip, [pc]; add pc, ip, pc;
 * .word d`. Returns the destination relative to the veneer start (start + 16 + d), else undefined.
 */
export function isVeneer(bytes: Buffer, offset: number): number | undefined {
  if (offset + 16 > bytes.length) return undefined
  if (bytes.readUInt32LE(offset) !== 0x46c04778) return undefined
  if (
    bytes.readUInt32LE(offset + 4) !== 0xe59fc000 ||
    bytes.readUInt32LE(offset + 8) !== 0xe08cf00f
  )
    return undefined
  return 16 + bytes.readInt32LE(offset + 12)
}

/** Length of the longest subsequence of `order` that keeps `reference`'s relative order. */
export function orderedSubsequence(reference: string[], order: string[]): number {
  const position = new Map(reference.map((name, i) => [name, i]))
  const tails: number[] = []
  for (const name of order) {
    const x = position.get(name)
    if (x === undefined) continue
    let low = 0
    let high = tails.length
    while (low < high) {
      const mid = (low + high) >> 1
      if (tails[mid] < x) low = mid + 1
      else high = mid
    }
    tails[low] = x
  }
  return tails.length
}

/**
 * Names of `order` outside one longest subsequence kept in `reference`'s relative order, in
 * `order`'s sequence: the names a relink admits out of retail order (gold admits .dynsym names
 * in input .symtab order). Names absent from `reference` are not listed.
 */
export function outOfOrder(reference: string[], order: string[]): string[] {
  const position = new Map(reference.map((name, i) => [name, i]))
  const items = order.map((name) => position.get(name))
  const tails: number[] = []
  const previous: number[] = items.map(() => -1)
  for (let i = 0; i < items.length; i++) {
    const x = items[i]
    if (x === undefined) continue
    let low = 0
    let high = tails.length
    while (low < high) {
      const mid = (low + high) >> 1
      if (items[tails[mid]]! < x) low = mid + 1
      else high = mid
    }
    previous[i] = low ? tails[low - 1] : -1
    tails[low] = i
  }
  const kept = new Set<number>()
  for (let i = tails.length ? tails[tails.length - 1] : -1; i >= 0; i = previous[i]) kept.add(i)
  return order.filter((_, i) => items[i] !== undefined && !kept.has(i))
}

/**
 * Assembly for the ABI-order control: `.global` declarations only (no code, data or
 * definitions), so gold admits dynsym names in this order. Anything but a JSON array of
 * plain, unique symbol names fails.
 */
export function abiOrderSource(names: unknown): string {
  if (
    !Array.isArray(names) ||
    !names.length ||
    !names.every((n) => typeof n === 'string' && /^[A-Za-z_.$][\w.$]*$/.test(n)) ||
    new Set(names).size !== names.length
  )
    throw new Error('ABI order must be a JSON array of unique symbol names')
  return '\t.syntax unified\n' + (names as string[]).map((n) => `\t.global ${n}\n`).join('')
}

/** Count differing bytes, split by a mask of relocation-word offsets. */
export function diffBytes(
  a: Buffer,
  b: Buffer,
  relocationWords: number[] = []
): {
  differing: number
  inRelocations: number
  firstMismatch: number | null
  lastMismatch: number | null
} {
  const masked = new Set<number>()
  for (const offset of relocationWords) for (let i = 0; i < 4; i++) masked.add(offset + i)
  let differing = 0
  let inRelocations = 0
  let firstMismatch: number | null = null
  let lastMismatch: number | null = null
  for (let i = 0; i < Math.max(a.length, b.length); i++) {
    if (a[i] === b[i]) continue
    differing++
    if (masked.has(i)) inRelocations++
    firstMismatch ??= i
    lastMismatch = i
  }
  return { differing, inRelocations, firstMismatch, lastMismatch }
}

// ---------------------------------------------------------------------------------------
// Process helpers

function runSync(executable: string, args: string[], cwd: string): string {
  const result = spawnSync(executable, args, {
    cwd,
    encoding: 'utf8',
    maxBuffer: 256 * 1024 * 1024
  })
  if (result.error || result.status !== 0)
    throw new Error(
      `${executable} ${args.slice(0, 6).join(' ')}: ${result.error?.message ?? result.stderr}`
    )
  return result.stdout
}
function runAsync(
  executable: string,
  args: string[],
  cwd: string
): Promise<{ stdout: Buffer; stderr: string }> {
  return new Promise((done, fail) => {
    const child = spawn('nice', ['-n', '10', executable, ...args], { cwd })
    const out: Buffer[] = []
    let err = ''
    child.stdout.on('data', (chunk: Buffer) => out.push(chunk))
    child.stderr.on('data', (chunk: Buffer) => (err += chunk.toString()))
    child.on('error', fail)
    child.on('close', (code) =>
      code === 0
        ? done({ stdout: Buffer.concat(out), stderr: err })
        : fail(new Error(`${executable} ${args.slice(-3).join(' ')}: ${err}`))
    )
  })
}
async function pool<T, R>(
  items: T[],
  jobs: number,
  work: (item: T, index: number) => Promise<R>
): Promise<R[]> {
  const results: R[] = new Array<R>(items.length)
  let next = 0
  await Promise.all(
    Array.from({ length: Math.min(jobs, items.length) }, async () => {
      while (next < items.length) {
        const index = next++
        results[index] = await work(items[index], index)
      }
    })
  )
  return results
}
function writeJson(path: string, value: unknown): void {
  mkdirSync(dirname(path), { recursive: true })
  writeFileSync(path, JSON.stringify(value, null, 1) + '\n')
}

// ---------------------------------------------------------------------------------------
// Object editing

const SHT_SYMTAB = 2
const SHT_REL = 9
const SHT_ARM_EXIDX = 0x70000001
const STT_FUNC = 2
const STT_SECTION = 3

/** Sections that belong to text section `text` (its REL, exidx, extab and their RELs). */
export function dependentSections(sections: ElfSection[], text: ElfSection): ElfSection[] {
  const names = new Set(
    ['.rel', '.ARM.exidx', '.rel.ARM.exidx', '.ARM.extab', '.rel.ARM.extab'].map(
      (p) => p + text.name
    )
  )
  const direct = sections.filter(
    (s) =>
      names.has(s.name) ||
      (s.type === SHT_REL && s.info === text.index) ||
      (s.type === SHT_ARM_EXIDX && s.link === text.index)
  )
  const nested = sections.filter(
    (s) => s.type === SHT_REL && direct.some((d) => d.index === s.info)
  )
  return [...new Map([...direct, ...nested].map((s) => [s.index, s])).values()]
}

/** Rewrite named defined symbols as undefined GLOBAL NOTYPE references, in place. */
export function makeUndefined(bytes: Buffer, names: Set<string>): number {
  const elf = new ArmElf(bytes)
  let changed = 0
  for (const table of elf.sections.filter((s) => s.type === SHT_SYMTAB)) {
    elf.symbols(table).forEach((symbol, index) => {
      if (!symbol.sectionIndex || !names.has(symbol.name) || symbol.binding === 0) return
      const offset = table.offset + index * 16
      bytes.writeUInt32LE(0, offset + 4)
      bytes.writeUInt32LE(0, offset + 8)
      bytes[offset + 12] = (1 << 4) | 0
      bytes.writeUInt16LE(0, offset + 14)
      changed++
    })
  }
  return changed
}

/** Raw REL entries with their symbol index (ArmElf.relocations resolves the symbol). */
export function rawRelocations(
  elf: ArmElf,
  section: ElfSection
): { offset: number; type: number; symbolIndex: number; at: number }[] {
  if (section.type !== SHT_REL || section.entrySize !== 8) throw new Error('REL section required')
  return Array.from({ length: section.size / 8 }, (_, i) => {
    const at = section.offset + i * 8
    const info = elf.bytes.readUInt32LE(at + 4)
    return { offset: elf.bytes.readUInt32LE(at), type: info & 255, symbolIndex: info >>> 8, at }
  })
}

/**
 * Append hidden GLOBAL bridge symbols to a relocatable object: `exports` define a name at
 * (section, value); `imports` retarget every relocation that uses a local symbol index to
 * a new undefined hidden reference of that name. The new .strtab/.symtab go at the end of
 * the file and the section headers are updated; locals stay before globals.
 */
export function addBridgeSymbols(
  input: Buffer,
  exports: { name: string; section: number; value: number; type: number }[],
  imports: Map<number, string>
): Buffer {
  if (!exports.length && !imports.size) return input
  const elf = new ArmElf(input)
  const symtab = elf.sections.find((s) => s.type === SHT_SYMTAB)
  if (!symtab) throw new Error('Object without .symtab')
  const strtab = elf.sections[symtab.link]
  const strings = [Buffer.from(input.subarray(strtab.offset, strtab.offset + strtab.size))]
  let stringSize = strtab.size
  const entries: Buffer[] = [
    Buffer.from(input.subarray(symtab.offset, symtab.offset + symtab.size))
  ]
  let count = symtab.size / 16
  const add = (name: string, value: number, type: number, section: number): number => {
    const entry = Buffer.alloc(16)
    entry.writeUInt32LE(stringSize, 0)
    entry.writeUInt32LE(value, 4)
    entry[12] = (1 << 4) | type
    entry[13] = 2 // STV_HIDDEN
    entry.writeUInt16LE(section, 14)
    strings.push(Buffer.from(name + '\0'))
    stringSize += Buffer.byteLength(name) + 1
    entries.push(entry)
    return count++
  }
  for (const e of exports) add(e.name, e.value, e.type, e.section)
  const importIndex = new Map<string, number>()
  for (const name of new Set(imports.values())) importIndex.set(name, add(name, 0, 0, 0))
  const output = Buffer.from(input)
  for (const rel of elf.sections.filter((s) => s.type === SHT_REL && s.link === symtab.index))
    for (const r of rawRelocations(elf, rel)) {
      const name = imports.get(r.symbolIndex)
      if (name !== undefined) output.writeUInt32LE((importIndex.get(name)! << 8) | r.type, r.at + 4)
    }
  const align = (n: number) => (n + 3) & ~3
  const stringOffset = align(output.length)
  const stringBytes = Buffer.concat(strings)
  const symbolOffset = align(stringOffset + stringBytes.length)
  const symbolBytes = Buffer.concat(entries)
  const result = Buffer.alloc(symbolOffset + symbolBytes.length)
  output.copy(result)
  stringBytes.copy(result, stringOffset)
  symbolBytes.copy(result, symbolOffset)
  const table = result.readUInt32LE(32)
  const header = (index: number) => table + index * 40
  result.writeUInt32LE(stringOffset, header(strtab.index) + 16)
  result.writeUInt32LE(stringBytes.length, header(strtab.index) + 20)
  result.writeUInt32LE(symbolOffset, header(symtab.index) + 16)
  result.writeUInt32LE(symbolBytes.length, header(symtab.index) + 20)
  return result
}

// ---------------------------------------------------------------------------------------
// Pipeline types

interface Unit {
  source: string
  functions: string[]
  profileArgs?: string[]
  args?: string[]
}
interface Config {
  compiler: {
    seed: string
    directory: string
    version: string
    target: string
    tools: { path: string; sha256: string }[]
  }
  profile: { args: string[] }
  units: Unit[]
}
interface CatalogFunction {
  addr: string
  symbol: string
  names: string[]
  bodySize: number
  declaredSize: number
  paddingAfter: number
  sha256: string
}
interface Placement {
  row: CatalogFunction
  address: number
  name: string
  unit: number
  section: number
  offset: number
  object: number
  shares?: string
  orphan?: number
}

export interface RelinkOptions {
  config?: string
  output?: string
  vendor?: string
  jobs?: number
  /**
   * Another location of the pinned strip binary (default STRIP_TOOL.path; any other binary
   * fails the hash pin). A missing default means no stripped comparison; a missing explicit
   * path fails.
   */
  strip?: string
  /** Extra C data files (profile args), linked after the last object: e.g. pending proposals. */
  extraData?: string[]
  /**
   * Control, not part of the recipe: a zero-code object of `.global` names
   *  linked first, fixing dynsym admission order.
   */
  abiOrder?: string
  /**
   * Control, not part of the recipe: replace the libgcc objects (from the one holding
   * __gnu_thumb1_case_uqi to the end) with the genuine archive members, to measure what
   * the recovered libgcc sources still lack.
   */
  genuineLibgcc?: boolean
  /** Keep every unit symbol in every piece (control: the unit's full symbol table). */
  keepUnreferenced?: boolean
}

// ---------------------------------------------------------------------------------------
// Relink

export async function relink(root: string, options: RelinkOptions = {}): Promise<unknown> {
  const started = Date.now()
  const configPath = resolve(root, options.config ?? 'decomp/config.json')
  const out = resolve(root, options.output ?? 'out/relink')
  const vendor = resolve(root, options.vendor ?? DEFAULT_VENDOR)
  const jobs = options.jobs ?? 4
  const config = JSON.parse(readFileSync(configPath, 'utf8')) as Config
  const retailPath = join(root, 'lib/libchroisen2native.so')
  const notSetUp = missingSetup(root, config)
  if (notSetUp) throw new Error(notSetUp)
  // The scorer unpacks the compiler copy this links with.
  const toolchain = resolve(root, config.compiler.directory)
  if (!existsSync(toolchain))
    throw new Error(`${toolchain} is missing: run \`pnpm decomp:score\` first`)
  const retailBytes = readFileSync(retailPath)
  const catalog = JSON.parse(readFileSync(join(root, 'decomp/catalog.json'), 'utf8')) as {
    soSha256: string
    functions: CatalogFunction[]
  }
  if (sha(retailBytes) !== catalog.soSha256) throw new Error('Library/catalog hash mismatch')
  const retail = new ArmElf(retailBytes)

  const tc = resolve(root, config.compiler.directory)
  for (const tool of config.compiler.tools)
    if (sha(readFileSync(join(tc, tool.path))) !== tool.sha256)
      throw new Error(`Pinned tool changed: ${tool.path}`)
  const gcc = join(tc, config.compiler.tools[0].path)
  if (runSync(gcc, ['--version'], root).split('\n')[0] !== config.compiler.version)
    throw new Error('Pinned compiler identity mismatch')
  const linkTools = verifyPinned(tc, LINK_TOOLS)
  const vendorInputs = verifyPinned(vendor, VENDOR_INPUTS)
  const gold = join(tc, 'bin/arm-linux-androideabi-ld.gold')
  const objcopy = join(tc, 'bin/arm-linux-androideabi-objcopy')
  for (const sub of ['units', 'pieces', 'objects', 'data'])
    mkdirSync(join(out, sub), { recursive: true })

  // 1. Compile units (scorer cache reused only when its receipt verifies) and data files.
  const units = await pool(config.units, jobs, async (unit, index) => {
    const source = resolve(root, unit.source)
    const args = effectiveUnitArgs(config.profile.args, unit)
    const sourceHash = sha(readFileSync(source))
    const preprocessed = (await runAsync(gcc, [...args, '-E', source], root)).stdout.toString()
    const manifest = {
      compiler: config.compiler,
      args,
      source: unit.source,
      sourceHash,
      preprocessedHash: sha(preprocessed)
    }
    const manifestHash = sha(JSON.stringify(manifest))
    const cached = join(root, 'out/decomp/cache', manifestHash, 'candidate.o')
    const receipt = join(root, 'out/decomp/cache', manifestHash, 'object.json')
    const objectPath = join(out, 'units', `${String(index).padStart(3, '0')}.o`)
    let reused = false
    if (
      existsSync(cached) &&
      existsSync(receipt) &&
      (JSON.parse(readFileSync(receipt, 'utf8')) as { sha256: string }).sha256 ===
        sha(readFileSync(cached))
    ) {
      copyFileSync(cached, objectPath)
      reused = true
    } else await runAsync(gcc, [...args, '-c', source, '-o', objectPath], root)
    return {
      index,
      unit,
      args,
      manifestHash,
      reused,
      path: objectPath,
      bytes: readFileSync(objectPath)
    }
  })
  const dataSources = readdirSync(join(root, 'decomp/data'))
    .filter((name) => /^module-\d\d\.c$/.test(name))
    .sort()
  const dataObjects = new Map<number, string>()
  await pool(dataSources, jobs, async (name) => {
    const object = Number(/module-(\d\d)/.exec(name)![1])
    const path = join(out, 'data', name.replace(/\.c$/, '.o'))
    await runAsync(
      gcc,
      [...config.profile.args, '-c', join(root, 'decomp/data', name), '-o', path],
      root
    )
    dataObjects.set(object, path)
  })
  // Scaffold: javaObject's storage word, first in obj00's .bss.
  const scaffoldSource = join(out, 'data', 'scaffold-javaobject.c')
  writeFileSync(
    scaffoldSource,
    '/* relink scaffold, not recovered code: storage for the local javaObject word that the\n' +
      '   registered JNI units alias as __bss_start + 4. */\n' +
      'static void *javaObject __attribute__((used));\n'
  )
  const scaffold = join(out, 'data', 'scaffold-javaobject.o')
  runSync(gcc, [...config.profile.args, '-c', scaffoldSource, '-o', scaffold], root)

  // 2. Original objects from retail's unwind table.
  const exidx = retail.section('.ARM.exidx')
  const entries = exidxEntries(retail.atAddress(exidx.address, exidx.size), exidx.address)
  const rows = [...catalog.functions].sort((a, b) => Number(a.addr) - Number(b.addr))
  const starts = objectStarts(
    entries,
    rows.map((row) => ({ address: Number(row.addr), size: row.declaredSize }))
  )

  // 3. Placement.
  const owner = new Map<string, number>()
  config.units.forEach((unit, index) => unit.functions.forEach((name) => owner.set(name, index)))
  const elves = units.map((u) => new ArmElf(u.bytes))
  const symtabs = elves.map((elf) => elf.symbols(elf.section('.symtab')))
  // The scaffold word is only needed while no registered unit defines javaObject itself.
  const javaObjectDefined = symtabs.some((symbols) =>
    symbols.some((s) => s.name === 'javaObject' && s.sectionIndex !== 0 && s.type === 1)
  )
  const placements: Placement[] = []
  const missing: string[] = []
  const placedKey = new Map<string, Placement>()
  const moduleDefs = new Map<
    string,
    { unit: number; section: number; address: number; offset: number }
  >()
  const orphans = new Map<number, Set<string>>()
  for (const row of rows) {
    const address = Number(row.addr)
    const name = row.names.find((n) => owner.has(n))
    if (!name) {
      missing.push(row.names[0])
      continue
    }
    const hit = row.names.find((n) => moduleDefs.get(n)?.address === address)
    if (hit) {
      const def = moduleDefs.get(hit)!
      const own = owner.get(name)!
      if (own !== def.unit) {
        if (!orphans.has(own)) orphans.set(own, new Set())
        orphans.get(own)!.add(name)
      }
      placements.push({
        row,
        address,
        name: hit,
        unit: def.unit,
        section: def.section,
        offset: def.offset,
        object: objectOf(starts, address),
        shares: `${def.unit}:${def.section}`,
        orphan: own !== def.unit ? own : undefined
      })
      continue
    }
    const unit = owner.get(name)!
    const symbol = symtabs[unit].find(
      (s) => s.name === name && s.sectionIndex && s.sectionIndex < 0xff00 && s.type === STT_FUNC
    )
    if (!symbol) throw new Error(`Unit ${config.units[unit].source} does not define ${name}`)
    const key = `${unit}:${symbol.sectionIndex}`
    const offset = symbol.value & ~1
    const placement: Placement = {
      row,
      address,
      name,
      unit,
      section: symbol.sectionIndex,
      offset,
      object: objectOf(starts, address)
    }
    if (placedKey.has(key)) {
      placement.shares = key
      placements.push(placement)
      continue
    }
    placedKey.set(key, placement)
    placements.push(placement)
    const base = address - offset
    for (const s of symtabs[unit])
      if (
        s.sectionIndex === symbol.sectionIndex &&
        s.type === STT_FUNC &&
        s.binding !== 0 &&
        !moduleDefs.has(s.name)
      )
        moduleDefs.set(s.name, {
          unit,
          section: symbol.sectionIndex,
          address: base + (s.value & ~1),
          offset: s.value & ~1
        })
  }
  const heads = placements.filter((p) => !p.shares)
  const runs = cutRuns(
    heads.map((p) => ({
      unit: p.unit,
      section: p.section,
      address: p.address - p.offset,
      object: p.object
    }))
  )

  // 4. Piece objects. A unit's first run owns its data; a static function belongs to the
  // first run that references it. Other runs reach those through hidden global bridge
  // symbols (`__relink_u<unit>_<section>_<value>`), except mergeable strings, which gold
  // merges anyway: those are kept wherever referenced.
  const isText = (s: ElfSection): boolean => s.type === 1 && (s.flags & 4) !== 0 && s.size > 0
  const isStrings = (s: ElfSection): boolean => (s.flags & 0x30) === 0x30
  const firstRun = new Map<number, number>()
  runs.forEach((run, index) => {
    if (!firstRun.has(run[0].unit)) firstRun.set(run[0].unit, index)
  })
  const staticOwner = new Map<string, number>()
  const duplicated: { source: string; section: string; size: number; kind: string }[] = []
  interface Bridge {
    name: string
    section: number
    value: number
    type: number
  }
  const exportsOf = new Map<number, Map<string, Bridge>>()
  const pieces = runs.map((run, index) => {
    const unitIndex = run[0].unit
    const elf = elves[unitIndex]
    const syms = symtabs[unitIndex]
    const placedAnywhere = new Set(heads.filter((p) => p.unit === unitIndex).map((p) => p.section))
    const owns = firstRun.get(unitIndex) === index
    const nonText = elf.sections.filter(
      (s) =>
        (s.flags & 2) !== 0 &&
        s.size > 0 && // empty .text/.data/.bss stay in every piece: each run keeps its object's empty .text
        !isText(s) &&
        s.type !== SHT_ARM_EXIDX &&
        !s.name.startsWith('.ARM.extab') &&
        s.type !== SHT_REL
    )
    const keep = new Set<number>(run.map((r) => r.section))
    if (owns) for (const s of nonText) keep.add(s.index)
    const imports = new Map<number, string>()
    const queue = [...keep]
    while (queue.length) {
      const current = queue.pop()!
      const owned = [
        current,
        ...dependentSections(elf.sections, elf.sections[current]).map((d) => d.index)
      ]
      for (const rel of elf.sections.filter((s) => s.type === SHT_REL && owned.includes(s.info))) {
        for (const { symbolIndex } of rawRelocations(elf, rel)) {
          const symbol = syms[symbolIndex]
          const target = symbol.sectionIndex
          if (symbol.binding !== 0 || !target || target >= 0xff00 || keep.has(target)) continue
          const section = elf.sections[target]
          if ((section.flags & 2) === 0 || section.name.startsWith('.ARM.extab')) continue
          let home: number
          if (isStrings(section)) {
            if (!owns)
              duplicated.push({
                source: config.units[unitIndex].source,
                section: section.name,
                size: section.size,
                kind: 'strings'
              })
            home = index
          } else if (isText(section)) {
            if (placedAnywhere.has(target))
              throw new Error(
                `Local reference into a placed section: ${config.units[unitIndex].source} ${section.name}`
              )
            const key = `${unitIndex}:${target}`
            if (!staticOwner.has(key)) staticOwner.set(key, index)
            home = staticOwner.get(key)!
          } else home = firstRun.get(unitIndex)!
          if (home === index) {
            keep.add(target)
            queue.push(target)
            continue
          }
          const name = `__relink_u${unitIndex}_${target}_${symbol.value}`
          imports.set(symbolIndex, name)
          if (!exportsOf.has(home)) exportsOf.set(home, new Map())
          exportsOf.get(home)!.set(name, {
            name,
            section: target,
            value: symbol.value,
            type: symbol.type === STT_SECTION ? 0 : symbol.type
          })
        }
      }
    }
    const remove = new Set<number>()
    for (const s of elf.sections) {
      if (s.name.startsWith('.debug') || s.name.startsWith('.rel.debug')) remove.add(s.index)
      else if ((isText(s) && !keep.has(s.index)) || (nonText.includes(s) && !keep.has(s.index))) {
        remove.add(s.index)
        if (isText(s)) for (const d of dependentSections(elf.sections, s)) remove.add(d.index)
        else
          for (const d of elf.sections.filter((x) => x.type === SHT_REL && x.info === s.index))
            remove.add(d.index)
      }
    }
    // Orphaned whole-module duplicates stay defined in no piece.
    for (const name of orphans.get(unitIndex) ?? []) {
      const symbol = syms.find((s) => s.name === name && s.sectionIndex && s.sectionIndex < 0xff00)
      if (symbol && !keep.has(symbol.sectionIndex)) {
        remove.add(symbol.sectionIndex)
        for (const d of dependentSections(elf.sections, elf.sections[symbol.sectionIndex]))
          remove.add(d.index)
      }
    }
    const undefine = new Set<string>()
    for (const s of syms)
      if (
        s.sectionIndex &&
        s.sectionIndex < 0xff00 &&
        remove.has(s.sectionIndex) &&
        s.binding !== 0
      )
        undefine.add(s.name)
    for (const name of orphans.get(unitIndex) ?? []) undefine.add(name)
    // An original object only names the externs it uses: drop undefined globals that no
    // kept relocation references (GCC emits none unreferenced; the rest are other runs').
    const referenced = new Set<number>()
    for (const rel of elf.sections.filter((x) => x.type === SHT_REL && !remove.has(x.index)))
      for (const r of rawRelocations(elf, rel)) referenced.add(r.symbolIndex)
    const prune = options.keepUnreferenced
      ? []
      : syms
          .map((sym, i) => ({ sym, i }))
          .filter(
            ({ sym, i }) =>
              sym.binding !== 0 &&
              (!sym.sectionIndex || undefine.has(sym.name)) &&
              !referenced.has(i) &&
              !imports.has(i)
          )
          .map(({ sym }) => sym.name)
    return {
      prune,
      index,
      unit: unitIndex,
      object: run[0].object,
      address: run[0].address,
      remove,
      undefine,
      owns,
      imports,
      keep
    }
  })
  for (const [home, bridges] of exportsOf)
    for (const bridge of bridges.values())
      if (!pieces[home].keep.has(bridge.section))
        throw new Error(`Bridge target not kept: ${bridge.name}`)
  const piecePaths = await pool(pieces, jobs, async (piece) => {
    const elf = elves[piece.unit]
    const original: Buffer = Buffer.from(units[piece.unit].bytes)
    makeUndefined(original, piece.undefine)
    const partitioned = partitionStrings(
      original,
      piece.remove,
      runs[piece.index].map((r) => r.section)
    )
    const bytes = addBridgeSymbols(
      partitioned,
      [...(exportsOf.get(piece.index)?.values() ?? [])],
      piece.imports
    )
    const temporary = join(out, 'pieces', `${String(piece.index).padStart(4, '0')}.in.o`)
    const path = join(out, 'pieces', `${String(piece.index).padStart(4, '0')}.o`)
    writeFileSync(temporary, bytes)
    const args = [
      ...[...piece.remove].flatMap((i) => ['-R', elf.sections[i].name]),
      ...piece.prune.flatMap((name) => ['-N', name])
    ]
    await runAsync(objcopy, [...args, temporary, path], root)
    return path
  })
  const bridges = [...exportsOf.values()].reduce((sum, m) => sum + m.size, 0)

  // 5. Group per original object (address order), then the final link. The libgcc region
  // (from the object holding __gnu_thumb1_case_uqi) is retail's libgcc.a: one input object
  // per archive member, each with a plain non-empty .text. Its exidx markers only show
  // where a member without unwind entries follows an unwound one, so they do not delimit
  // members; merging several members' .text with `ld -r` would hide such a gap (the
  // CANTUNWIND at libunwind's __restore_core_regs). There each unit is its own input.
  const objectPaths: { path: string; object: number }[] = []
  const libgccRow = rows.find((row) => row.names.includes('__gnu_thumb1_case_uqi'))
  if (options.genuineLibgcc && !libgccRow) throw new Error('No libgcc region in the catalog')
  const libgccObject = libgccRow ? objectOf(starts, Number(libgccRow.addr)) : starts.length
  if (libgccRow && starts[libgccObject] !== Number(libgccRow.addr))
    throw new Error('The libgcc region does not start an original object')
  const firstLibgcc = options.genuineLibgcc ? libgccObject : starts.length
  for (const group of linkGroups(
    pieces,
    firstLibgcc,
    libgccObject,
    (unit) => config.units[unit].source
  )) {
    const name =
      group.unit === undefined
        ? `obj${String(group.object).padStart(2, '0')}.o`
        : `obj${String(group.object).padStart(2, '0')}-u${String(group.unit).padStart(3, '0')}.o`
    const path = join(out, 'objects', name)
    runSync(gold, ['-r', '-o', path, ...group.pieces.map((p) => piecePaths[p.index])], root)
    objectPaths.push({ path, object: group.object })
  }
  const libgccMembers: string[] = []
  if (options.genuineLibgcc) {
    const archive = verifyPinned(tc, { [LIBGCC_ARCHIVE.path]: LIBGCC_ARCHIVE.sha256 })[0].path
    mkdirSync(join(out, 'libgcc'), { recursive: true })
    for (const member of LIBGCC_ARCHIVE.members) {
      const path = join(out, 'libgcc', `${member}.o`)
      const bytes = spawnSync(
        join(tc, 'bin/arm-linux-androideabi-ar'),
        ['p', archive, `${member}.o`],
        {
          maxBuffer: 16 * 1024 * 1024
        }
      )
      if (bytes.status !== 0 || !bytes.stdout.length)
        throw new Error(`Missing libgcc member ${member}`)
      writeFileSync(path, bytes.stdout)
      libgccMembers.push(path)
    }
  }
  const inputs = [join(vendor, 'crtbegin_so.o')]
  if (options.abiOrder) {
    const source = join(out, 'data', 'abi-order.s')
    writeFileSync(
      source,
      abiOrderSource(JSON.parse(readFileSync(resolve(root, options.abiOrder), 'utf8')) as unknown)
    )
    const object = join(out, 'data', 'abi-order.o')
    runSync(gcc, [...config.profile.args, '-c', source, '-o', object], root)
    inputs.push(object)
  }
  objectPaths.forEach(({ path, object }, index) => {
    inputs.push(path)
    // Data files follow their object (after its last member in the libgcc region).
    if (objectPaths[index + 1]?.object === object) return
    if (object === 0 && !javaObjectDefined) inputs.push(scaffold)
    const data = dataObjects.get(object)
    if (data) inputs.push(data)
  })
  inputs.push(...libgccMembers)
  const extraData: string[] = []
  for (const [i, file] of (options.extraData ?? []).entries()) {
    const path = join(out, 'data', `extra-${i}.o`)
    runSync(gcc, [...config.profile.args, '-c', resolve(root, file), '-o', path], root)
    extraData.push(relative(root, resolve(root, file)))
    inputs.push(path)
  }
  inputs.push(join(vendor, 'crtend_so.o'))
  const library = join(out, 'libchroisen2native.so')
  const linkArgs = [
    ...GOLD_FLAGS,
    ...(options.genuineLibgcc ? ['--strip-debug'] : []),
    '-o',
    library,
    '-Map',
    `${library}.map`,
    ...inputs,
    '-L',
    vendor,
    ...NEEDED
  ]
  const linkResult = spawnSync(gold, linkArgs, { cwd: root, encoding: 'utf8' })
  writeJson(join(out, 'link.command.json'), {
    argv: [gold, ...linkArgs].map((a) => (a.startsWith(root) ? relative(root, a) : a)),
    status: linkResult.status,
    stderr: linkResult.stderr
  })
  if (linkResult.status !== 0) throw new Error(`gold failed: ${linkResult.stderr.slice(0, 4000)}`)

  // 5b. Retail's strip step, then a whole-file comparison (headers included).
  const stripTool = resolve(root, options.strip ?? STRIP_TOOL.path)
  let stripped: StrippedComparison | { run: false; reason: string }
  if (!existsSync(stripTool)) {
    // Only the default location may be absent; an explicit --strip that is missing fails.
    if (options.strip) throw new Error(`Missing strip tool: ${stripTool}`)
    stripped = { run: false, reason: `missing ${relative(root, stripTool)}` }
  } else {
    if (sha(readFileSync(stripTool)) !== STRIP_TOOL.sha256)
      throw new Error(`Pinned strip tool changed: ${stripTool}`)
    const strippedPath = join(out, 'libchroisen2native.stripped.so')
    runSync(stripTool, ['--strip-unneeded', '-o', strippedPath, library], root)
    stripped = {
      run: true,
      path: relative(root, strippedPath),
      ...fileDifferences(retail, readFileSync(strippedPath))
    }
  }

  // 6. Comparison.
  const image = new ArmElf(readFileSync(library))
  const comparison = compareImages(retail, image, {
    placements,
    units: units.map((u) => ({ source: u.unit.source, elf: elves[u.index] })),
    starts
  })
  const report = {
    schema: 1,
    note: 'Measurement only: not a match claim; per-function exactness stays with pnpm decomp:score.',
    config: relative(root, configPath),
    library: relative(root, library),
    librarySha256: sha(image.bytes),
    retailSha256: catalog.soSha256,
    identical: sha(image.bytes) === catalog.soSha256,
    stripped,
    inputs: {
      units: units.length,
      unitsReusedFromScorerCache: units.filter((u) => u.reused).length,
      dataFiles: dataSources.map((name) => `decomp/data/${name}`),
      extraData,
      abiOrderControl: options.abiOrder ?? null,
      genuineLibgccControl: options.genuineLibgcc
        ? `objects ${firstLibgcc}-${starts.length - 1}`
        : null,
      scaffolds: javaObjectDefined
        ? []
        : [`javaObject storage word (${relative(root, scaffoldSource)})`],
      vendor: vendorInputs.map((v) => ({ path: relative(root, v.path), sha256: v.sha256 })),
      linkTools: linkTools.map((v) => ({ path: relative(root, v.path), sha256: v.sha256 })),
      originalObjects: starts.length,
      pieces: pieces.length,
      missingCatalogRows: missing,
      orphanedModuleDuplicates: [...orphans].map(([unit, names]) => ({
        source: config.units[unit].source,
        names: [...names]
      })),
      bridgeSymbols: bridges,
      duplicatedSections: duplicated
    },
    ...comparison,
    seconds: Math.round((Date.now() - started) / 1000)
  }
  writeJson(join(out, 'comparison.json'), report)
  writeFileSync(join(out, 'comparison.md'), renderMarkdown(report))
  return report
}

// ---------------------------------------------------------------------------------------
// Comparison

interface SectionRow {
  name: string
  retail?: { address: string; size: number; sha256: string }
  relink?: { address: string; size: number; sha256: string }
  equal: boolean
  differingBytes?: number
  firstMismatch?: number | null
  lastMismatch?: number | null
}

export interface StrippedComparison {
  run: true
  path: string
  sha256: string
  identical: boolean
  size: number
  retailSize: number
  differingBytes: number
  /** Differing bytes per retail section; `(headers)` is everything outside the sections. */
  bySection: Record<string, number>
}

/**
 * Whole-file comparison of a stripped image with retail: the byte count that differs at
 * each file offset (a size difference counts in full), attributed to the retail section
 * whose file extent holds the offset, or to `(headers)` (ELF/program/section headers).
 */
export function fileDifferences(
  retail: ArmElf,
  bytes: Buffer
): Omit<StrippedComparison, 'run' | 'path'> {
  const extents = retail.sections
    .filter((s) => s.name && s.type !== 8)
    .map((s) => ({ name: s.name, start: s.offset, end: s.offset + s.size }))
  const bySection: Record<string, number> = {}
  let differingBytes = Math.abs(retail.bytes.length - bytes.length)
  if (differingBytes) bySection['(size)'] = differingBytes
  const length = Math.min(retail.bytes.length, bytes.length)
  for (let offset = 0; offset < length; offset++) {
    if (retail.bytes[offset] === bytes[offset]) continue
    differingBytes++
    const name = extents.find((e) => offset >= e.start && offset < e.end)?.name ?? '(headers)'
    bySection[name] = (bySection[name] ?? 0) + 1
  }
  return {
    sha256: sha(bytes),
    identical: differingBytes === 0,
    size: bytes.length,
    retailSize: retail.bytes.length,
    differingBytes,
    bySection
  }
}

/** Compare every allocated (and metadata) section by name: address, size, SHA-256, bytes. */
export function compareSections(retail: ArmElf, image: ArmElf): SectionRow[] {
  const names = [...new Set([...retail.sections, ...image.sections].map((s) => s.name))].filter(
    (n) => n && !['.symtab', '.strtab', '.shstrtab'].includes(n)
  )
  const content = (elf: ArmElf, s: ElfSection): Buffer =>
    s.type === 8 ? Buffer.alloc(0) : elf.bytes.subarray(s.offset, s.offset + s.size)
  return names.map((name) => {
    const a = retail.sections.find((s) => s.name === name)
    const b = image.sections.find((s) => s.name === name)
    const describe = (elf: ArmElf, s: ElfSection) => ({
      address: hex(s.address),
      size: s.size,
      sha256: sha(content(elf, s))
    })
    if (!a || !b)
      return {
        name,
        retail: a && describe(retail, a),
        relink: b && describe(image, b),
        equal: false
      }
    const diff = diffBytes(content(retail, a), content(image, b))
    return {
      name,
      retail: describe(retail, a),
      relink: describe(image, b),
      equal: a.address === b.address && a.size === b.size && diff.differing === 0,
      differingBytes: diff.differing,
      firstMismatch: diff.firstMismatch,
      lastMismatch: diff.lastMismatch
    }
  })
}

/** Layout-independent names for addresses in one image. */
class Namer {
  private functions: { address: number; size: number; name: string }[]
  private objects: { address: number; size: number; name: string }[]
  private plt = new Map<number, string>()
  private got = new Map<number, string>()
  private exports = new Map<number, string>()
  readonly gotBase: number
  constructor(
    private elf: ArmElf,
    functions: { address: number; size: number; name: string }[]
  ) {
    this.functions = [...functions].sort((a, b) => a.address - b.address)
    const dynsym = elf.symbols(elf.section('.dynsym'))
    for (const s of dynsym)
      if (s.type === STT_FUNC && s.sectionIndex && !this.exports.has(s.value & ~1))
        this.exports.set(s.value & ~1, s.name)
    this.objects = dynsym
      .filter((s) => s.type === 1 && s.sectionIndex && s.sectionIndex < 0xff00)
      .map((s) => ({ address: s.value, size: s.size, name: s.name }))
    const relPlt = elf.relocations(elf.section('.rel.plt'))
    const plt = elf.section('.plt')
    relPlt.forEach((r, i) => this.plt.set(plt.address + 20 + 12 * i, r.symbol.name))
    for (const r of [...elf.relocations(elf.section('.rel.dyn')), ...relPlt])
      if (r.symbol.name) this.got.set(r.offset, r.symbol.name)
    const dynamic = elf.section('.dynamic')
    let base = 0
    for (let o = dynamic.offset; o < dynamic.offset + dynamic.size; o += 8)
      if (elf.bytes.readUInt32LE(o) === 3) base = elf.bytes.readUInt32LE(o + 4)
    this.gotBase = base
  }
  /** Name a code or data address. */
  name(address: number): string {
    const plain = address & ~1
    if (this.plt.has(plain)) return `plt:${this.plt.get(plain)}`
    const fn = this.functions.find(
      (f) => plain >= f.address && plain < f.address + Math.max(f.size, 1)
    )
    if (fn) return plain === fn.address ? `fn:${fn.name}` : `fn:${fn.name}+${plain - fn.address}`
    if (this.exports.has(plain)) return `fn:${this.exports.get(plain)}`
    const object = this.objects.find(
      (o) => address >= o.address && address < o.address + Math.max(o.size, 1)
    )
    if (object)
      return address === object.address
        ? `obj:${object.name}`
        : `obj:${object.name}+${address - object.address}`
    const section = this.elf.sections.find(
      (s) => (s.flags & 2) !== 0 && address >= s.address && address < s.address + s.size
    )
    if (!section) return `abs:${hex(address)}`
    if (section.name === '.rodata' && section.type !== 8) {
      const bytes = this.elf.atAddress(
        address,
        Math.min(32, section.address + section.size - address)
      )
      const end = bytes.indexOf(0)
      const text = end > 0 ? bytes.subarray(0, end).toString('latin1') : ''
      return end > 0 && /^[\x20-\x7e\t\n\r]+$/.test(text)
        ? `str:${JSON.stringify(text)}`
        : `ro:${bytes.subarray(0, 16).toString('hex')}`
    }
    if (section.name === '.text') return `text:veneer-or-gap`
    return `${section.name}+${address - section.address}`
  }
  /** Follow a gold Thumb-to-ARM veneer (bx pc; nop; b target) to its destination. */
  follow(address: number): number {
    try {
      const code = this.elf.atAddress(address & ~1, 8)
      const veneer = isVeneer(this.elf.atAddress(address & ~1, 16), 0)
      if (veneer !== undefined) return ((address & ~1) + veneer) >>> 0
      if (code.readUInt16LE(0) === 0x4778 && code.readUInt16LE(2) === 0x46c0)
        return armBranchTarget(code.readUInt32LE(4), (address & ~1) + 4)
    } catch {
      /* not a veneer */
    }
    return address
  }
  /** A GOT slot is named by what it reaches: an imported or resolved symbol name alike. */
  slot(address: number): string {
    if (this.got.has(address)) return `got:${this.got.get(address)}`
    try {
      const target = this.name(this.elf.atAddress(address, 4).readUInt32LE(0))
      return /^(fn|obj):[^+]+$/.test(target)
        ? `got:${target.slice(target.indexOf(':') + 1)}`
        : `got:=${target}`
    } catch {
      return `got:?${hex(address)}`
    }
  }
}

const RELOCATION_TYPES: Record<number, string> = {
  2: 'ABS32',
  3: 'REL32',
  10: 'THM_CALL',
  25: 'BASE_PREL',
  26: 'GOT_BREL',
  28: 'CALL',
  29: 'JUMP24',
  30: 'THM_JUMP24',
  96: 'GOT_PREL'
}

/**
 * Where each function name is defined in a linked image: GLOBAL/WEAK definitions, plus a
 * LOCAL one (a static, e.g. libgcc's unwind-arm statics) when the image defines exactly
 * one function of that name and no global; an ambiguous static stays unresolved.
 */
export function functionAddresses(symbols: ElfSymbol[]): Map<string, number> {
  const where = new Map<string, number>()
  const locals = new Map<string, number[]>()
  for (const s of symbols) {
    if (s.type !== STT_FUNC || !s.sectionIndex || s.sectionIndex >= 0xff00) continue
    if (s.binding !== 0) where.set(s.name, s.value & ~1)
    else locals.set(s.name, [...(locals.get(s.name) ?? []), s.value & ~1])
  }
  for (const [name, addresses] of locals)
    if (!where.has(name) && addresses.length === 1) where.set(name, addresses[0])
  return where
}

function compareImages(
  retail: ArmElf,
  image: ArmElf,
  input: {
    placements: Placement[]
    units: { source: string; elf: ArmElf }[]
    starts: number[]
  }
) {
  const sections = compareSections(retail, image)
  const symtab = image.symbols(image.section('.symtab'))
  // Where each placed row landed: the relink definition of the same name.
  const where = functionAddresses(symtab)
  const retailFunctions = input.placements.map((p) => ({
    address: p.address,
    size: p.row.declaredSize,
    name: p.row.names[0]
  }))
  const relinkFunctions = input.placements
    .filter((p) => where.has(p.name))
    .map((p) => ({ address: where.get(p.name)!, size: p.row.declaredSize, name: p.row.names[0] }))
  for (const s of symtab)
    if (
      s.type === STT_FUNC &&
      s.sectionIndex &&
      s.size &&
      !relinkFunctions.some((f) => f.address === (s.value & ~1))
    )
      relinkFunctions.push({ address: s.value & ~1, size: s.size, name: `${s.name}` })
  const retailNamer = new Namer(retail, retailFunctions)
  const relinkNamer = new Namer(image, relinkFunctions)
  const text = { retail: retail.section('.text'), relink: image.section('.text') }
  const functions = {
    rows: input.placements.length,
    placedAtRetailOffset: 0,
    absent: [] as string[],
    displaced: [] as { name: string; retail: string; relink: string; delta: number }[],
    exactBytes: 0,
    relocationOnly: 0,
    codeDiffering: [] as { name: string; codeBytes: number; relocationBytes: number }[]
  }
  const relocations: Record<
    string,
    {
      total: number
      sameTarget: number
      differInCodeDifferingFunctions: number
      examples: string[]
    }
  > = {}
  // A differing word inside a function whose plain code differs (a near function) is
  // counted apart: its retail site may hold another instruction altogether.
  const anchors = { retail: Infinity, relink: Infinity }
  const record = (type: string, same: boolean, near: boolean, example: string) => {
    relocations[type] ??= {
      total: 0,
      sameTarget: 0,
      differInCodeDifferingFunctions: 0,
      examples: []
    }
    relocations[type].total++
    if (same) relocations[type].sameTarget++
    else if (near) relocations[type].differInCodeDifferingFunctions++
    else if (relocations[type].examples.length < 12) relocations[type].examples.push(example)
  }
  // Nested entry points (e.g. __aeabi_cfrcmple around __aeabi_cfcmpeq) share words: each
  // relocation word is tallied once.
  const tallied = new Set<string>()
  for (const p of input.placements) {
    const relinkAddress = where.get(p.name)
    if (relinkAddress === undefined) {
      functions.absent.push(p.row.names[0])
      continue
    }
    if (relinkAddress - text.relink.address === p.address - text.retail.address)
      functions.placedAtRetailOffset++
    else
      functions.displaced.push({
        name: p.row.names[0],
        retail: hex(p.address),
        relink: hex(relinkAddress),
        delta: relinkAddress - text.relink.address - (p.address - text.retail.address)
      })
    const elf = input.units[p.unit].elf
    const section = elf.sections[p.section]
    const symbolOffset = p.offset
    const sectionStart = { retail: p.address - p.offset, relink: relinkAddress - p.offset }
    const relocs = elf.sections
      .filter((s) => s.type === SHT_REL && s.info === section.index)
      .flatMap((s) => elf.relocations(s))
      .filter((r) => r.offset >= symbolOffset && r.offset < symbolOffset + p.row.declaredSize)
    const a = retail.atAddress(p.address, p.row.declaredSize)
    const b = image.atAddress(relinkAddress, p.row.declaredSize)
    const diff = diffBytes(
      a,
      b,
      relocs.map((r) => r.offset - symbolOffset)
    )
    if (diff.differing === 0) functions.exactBytes++
    else if (diff.differing === diff.inRelocations) functions.relocationOnly++
    else
      functions.codeDiffering.push({
        name: p.row.names[0],
        codeBytes: diff.differing - diff.inRelocations,
        relocationBytes: diff.inRelocations
      })
    // Rows sharing a section (module units) each check the relocation words of their own extent.
    for (const r of relocs) {
      const word = `${p.unit}:${p.section}:${r.offset}`
      if (tallied.has(word)) continue
      tallied.add(word)
      const type = RELOCATION_TYPES[r.type] ?? `type${r.type}`
      const at = { retail: sectionStart.retail + r.offset, relink: sectionStart.relink + r.offset }
      const addend = elf.bytes.readInt32LE(section.offset + r.offset)
      // The lowest REL32 target into a plain (non-merge) .rodata input marks where the
      // merged string pool ends in each image.
      const into = elf.sections[r.symbol.sectionIndex]
      if (r.type === 3 && into?.name.startsWith('.rodata') && (into.flags & 0x10) === 0)
        for (const side of ['retail', 'relink'] as const) {
          const elfImage = side === 'retail' ? retail : image
          try {
            const word = elfImage.atAddress(at[side], 4).readUInt32LE(0)
            const target = (word + at[side] - addend) >>> 0
            anchors[side] = Math.min(anchors[side], target)
          } catch {
            /* outside the image */
          }
        }
      const targets = (['retail', 'relink'] as const).map((side) => {
        const elfImage = side === 'retail' ? retail : image
        const namer = side === 'retail' ? retailNamer : relinkNamer
        const place = at[side]
        try {
          const word = elfImage.atAddress(place, 4).readUInt32LE(0)
          switch (r.type) {
            case 10:
            case 30:
              return namer.name(
                namer.follow(thumbBranchTarget(elfImage.atAddress(place, 4), 0, place))
              )
            case 28:
            case 29:
              return namer.name(namer.follow(armBranchTarget(word, place)))
            case 2:
              return namer.name(word - (addend | 0) + (addend | 0))
            case 3:
              return namer.name((word + place - addend) >>> 0) + (addend ? `@${addend}` : '')
            case 25:
              return (word + place - addend) >>> 0 === namer.gotBase
                ? 'GOT_ORG'
                : `not-GOT_ORG:${hex((word + place - addend) >>> 0)}`
            case 26:
              return namer.slot((word + namer.gotBase - addend) >>> 0)
            case 96:
              return namer.slot((word + place - addend) >>> 0)
            default:
              return `unsupported:${r.type}`
          }
        } catch (error) {
          return `error:${error instanceof Error ? error.message : String(error)}`
        }
      })
      record(
        type,
        targets[0] === targets[1] && !targets[0].startsWith('unsupported'),
        diff.differing !== diff.inRelocations,
        `${p.row.names[0]}+${r.offset - symbolOffset}: ${targets[0]} vs ${targets[1]}`
      )
    }
  }
  // String pool: the merged strings before the first anchor block, in order.
  const pool = (elf: ArmElf, end: number): string[] => {
    const rodata = elf.section('.rodata')
    if (!Number.isFinite(end) || end <= rodata.address) return []
    return elf
      .atAddress(rodata.address, Math.min(end, rodata.address + rodata.size) - rodata.address)
      .toString('latin1')
      .split('\0')
      .filter((text) => text.length > 0)
  }
  const retailPool = pool(retail, anchors.retail)
  const relinkPool = pool(image, anchors.relink)
  const stringPool = {
    retailBytes: anchors.retail - retail.section('.rodata').address,
    relinkBytes: anchors.relink - image.section('.rodata').address,
    retailStrings: retailPool.length,
    relinkStrings: relinkPool.length,
    sameSet:
      retailPool.length === relinkPool.length &&
      [...retailPool].sort().join('\0') === [...relinkPool].sort().join('\0'),
    sameIndex: retailPool.filter((text, i) => relinkPool[i] === text).length,
    inRetailRelativeOrder: orderedSubsequence(retailPool, relinkPool)
  }
  // Dynamic symbols: names, order and data-object placement.
  const dyn = (elf: ArmElf) => elf.symbols(elf.section('.dynsym')).slice(1)
  const retailDyn = dyn(retail)
  const relinkDyn = dyn(image)
  const relinkByName = new Map(relinkDyn.map((s) => [s.name, s]))
  const retailNames = new Set(retailDyn.map((s) => s.name))
  const sectionOffset = (elf: ArmElf, s: ElfSymbol) => {
    const section = elf.sections[s.sectionIndex]
    return section ? `${section.name}+${s.value - section.address}` : 'undefined'
  }
  const dataObjects = retailDyn.filter(
    (s) => s.type === 1 && s.sectionIndex && s.sectionIndex < 0xff00
  )
  const dynamicSymbols = {
    retail: retailDyn.length,
    relink: relinkDyn.length,
    sameIndex: retailDyn.filter((s, i) => relinkDyn[i]?.name === s.name).length,
    inRetailRelativeOrder: orderedSubsequence(
      retailDyn.map((s) => s.name),
      relinkDyn.map((s) => s.name)
    ),
    sameOrder:
      retailDyn.length === relinkDyn.length &&
      retailDyn.every((s, i) => relinkDyn[i].name === s.name),
    outOfOrder: outOfOrder(
      retailDyn.map((s) => s.name),
      relinkDyn.map((s) => s.name)
    ),
    missing: retailDyn.filter((s) => !relinkByName.has(s.name)).map((s) => s.name),
    extra: relinkDyn.filter((s) => !retailNames.has(s.name)).map((s) => s.name),
    dataObjects: dataObjects.length,
    dataObjectsAtRetailOffset: dataObjects.filter((s) => {
      const t = relinkByName.get(s.name)
      return t && t.size === s.size && sectionOffset(image, t) === sectionOffset(retail, s)
    }).length,
    dataObjectsWrong: dataObjects
      .filter((s) => {
        const t = relinkByName.get(s.name)
        return !t || t.size !== s.size || sectionOffset(image, t) !== sectionOffset(retail, s)
      })
      .slice(0, 40)
      .map((s) => {
        const t = relinkByName.get(s.name)
        return {
          name: s.name,
          retail: sectionOffset(retail, s),
          relink: t ? sectionOffset(image, t) : 'missing',
          size: [s.size, t?.size]
        }
      })
  }
  const exidx = (elf: ArmElf) => {
    const s = elf.section('.ARM.exidx')
    return exidxEntries(elf.atAddress(s.address, s.size), s.address)
  }
  const markers = (elf: ArmElf) => exidx(elf).filter((e) => e.cantUnwind).length
  const veneers = (elf: ArmElf, namer: Namer): string[] => {
    const s = elf.section('.text')
    const bytes = elf.atAddress(s.address, s.size)
    const targets: string[] = []
    for (let o = 0; o + 16 <= bytes.length; o += 4) {
      const veneer = isVeneer(bytes, o)
      if (veneer !== undefined) targets.push(namer.name((s.address + o + veneer) >>> 0))
    }
    return targets.sort()
  }
  const multiset = (a: string[], b: string[]) => {
    const rest = [...b]
    return a.filter((x) => {
      const i = rest.indexOf(x)
      if (i < 0) return true
      rest.splice(i, 1)
      return false
    })
  }
  const retailVeneers = veneers(retail, retailNamer)
  const relinkVeneers = veneers(image, relinkNamer)
  return {
    sections,
    stringPool,
    sectionOrder: {
      retail: retail.sections.filter((s) => s.flags & 2).map((s) => s.name),
      relink: image.sections.filter((s) => s.flags & 2).map((s) => s.name)
    },
    functions: {
      ...functions,
      displaced: functions.displaced.slice(0, 60),
      displacedCount: functions.displaced.length
    },
    relocations,
    dynamicSymbols: {
      ...dynamicSymbols,
      missing: dynamicSymbols.missing.slice(0, 60),
      missingCount: dynamicSymbols.missing.length,
      extra: dynamicSymbols.extra.slice(0, 60),
      extraCount: dynamicSymbols.extra.length
    },
    unwind: {
      retailEntries: exidx(retail).length,
      relinkEntries: exidx(image).length,
      retailCantUnwind: markers(retail),
      relinkCantUnwind: markers(image)
    },
    veneers: {
      retail: retailVeneers.length,
      relink: relinkVeneers.length,
      retailOnlyTargets: multiset(retailVeneers, relinkVeneers),
      relinkOnlyTargets: multiset(relinkVeneers, retailVeneers)
    }
  }
}

// ---------------------------------------------------------------------------------------
// Markdown

interface Report {
  identical: boolean
  stripped: StrippedComparison | { run: false; reason: string }
  librarySha256: string
  config: string
  inputs: {
    units: number
    pieces: number
    originalObjects: number
    missingCatalogRows: string[]
    duplicatedSections: unknown[]
    scaffolds: string[]
  }
  sections: SectionRow[]
  functions: {
    rows: number
    placedAtRetailOffset: number
    exactBytes: number
    relocationOnly: number
    codeDiffering: { name: string; codeBytes: number }[]
    absent: string[]
    displacedCount: number
  }
  relocations: Record<
    string,
    { total: number; sameTarget: number; differInCodeDifferingFunctions: number }
  >
  dynamicSymbols: {
    retail: number
    relink: number
    sameOrder: boolean
    sameIndex: number
    inRetailRelativeOrder: number
    outOfOrder: string[]
    missingCount: number
    extraCount: number
    dataObjects: number
    dataObjectsAtRetailOffset: number
  }
  stringPool: {
    retailBytes: number
    relinkBytes: number
    retailStrings: number
    relinkStrings: number
    sameSet: boolean
    sameIndex: number
    inRetailRelativeOrder: number
  }
  unwind: {
    retailEntries: number
    relinkEntries: number
    retailCantUnwind: number
    relinkCantUnwind: number
  }
  veneers: {
    retail: number
    relink: number
    retailOnlyTargets: string[]
    relinkOnlyTargets: string[]
  }
}

/** Render the comparison as a short Markdown summary (the JSON has every detail). */
export function renderMarkdown(report: Report): string {
  const cell = (s?: { address: string; size: number }) => (s ? `${s.address} / ${s.size}` : '—')
  const f = report.functions
  return [
    `# Relink comparison`,
    '',
    `Byte-identical: **${report.identical ? 'yes' : 'no'}** (relink SHA-256 \`${report.librarySha256.slice(0, 16)}…\`). Config \`${report.config}\`; ${report.inputs.units} units, ${report.inputs.pieces} pieces, ${report.inputs.originalObjects} original objects. Scaffolds: ${report.inputs.scaffolds.join('; ')}.`,
    '',
    report.stripped.run
      ? `Stripped file (r10e strip --strip-unneeded): byte-identical **${report.stripped.identical ? 'yes' : 'no'}**, ${report.stripped.size} B (retail ${report.stripped.retailSize} B), ${report.stripped.differingBytes} B differ${
          Object.keys(report.stripped.bySection).length
            ? ` (${Object.entries(report.stripped.bySection)
                .map(([name, count]) => `${name} ${count}`)
                .join(', ')})`
            : ''
        }.`
      : `Stripped file: not compared (${report.stripped.reason}).`,
    '',
    '| Section | Retail addr / size | Relink addr / size | Differing bytes | Equal |',
    '| --- | --- | --- | ---: | --- |',
    ...report.sections.map(
      (s) =>
        `| ${s.name} | ${cell(s.retail)} | ${cell(s.relink)} | ${s.differingBytes ?? '—'} | ${s.equal ? 'yes' : 'no'} |`
    ),
    '',
    `Functions: ${f.rows} rows; ${f.placedAtRetailOffset} at retail .text offset (${f.displacedCount} displaced, ${f.absent.length} absent); bytes equal ${f.exactBytes}, relocation-word-only ${f.relocationOnly}, code differing ${f.codeDiffering.length} (${f.codeDiffering.reduce((a, b) => a + b.codeBytes, 0)} B).`,
    '',
    '| Relocation | Words | Same target | Differ in code-differing functions | Differ elsewhere |',
    '| --- | ---: | ---: | ---: | ---: |',
    ...Object.entries(report.relocations).map(
      ([type, r]) =>
        `| ${type} | ${r.total} | ${r.sameTarget} | ${r.differInCodeDifferingFunctions} | ${r.total - r.sameTarget - r.differInCodeDifferingFunctions} |`
    ),
    '',
    `Dynsym: retail ${report.dynamicSymbols.retail}, relink ${report.dynamicSymbols.relink}, same order ${report.dynamicSymbols.sameOrder ? 'yes' : 'no'} (${report.dynamicSymbols.sameIndex} at the same index, ${report.dynamicSymbols.inRetailRelativeOrder} in retail relative order${report.dynamicSymbols.outOfOrder.length ? `; out of order: ${report.dynamicSymbols.outOfOrder.slice(0, 20).join(', ')}${report.dynamicSymbols.outOfOrder.length > 20 ? ', …' : ''}` : ''}), missing ${report.dynamicSymbols.missingCount}, extra ${report.dynamicSymbols.extraCount}; data objects at retail offset ${report.dynamicSymbols.dataObjectsAtRetailOffset}/${report.dynamicSymbols.dataObjects}.`,
    `String pool: retail ${report.stringPool.retailStrings} strings / ${report.stringPool.retailBytes} B, relink ${report.stringPool.relinkStrings} / ${report.stringPool.relinkBytes} B; same set ${report.stringPool.sameSet ? 'yes' : 'no'}, ${report.stringPool.sameIndex} at the same index, ${report.stringPool.inRetailRelativeOrder} in retail relative order.`,
    `Unwind: entries ${report.unwind.relinkEntries}/${report.unwind.retailEntries}, CANTUNWIND ${report.unwind.relinkCantUnwind}/${report.unwind.retailCantUnwind}. Veneers: ${report.veneers.relink} (retail ${report.veneers.retail}); retail-only targets ${report.veneers.retailOnlyTargets.join(', ') || 'none'}; relink-only ${report.veneers.relinkOnlyTargets.join(', ') || 'none'}.`,
    `Missing catalog rows: ${report.inputs.missingCatalogRows.length}; duplicated sections: ${report.inputs.duplicatedSections.length}.`,
    ''
  ].join('\n')
}

if (process.argv[1] && resolve(process.argv[1]) === fileURLToPath(import.meta.url)) {
  const args = process.argv.slice(2)
  const options: RelinkOptions = {}
  let root = resolve(import.meta.dirname, '../..')
  for (let index = 0; index < args.length; index++) {
    const arg = args[index]
    const value = args[index + 1]
    if (value === undefined || value.startsWith('--'))
      throw new Error(
        'Usage: pnpm decomp:relink [--config path] [--output dir] [--vendor dir] [--jobs n] [--extra-data file.c] [--keep-unreferenced yes] [--abi-order names.json] [--genuine-libgcc yes] [--strip tool] [--root dir]'
      )
    if (arg === '--config') options.config = value
    else if (arg === '--output') options.output = value
    else if (arg === '--vendor') options.vendor = value
    else if (arg === '--jobs') options.jobs = Number(value)
    else if (arg === '--root') root = resolve(value)
    else if (arg === '--extra-data') (options.extraData ??= []).push(value)
    else if (arg === '--keep-unreferenced' && value === 'yes') options.keepUnreferenced = true
    else if (arg === '--abi-order') options.abiOrder = value
    else if (arg === '--strip') options.strip = value
    else if (arg === '--genuine-libgcc' && value === 'yes') options.genuineLibgcc = true
    else throw new Error(`Unknown option ${arg}`)
    index++
  }
  try {
    console.log(renderMarkdown((await relink(root, options)) as Report))
  } catch (error) {
    console.error(error instanceof Error ? error.message : error)
    process.exitCode = 1
  }
}
