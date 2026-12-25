/*
 * No package.json script runs this module directly. tools/src/relocations.ts imports it
 * to resolve relocations against writable data objects (.data, .bss, COMMON)
 * that a candidate unit defines itself, and tools/src/match-score.ts builds one
 * DataLink over every compiled unit of a run.
 *
 * - A GLOBAL default-visibility OBJECT resolves by name to the one retail .dynsym
 *   OBJECT of that name, with equal size, the same storage kind (.data, or .bss
 *   for .bss/COMMON) and an address that satisfies the candidate's alignment.
 *   This is the address an `extern` declaration of the same object already gets.
 * - A LOCAL or hidden object (a `static`, or a hidden definition and its hidden
 *   `extern` users in other units) has no retail symbol. Its address is proven
 *   only from the retail layout, never from the function being scored: the
 *   stripped library's .data/.bss minus every exported object leaves gaps; a gap
 *   that is not alignment padding before the next exported object is an
 *   unexported object. A LOCAL/hidden identity binds to such a gap only when
 *   exactly one gap fits its kind, exact size and alignment (and, for .data, its
 *   initializer bytes with no relocations on either side), and no other
 *   identity of the run fits that gap. A function that names the bound object
 *   at a place where the original names something else stays `near`: the
 *   resolved word is still compared, not copied from the original.
 *
 * The registry spans the configured units of one run. A subset configuration
 * sees fewer competing identities than the full one; the full run decides.
 */
import type { ArmElf, ElfSymbol } from './elf.js'

const SHN_COMMON = 0xfff2
const STT_OBJECT = 1
const STB_LOCAL = 0
const STB_GLOBAL = 1
const STV_DEFAULT = 0
const STV_HIDDEN = 2

export type DataKind = 'data' | 'bss'

/** sh_addralign, read from the section header (0 and 1 both mean unaligned). */
function sectionAlignment(elf: ArmElf, index: number): number {
  const table = elf.bytes.readUInt32LE(32)
  const alignment = elf.bytes.readUInt32LE(table + index * 40 + 32)
  return alignment === 0 ? 1 : alignment
}

/**
 * The storage kind of a candidate section: `.data`/`.data.*` PROGBITS (not
 * `.data.rel*`) or `.bss`/`.bss.*` NOBITS, writable, allocated, not executable,
 * not TLS. SHN_COMMON is .bss. Anything else is not writable data.
 */
export function candidateDataKind(object: ArmElf, sectionIndex: number): DataKind | null {
  if (sectionIndex === SHN_COMMON) return 'bss'
  if (sectionIndex === 0 || sectionIndex >= 0xff00) return null
  const section = object.sections[sectionIndex]
  if (!section || (section.flags & 7) !== 3 || (section.flags & 0x400) !== 0) return null
  if (
    section.type === 1 &&
    (section.name === '.data' ||
      (section.name.startsWith('.data.') && !section.name.startsWith('.data.rel')))
  )
    return 'data'
  if (section.type === 8 && (section.name === '.bss' || section.name.startsWith('.bss.')))
    return 'bss'
  return null
}

/** The one retail `.data` (PROGBITS) or `.bss` (NOBITS) output section, write+alloc. */
function retailDataSection(target: ArmElf, kind: DataKind) {
  const name = kind === 'data' ? '.data' : '.bss'
  const type = kind === 'data' ? 1 : 8
  const sections = target.sections.filter((entry) => entry.name === name)
  const section = sections[0]
  if (sections.length !== 1 || !section || section.type !== type || (section.flags & 7) !== 3)
    return null
  return section
}

/** Alignment a candidate object needs: COMMON's st_value, else its section's, capped by its offset. */
function objectAlignment(object: ArmElf, symbol: ElfSymbol): number {
  if (symbol.sectionIndex === SHN_COMMON) return symbol.value
  const section = sectionAlignment(object, symbol.sectionIndex)
  const low = symbol.value & -symbol.value
  return low === 0 ? section : Math.min(section, low)
}

function powerOfTwo(value: number): boolean {
  return Number.isSafeInteger(value) && value > 0 && (value & (value - 1)) === 0
}

function reject(name: string, why: string): never {
  throw new Error(`Unsupported object-local reference: ${name} (${why})`)
}

/**
 * Case (a): a GLOBAL default-visibility OBJECT defined in the unit's writable data.
 * Returns the retail .dynsym address of the one same-named object of equal size,
 * kind and compatible alignment; any disagreement throws.
 */
export function exportedDataObject(target: ArmElf, object: ArmElf, symbol: ElfSymbol): number {
  const name = symbol.name
  const kind = candidateDataKind(object, symbol.sectionIndex)
  if (
    !kind ||
    symbol.type !== STT_OBJECT ||
    symbol.binding !== STB_GLOBAL ||
    symbol.visibility !== STV_DEFAULT ||
    name === '' ||
    symbol.size <= 0
  )
    reject(name, 'not a sized GLOBAL default-visibility data object')
  const definitions = object
    .symbols(object.section('.symtab'))
    .filter((entry) => entry.name === name && entry.sectionIndex !== 0)
  if (definitions.length !== 1) reject(name, `${definitions.length} definitions in the unit`)
  const alignment = objectAlignment(object, symbol)
  if (!powerOfTwo(alignment)) reject(name, 'invalid alignment')
  const exports = target
    .symbols(target.section('.dynsym'))
    .filter((entry) => entry.name === name && entry.sectionIndex !== 0)
  const exported = exports[0]
  if (exports.length !== 1 || !exported) reject(name, `${exports.length} original definitions`)
  if (
    exported.type !== STT_OBJECT ||
    exported.binding !== STB_GLOBAL ||
    exported.visibility !== STV_DEFAULT
  )
    reject(name, 'original is not a GLOBAL default-visibility object')
  if (exported.size !== symbol.size)
    reject(name, `size ${symbol.size} differs from the original ${exported.size}`)
  const section = retailDataSection(target, kind)
  if (
    !section ||
    exported.value < section.address ||
    exported.value + exported.size > section.address + section.size
  )
    reject(name, `original is not in .${kind}`)
  if (exported.value % alignment !== 0) reject(name, `original is not ${alignment}-byte aligned`)
  return exported.value
}

interface Slot {
  kind: DataKind
  address: number
  size: number
}

/**
 * Retail writable-data ranges that no exported OBJECT covers and that are not
 * alignment padding: a gap is padding when the next exported object starts at
 * the first multiple of some power of two a <= the section alignment after the
 * gap's start (so the gap is shorter than a). A gap at the section end is never
 * padding.
 */
export function unexportedSlots(target: ArmElf): Slot[] {
  const exported = target
    .symbols(target.section('.dynsym'))
    .filter((entry) => entry.sectionIndex !== 0 && entry.size > 0 && entry.type === STT_OBJECT)
  const slots: Slot[] = []
  for (const kind of ['data', 'bss'] as const) {
    const section = retailDataSection(target, kind)
    if (!section) continue
    const end = section.address + section.size
    const maximum = sectionAlignment(target, section.index)
    const inside = exported
      .filter((entry) => entry.value < end && entry.value + entry.size > section.address)
      .sort((left, right) => left.value - right.value)
    let cursor = section.address
    const gap = (start: number, next: number | null) => {
      if (next !== null) {
        for (let alignment = 2; alignment <= maximum; alignment *= 2)
          if (next % alignment === 0 && next - start < alignment) return
      }
      slots.push({ kind, address: start, size: (next ?? end) - start })
    }
    for (const entry of inside) {
      if (entry.value > cursor) gap(cursor, entry.value)
      cursor = Math.max(cursor, entry.value + entry.size)
    }
    if (cursor < end) gap(cursor, null)
  }
  return slots
}

interface Identity {
  key: string
  object: ArmElf
  symbol: ElfSymbol
  kind: DataKind
  alignment: number
}

/**
 * The LOCAL and hidden writable data objects of every unit in one scorer run, and
 * their proven retail addresses. Construction only records identities; slot
 * binding is computed once, on first use, and every failure is per identity.
 */
export class DataLink {
  private readonly identities = new Map<string, Identity>()
  private readonly invalid = new Map<string, string>()
  private readonly byObject = new Map<ArmElf, Identity[]>()
  /** Every LOCAL/hidden writable definition of the run, valid or not: all of them compete for slots. */
  private readonly contenders: Identity[] = []
  /** Hidden undefined names that retail does not export and no unit of the run defines. */
  private readonly orphans = new Set<string>()
  private bound: Map<string, number | string> | null = null

  constructor(
    readonly target: ArmElf,
    objects: Iterable<ArmElf>
  ) {
    const exported = new Set(
      target
        .symbols(target.section('.dynsym'))
        .filter((entry) => entry.sectionIndex !== 0)
        .map((entry) => entry.name)
    )
    const defined = new Set<string>()
    const hiddenUses = new Set<string>()
    let index = 0
    for (const object of new Set(objects)) {
      const own: Identity[] = []
      this.byObject.set(object, own)
      const symbols = object.symbols(object.section('.symtab'))
      for (const symbol of symbols) {
        if (symbol.sectionIndex === 0) {
          if (symbol.visibility === STV_HIDDEN && symbol.name !== '') hiddenUses.add(symbol.name)
          continue
        }
        defined.add(symbol.name)
        if (symbol.type !== STT_OBJECT) continue
        const kind = candidateDataKind(object, symbol.sectionIndex)
        if (!kind) continue
        const local = symbol.binding === STB_LOCAL && symbol.visibility === STV_DEFAULT
        const hidden = symbol.binding === STB_GLOBAL && symbol.visibility === STV_HIDDEN
        if (!local && !hidden) continue
        const key = hidden
          ? `hidden:${symbol.name}`
          : `local:${index}:${symbol.sectionIndex}:${symbol.value}:${symbol.name}`
        const alignment = objectAlignment(object, symbol)
        const identity: Identity = { key, object, symbol, kind, alignment }
        own.push(identity)
        this.contenders.push(identity)
        if (this.identities.has(key) || this.invalid.has(key)) {
          this.identities.delete(key)
          this.invalid.set(key, 'defined more than once in this run')
        } else if (symbol.size <= 0 || symbol.name === '' || !powerOfTwo(alignment)) {
          this.invalid.set(key, 'unsized, unnamed or unaligned definition')
        } else if (hidden && exported.has(symbol.name)) {
          // A hidden symbol never reaches .dynsym; the original's export is another object.
          this.invalid.set(key, 'hidden definition of a name the original exports')
        } else this.identities.set(key, identity)
      }
      index++
    }
    for (const name of hiddenUses)
      if (!exported.has(name) && !defined.has(name)) this.orphans.add(name)
  }

  /** Slots one contender could occupy; an invalid alignment does not narrow them. */
  private fits(identity: Identity, slots: Slot[]): Slot[] {
    return slots.filter(
      (slot) =>
        slot.kind === identity.kind &&
        slot.size === identity.symbol.size &&
        (!powerOfTwo(identity.alignment) || slot.address % identity.alignment === 0) &&
        this.contentFits(identity, slot)
    )
  }

  private bindAll(): Map<string, number | string> {
    if (this.bound) return this.bound
    const bound = new Map<string, number | string>()
    this.bound = bound
    let slots: Slot[] = []
    try {
      slots = unexportedSlots(this.target)
    } catch (error) {
      for (const key of this.identities.keys())
        bound.set(key, `original layout unreadable: ${(error as Error).message}`)
      return bound
    }
    if (this.orphans.size > 0) {
      const names = [...this.orphans].sort().slice(0, 3).join(', ')
      for (const key of this.identities.keys())
        bound.set(key, `hidden undefined name(s) without a definition in this run: ${names}`)
      return bound
    }
    const fits = new Map(this.contenders.map((entry) => [entry, this.fits(entry, slots)] as const))
    for (const identity of this.identities.values()) {
      const candidates = fits.get(identity)!
      if (candidates.length !== 1) {
        bound.set(
          identity.key,
          `${candidates.length} unexported original .${identity.kind} slots fit ${identity.symbol.size} B`
        )
        continue
      }
      const slot = candidates[0]
      const rivals = this.contenders.filter(
        (entry) => entry !== identity && fits.get(entry)!.includes(slot)
      )
      bound.set(
        identity.key,
        rivals.length > 0
          ? `original slot 0x${slot.address.toString(16)} also fits ${rivals.length} other object(s)`
          : slot.address
      )
    }
    // Objects of one input section move together: every LOCAL/hidden object and every exported
    // GLOBAL in that section must bind, and all must agree on one section base.
    for (const [object, own] of this.byObject) {
      const sections = new Set(
        own
          .filter((entry) => entry.symbol.sectionIndex !== SHN_COMMON)
          .map((entry) => entry.symbol.sectionIndex)
      )
      for (const sectionIndex of sections) {
        const members = own.filter((entry) => entry.symbol.sectionIndex === sectionIndex)
        const bases = new Set<number | string>()
        for (const entry of members) {
          const address = this.invalid.has(entry.key) ? undefined : bound.get(entry.key)
          bases.add(typeof address === 'number' ? address - entry.symbol.value : 'unbound')
        }
        for (const symbol of object.symbols(object.section('.symtab'))) {
          if (
            symbol.sectionIndex !== sectionIndex ||
            symbol.type !== STT_OBJECT ||
            symbol.binding !== STB_GLOBAL ||
            symbol.visibility !== STV_DEFAULT
          )
            continue
          try {
            bases.add(exportedDataObject(this.target, object, symbol) - symbol.value)
          } catch {
            bases.add('unbound')
          }
        }
        if (bases.size > 1)
          for (const entry of members)
            if (typeof bound.get(entry.key) === 'number')
              bound.set(entry.key, 'objects of one input section do not share one original base')
      }
    }
    return bound
  }

  /** .data needs equal initializer bytes, with no relocation in the candidate or retail range. */
  private contentFits(identity: Identity, slot: Slot): boolean {
    if (identity.kind === 'bss') return true
    const { object, symbol } = identity
    const section = object.sections[symbol.sectionIndex]
    const tables = object.sections.filter(
      (entry) => (entry.type === 9 || entry.type === 4) && entry.info === section.index
    )
    const relocated =
      tables.some((entry) => entry.type === 4) ||
      tables.some((entry) =>
        object
          .relocations(entry)
          .some((rel) => rel.offset < symbol.value + symbol.size && rel.offset + 4 > symbol.value)
      )
    if (relocated) return false
    const dynamic = this.target.sections
      .filter((entry) => entry.type === 9 && (entry.flags & 2) !== 0)
      .some((entry) =>
        this.target
          .relocations(entry)
          .some((rel) => rel.offset < slot.address + slot.size && rel.offset + 4 > slot.address)
      )
    if (dynamic) return false
    const start = section.offset + symbol.value
    return this.target
      .atAddress(slot.address, slot.size)
      .equals(object.bytes.subarray(start, start + symbol.size))
  }

  private address(key: string, name: string): number {
    const why = this.invalid.get(key)
    if (why !== undefined) reject(name, why)
    if (!this.identities.has(key)) reject(name, 'no definition in this run')
    const result = this.bindAll().get(key)
    if (typeof result !== 'number') reject(name, result ?? 'unbound')
    return result
  }

  /** A LOCAL or hidden OBJECT defined in `object`: its proven retail address. */
  definedObject(object: ArmElf, symbol: ElfSymbol): number {
    const own = this.byObject.get(object)
    if (!own) reject(symbol.name, 'unit is not part of this run')
    const matches = own.filter(
      (entry) =>
        entry.symbol.sectionIndex === symbol.sectionIndex &&
        entry.symbol.value === symbol.value &&
        entry.symbol.size === symbol.size &&
        entry.symbol.name === symbol.name &&
        entry.symbol.binding === symbol.binding &&
        entry.symbol.visibility === symbol.visibility
    )
    if (matches.length !== 1) reject(symbol.name, 'ambiguous definition')
    return this.address(matches[0].key, symbol.name)
  }

  /** A hidden undefined reference: the one hidden definition of `name` in this run. */
  hiddenObject(name: string): { address: number; size: number } {
    const key = `hidden:${name}`
    const address = this.address(key, name)
    return { address, size: this.identities.get(key)!.symbol.size }
  }
}
