/*
 * No package.json script targets this module. It is the shared ARM ELF reader:
 * ArmElf validates the header and class, exposes section, symbol and relocation
 * tables, maps virtual addresses through file-backed sections and resolves
 * named functions and relocations for the comparison runners.
 * Bad magic, wrong endianness, truncation and out-of-range addresses throw.
 */
export interface ElfSection {
  index: number
  name: string
  type: number
  flags: number
  address: number
  offset: number
  size: number
  link: number
  info: number
  entrySize: number
}

/**
 * One ELF symbol-table entry. `binding` is `st_info >> 4` and `visibility` is
 * `st_other & 3`. Callers must not infer either field from the section index:
 * a nonzero `st_shndx` only means the symbol is defined in this object.
 */
export interface ElfSymbol {
  name: string
  value: number
  size: number
  type: number
  binding: number
  visibility: number
  sectionIndex: number
}

/** One REL-style relocation: the offset to patch, its type, and the referenced symbol. */
export interface ElfRelocation {
  offset: number
  type: number
  symbol: ElfSymbol
}

/** Strict ELF32 reader: virtual addresses must never be treated as file offsets. */
export class ArmElf {
  readonly sections: ElfSection[]
  readonly type: number

  constructor(readonly bytes: Buffer) {
    this.checkRange(0, 52)
    if (bytes.subarray(0, 4).toString('hex') !== '7f454c46' || bytes[4] !== 1 || bytes[5] !== 1) {
      throw new Error('Expected little-endian ELF32')
    }
    if (bytes.readUInt16LE(18) !== 40 || bytes.readUInt32LE(20) !== 1) {
      throw new Error('Expected ARM ELF version 1')
    }
    this.type = bytes.readUInt16LE(16)
    const table = bytes.readUInt32LE(32)
    const stride = bytes.readUInt16LE(46)
    const count = bytes.readUInt16LE(48)
    const namesIndex = bytes.readUInt16LE(50)
    if (stride !== 40 || count === 0 || namesIndex >= count) {
      throw new Error('Unsupported ELF section table')
    }
    this.checkRange(table, stride * count)
    const namesOffset = bytes.readUInt32LE(table + namesIndex * stride + 16)
    const namesSize = bytes.readUInt32LE(table + namesIndex * stride + 20)
    this.checkRange(namesOffset, namesSize)
    this.sections = Array.from({ length: count }, (_, index) => {
      const off = table + index * stride
      const section: ElfSection = {
        index,
        name: this.string(namesOffset, namesSize, bytes.readUInt32LE(off)),
        type: bytes.readUInt32LE(off + 4),
        flags: bytes.readUInt32LE(off + 8),
        address: bytes.readUInt32LE(off + 12),
        offset: bytes.readUInt32LE(off + 16),
        size: bytes.readUInt32LE(off + 20),
        link: bytes.readUInt32LE(off + 24),
        info: bytes.readUInt32LE(off + 28),
        entrySize: bytes.readUInt32LE(off + 36)
      }
      if (section.type !== 8) this.checkRange(section.offset, section.size)
      return section
    })
  }

  private checkRange(offset: number, length: number): void {
    if (
      !Number.isSafeInteger(offset) ||
      !Number.isSafeInteger(length) ||
      offset < 0 ||
      length < 0 ||
      offset + length > this.bytes.length
    ) {
      throw new Error(`ELF range outside file: ${offset}+${length}`)
    }
  }

  private string(base: number, size: number, offset: number): string {
    if (offset >= size) throw new Error('ELF string offset outside table')
    const end = this.bytes.indexOf(0, base + offset)
    if (end < 0 || end >= base + size) throw new Error('Unterminated ELF string')
    return this.bytes.toString('utf8', base + offset, end)
  }

  section(name: string): ElfSection {
    const section = this.sections.find((entry) => entry.name === name)
    if (!section) throw new Error(`Missing ELF section ${name}`)
    return section
  }

  atAddress(address: number, size: number): Buffer {
    if (!Number.isSafeInteger(address) || address < 0 || !Number.isSafeInteger(size) || size < 0) {
      throw new Error('Invalid virtual-address range')
    }
    const section = this.sections.find(
      (entry) =>
        entry.type !== 8 &&
        (entry.flags & 2) !== 0 &&
        address >= entry.address &&
        address + size <= entry.address + entry.size
    )
    if (!section) throw new Error(`Address 0x${address.toString(16)} is not file-backed`)
    return this.bytes.subarray(
      section.offset + address - section.address,
      section.offset + address - section.address + size
    )
  }

  symbols(table: ElfSection): ElfSymbol[] {
    if (
      (table.type !== 2 && table.type !== 11) ||
      table.entrySize !== 16 ||
      table.size % 16 !== 0
    ) {
      throw new Error('Unsupported ELF symbol table')
    }
    const strings = this.sections[table.link]
    if (!strings || strings.type !== 3) throw new Error('Missing symbol string table')
    return Array.from({ length: table.size / 16 }, (_, index) => {
      const off = table.offset + index * 16
      return {
        name: this.string(strings.offset, strings.size, this.bytes.readUInt32LE(off)),
        value: this.bytes.readUInt32LE(off + 4),
        size: this.bytes.readUInt32LE(off + 8),
        type: this.bytes[off + 12] & 15,
        binding: this.bytes[off + 12] >> 4,
        visibility: this.bytes[off + 13] & 3,
        sectionIndex: this.bytes.readUInt16LE(off + 14)
      }
    })
  }

  relocations(section: ElfSection): ElfRelocation[] {
    if (section.type !== 9 || section.entrySize !== 8 || section.size % 8 !== 0) {
      throw new Error('Unsupported ELF relocation table (REL required)')
    }
    const table = this.sections[section.link]
    if (!table) throw new Error('Missing relocation symbol table')
    const symbols = this.symbols(table)
    return Array.from({ length: section.size / 8 }, (_, index) => {
      const off = section.offset + index * 8
      const info = this.bytes.readUInt32LE(off + 4)
      const symbol = symbols[info >>> 8]
      if (!symbol) throw new Error('Relocation symbol outside table')
      return { offset: this.bytes.readUInt32LE(off), type: info & 255, symbol }
    })
  }

  /**
   * The named STT_FUNC's bytes and relocations. A zero-size symbol is rejected unless
   * `zeroSizeExtent` is set: an assembly entry
   * point without `.size` (libgcc's ARM_FUNC_START with no FUNC_END) then extends to the next
   * later function symbol of its section, or to the section end. `symbol` stays the symtab
   * entry; the extent is `bytes.length`.
   */
  function(
    name: string,
    options: { zeroSizeExtent?: boolean } = {}
  ): {
    symbol: ElfSymbol
    section: ElfSection
    bytes: Buffer
    offset: number
    relocations: ElfRelocation[]
  } {
    const symbols = this.symbols(this.section('.symtab'))
    const symbol = symbols.find((entry) => entry.name === name && entry.type === 2)
    if (!symbol || (symbol.size === 0 && !options.zeroSizeExtent))
      throw new Error(`Missing sized function ${name}`)
    const section = this.sections[symbol.sectionIndex]
    if (!section || section.type !== 1 || (section.flags & 4) === 0)
      throw new Error('Function outside executable PROGBITS')
    const offset = (symbol.value & ~1) - section.address
    let size = symbol.size
    if (size === 0) {
      const later = symbols
        .filter(
          (entry) =>
            entry.type === 2 &&
            entry.sectionIndex === symbol.sectionIndex &&
            (entry.value & ~1) > (symbol.value & ~1)
        )
        .map((entry) => (entry.value & ~1) - section.address)
      size = Math.min(section.size, ...later) - offset
      if (size <= 0) throw new Error(`Missing sized function ${name}`)
    }
    if (offset < 0 || offset + size > section.size) throw new Error('Function exceeds section')
    const relocationSections = this.sections.filter(
      (entry) => entry.info === section.index && (entry.type === 9 || entry.type === 4)
    )
    const relocations = relocationSections
      .flatMap((entry) => this.relocations(entry))
      .filter((entry) => entry.offset >= offset && entry.offset < offset + size)
    return {
      symbol,
      section,
      offset,
      relocations,
      bytes: Buffer.from(
        this.bytes.subarray(section.offset + offset, section.offset + offset + size)
      )
    }
  }
}
