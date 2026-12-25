/*
 * Matching helper for defined ARM veneers used by the scorer/relocation path.
 * No pnpm alias; imported from matching tooling that needs veneer context.
 */
import type { ArmElf, ElfSection, ElfSymbol } from './elf.js'

/** Inputs for validating a candidate defined-ARM veneer against the original ELF. */
export interface DefinedArmVeneerContext {
  readonly target: Readonly<ArmElf>
  readonly candidate: {
    readonly thumb: boolean
    readonly size: number
    readonly bytes: Readonly<Buffer>
    readonly relocationOffset: number
    readonly referenceSectionIndex: number
  }
  readonly originalFunctionName: string
  readonly originalFunctionAddress: number
  /**
   * Its extent is then the catalog row the scorer compares in full; it must lie in one executable section
   * and overlap no exported function.
   */
  readonly originalFunctionSize?: number
  readonly referencedOriginalSymbolName: string
  readonly thumbCallAddend: (bytes: Buffer, offset: number) => number
}

function end(address: number, size: number): number {
  if (
    !Number.isSafeInteger(address) ||
    !Number.isSafeInteger(size) ||
    address < 0 ||
    size < 0 ||
    address > 0xffffffff ||
    address + size > 0x100000000
  )
    throw new Error('Invalid ARM address range')
  return address + size
}

function owned(target: Readonly<ArmElf>, address: number, size: number): ElfSection {
  const limit = end(address, size)
  // Count partial overlaps too: a second mapping must not hide inside the evidence.
  const owners = target.sections.filter(
    (s) => (s.flags & 2) !== 0 && s.address < limit && end(s.address, s.size) > address
  )
  const s = owners[0]
  if (
    owners.length !== 1 ||
    s.type !== 1 ||
    (s.flags & 7) !== 6 ||
    address < s.address ||
    limit > end(s.address, s.size) ||
    !Number.isSafeInteger(s.offset) ||
    s.offset < 0 ||
    s.offset + s.size > target.bytes.length
  )
    throw new Error('Expected unique non-writable executable file-backed section ownership')
  return s
}

function read(target: Readonly<ArmElf>, address: number, size: number): Buffer {
  const s = owned(target, address, size)
  const offset = s.offset + address - s.address
  return Buffer.from(target.bytes.subarray(offset, offset + size))
}

function unique(symbols: readonly ElfSymbol[], name: string): ElfSymbol {
  const matches = symbols.filter((s) => s.name === name && s.sectionIndex !== 0)
  if (matches.length !== 1 || matches[0].type !== 2)
    throw new Error(`Expected unique defined STT_FUNC: ${name}`)
  return matches[0]
}

function declared(target: Readonly<ArmElf>, symbol: ElfSymbol, size: number): void {
  const section = owned(target, symbol.value - (symbol.value % 2), size)
  if (
    symbol.sectionIndex <= 0 ||
    symbol.sectionIndex >= 0xff00 ||
    target.sections[symbol.sectionIndex] !== section ||
    section.index !== symbol.sectionIndex
  )
    throw new Error('Function declared section disagrees with executable ownership')
}

/** Only the corresponding original BL proves entry into this otherwise unnamed stub. */
export function resolveDefinedArmVeneer(context: DefinedArmVeneerContext): number {
  const { target, candidate, originalFunctionAddress: base, thumbCallAddend: decode } = context
  const offset = candidate.relocationOffset
  if (candidate.referenceSectionIndex !== 0)
    throw new Error('Defined ARM veneer requires an undefined candidate reference')
  if (!candidate.thumb) throw new Error('Defined ARM veneer requires a Thumb candidate')
  end(base, candidate.size)
  if (
    base % 2 !== 0 ||
    !Number.isSafeInteger(offset) ||
    offset < 0 ||
    offset % 2 !== 0 ||
    offset + 4 > candidate.size ||
    offset + 4 > candidate.bytes.length
  )
    throw new Error('Candidate call outside function or unaligned')
  // Copies keep a decoder callback from mutating either supplied image.
  if (decode(Buffer.from(candidate.bytes.subarray(offset, offset + 4)), 0) !== -4)
    throw new Error('Defined ARM veneer requires canonical Thumb BL addend -4')
  const tables = target.sections.filter((s) => s.name === '.dynsym')
  if (tables.length !== 1 || tables[0].type !== 11)
    throw new Error('Expected unique dynamic symbol table')
  const symbols = target.symbols(tables[0])
  const exported = symbols.filter(
    (s) => s.name === context.originalFunctionName && s.sectionIndex !== 0
  )
  if (exported.length === 0 && context.originalFunctionSize !== undefined) {
    const size = context.originalFunctionSize
    if (!Number.isSafeInteger(size) || size <= 0 || offset + 4 > size)
      throw new Error('Original Thumb function identity or call extent disagrees')
    owned(target, base, size)
    for (const symbol of symbols) {
      if (symbol.type !== 2 || symbol.sectionIndex === 0 || symbol.size === 0) continue
      const start = symbol.value - (symbol.value % 2)
      if (start < end(base, size) && end(start, symbol.size) > base)
        throw new Error('Static caller extent overlaps an exported function')
    }
  } else {
    const original = unique(symbols, context.originalFunctionName)
    if (original.value !== base + 1 || original.size <= 0 || offset + 4 > original.size)
      throw new Error('Original Thumb function identity or call extent disagrees')
    declared(target, original, original.size)
  }
  const callee = unique(symbols, context.referencedOriginalSymbolName)
  if (callee.value % 4 !== 0) throw new Error('Expected word-aligned ARM callee')
  declared(target, callee, Math.max(4, callee.size))
  const place = base + offset
  const displacement = decode(read(target, place, 4), 0)
  if (
    !Number.isInteger(displacement) ||
    displacement % 2 !== 0 ||
    displacement < -0x400000 ||
    displacement > 0x3ffffe
  )
    throw new Error('Original Thumb BL displacement outside ARMv5 range')
  const veneer = place + 4 + displacement
  end(veneer, 16)
  if (veneer % 4 !== 0) throw new Error('Veneer is not word aligned')
  const bytes = read(target, veneer, 16)
  if (
    bytes.readUInt16LE(0) !== 0x4778 ||
    bytes.readUInt16LE(2) !== 0x46c0 ||
    bytes.readUInt32LE(4) !== 0xe59fc000 ||
    bytes.readUInt32LE(8) !== 0xe08cf00f
  )
    throw new Error('Unsupported defined ARM veneer pattern')
  const destination = veneer + 16 + bytes.readInt32LE(12)
  end(destination, 4)
  if (destination !== callee.value) throw new Error('Veneer destination disagrees with ARM callee')
  for (const symbol of symbols) {
    if (symbol.type !== 2 || symbol.sectionIndex === 0 || symbol.size === 0) continue
    const start = symbol.value - (symbol.value % 2)
    if (start < veneer + 16 && end(start, symbol.size) > veneer)
      throw new Error('Sized function overlaps defined ARM veneer')
  }
  const rewritten = veneer - 4 - place
  if (rewritten % 2 !== 0 || rewritten < -0x400000 || rewritten > 0x3ffffe)
    throw new Error('Proven veneer outside candidate Thumb BL range')
  return veneer + 1
}
