import { ArmElf } from './elf.js'

/** Split a unit's compiler-generated string section along its retained function run.
 * All literal bytes come from that unit. Instructions and REL addends are untouched.
 * Functions are supplied in address order; strings within one function keep emission order.
 */
export function partitionStrings(input: Buffer, removed: Set<number>, textOrder: number[]): Buffer {
  const elf = new ArmElf(input)
  if (elf.type !== 1) throw new Error('String partition requires relocatable ELF')
  const symtab = elf.section('.symtab')
  const symbols = elf.symbols(symtab)
  const output = Buffer.from(input)
  const table = input.readUInt32LE(32)
  const payloads: Buffer[] = [output]
  let length = output.length
  const rank = new Map(textOrder.map((section, index) => [section, index]))
  const strings = elf.sections.filter((s) => (s.flags & 0x32) === 0x32 && !removed.has(s.index))
  if (strings.length > 1) throw new Error('Cross-section string ordering is unproved')
  for (const section of strings) {
    if (
      section.type !== 1 ||
      section.entrySize !== 1 ||
      section.flags !== 0x32 ||
      input.readUInt32LE(table + section.index * 40 + 32) !== 1
    )
      throw new Error('Only byte string sections are supported')
    if (elf.sections.some((s) => s.type === 4 && !removed.has(s.info)))
      throw new Error('RELA string partition unsupported')
    const bytes = input.subarray(section.offset, section.offset + section.size)
    const starts = new Map<number, number>()
    let offset = 0
    while (offset < bytes.length) {
      const end = bytes.indexOf(0, offset)
      if (end < 0) throw new Error('Unterminated compiler string')
      starts.set(offset, end + 1)
      offset = end + 1
    }
    const needed = new Map<number, number>()
    for (const rel of elf.sections.filter(
      (s) => s.type === 9 && !removed.has(s.index) && !removed.has(s.info)
    )) {
      if (rel.link !== symtab.index) throw new Error('Unexpected relocation symbol table')
      for (const r of elf.relocations(rel)) {
        const symbol = r.symbol
        if (symbol.sectionIndex !== section.index) continue
        if (
          r.type !== 3 ||
          symbol.binding !== 0 ||
          symbol.type !== 0 ||
          !/^\.LC\d+$/.test(symbol.name)
        )
          throw new Error(`Unsupported string reference: ${r.type} ${symbol.name}`)
        if (!starts.has(symbol.value))
          throw new Error('String symbol does not point to a literal boundary')
        needed.set(
          symbol.value,
          Math.min(needed.get(symbol.value) ?? Infinity, rank.get(rel.info) ?? textOrder.length)
        )
      }
    }
    const slices: Buffer[] = [],
      offsets = new Map<number, number>()
    let size = 0
    for (const [start] of [...needed].sort((a, b) => a[1] - b[1] || a[0] - b[0])) {
      const slice = bytes.subarray(start, starts.get(start))
      offsets.set(start, size)
      slices.push(slice)
      size += slice.length
    }
    for (let index = 0; index < symbols.length; index++) {
      const symbol = symbols[index]
      if (symbol.sectionIndex !== section.index) continue
      if (symbol.binding !== 0) throw new Error('Exported merge string cannot be partitioned')
      const at = symtab.offset + index * 16
      if (symbol.type === 3) {
        output.writeUInt32LE(0, at + 4)
        continue
      }
      if (!/^\.LC\d+$/.test(symbol.name) || symbol.type !== 0 || symbol.size !== 0)
        throw new Error('Unsupported symbol in compiler string section')
      const value = offsets.get(symbol.value)
      if (value === undefined) {
        // Unreferenced literal symbol: preserve its local name without claiming storage.
        output.writeUInt32LE(0, at + 4)
        output.writeUInt16LE(0xfff1, at + 14)
      } else output.writeUInt32LE(value, at + 4)
    }
    const header = table + section.index * 40
    output.writeUInt32LE(length, header + 16)
    output.writeUInt32LE(size, header + 20)
    const data = Buffer.concat(slices)
    payloads.push(data)
    length += data.length
  }
  return Buffer.concat(payloads)
}
