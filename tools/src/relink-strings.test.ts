import assert from 'node:assert/strict'
import { test } from 'node:test'
import { ArmElf } from './elf.js'
import { partitionStrings } from './relink-strings.js'

function fixture(): Buffer {
  const names = [
    '',
    '.text.a',
    '.text.b',
    '.rodata.str1.1',
    '.symtab',
    '.strtab',
    '.rel.text.a',
    '.rel.text.b',
    '.shstrtab'
  ]
  const strings = Buffer.from('\0.LC0\0.LC1\0.LC2\0')
  const symbols = Buffer.alloc(16 * 5)
  for (let i = 1; i <= 3; i++) {
    symbols.writeUInt32LE(1 + (i - 1) * 5, i * 16)
    symbols.writeUInt32LE((i - 1) * 6, i * 16 + 4)
    symbols.writeUInt16LE(3, i * 16 + 14)
  }
  symbols[4 * 16 + 12] = 3
  symbols.writeUInt16LE(3, 4 * 16 + 14)
  const relA = Buffer.alloc(8),
    relB = Buffer.alloc(8)
  relA.writeUInt32LE((2 << 8) | 3, 4)
  relB.writeUInt32LE((1 << 8) | 3, 4)
  const parts = [
    Buffer.alloc(0),
    Buffer.from('11223344', 'hex'),
    Buffer.from('55667788', 'hex'),
    Buffer.from('later\0early\0unused\0'),
    symbols,
    strings,
    relA,
    relB,
    Buffer.from(names.join('\0') + '\0')
  ]
  const offsets: number[] = [],
    chunks = [Buffer.alloc(52)]
  let size = 52
  for (const part of parts) {
    const padding = (4 - (size % 4)) % 4
    chunks.push(Buffer.alloc(padding))
    size += padding
    offsets.push(size)
    chunks.push(part)
    size += part.length
  }
  const padding = (4 - (size % 4)) % 4
  chunks.push(Buffer.alloc(padding))
  size += padding
  const tableAt = size,
    table = Buffer.alloc(names.length * 40)
  let nameAt = 0
  for (let i = 0; i < names.length; i++) {
    const fields = [
      nameAt,
      i === 0 ? 0 : i === 4 ? 2 : i === 5 || i === 8 ? 3 : i === 6 || i === 7 ? 9 : 1,
      i === 1 || i === 2 ? 6 : i === 3 ? 0x32 : 0,
      0,
      offsets[i],
      parts[i].length,
      i === 4 ? 5 : i === 6 || i === 7 ? 4 : 0,
      i === 4 ? 5 : i === 6 ? 1 : i === 7 ? 2 : 0,
      i === 3 ? 1 : 4,
      i === 3 ? 1 : i === 4 ? 16 : i === 6 || i === 7 ? 8 : 0
    ]
    fields.forEach((v, j) => table.writeUInt32LE(v, i * 40 + j * 4))
    nameAt += names[i].length + 1
  }
  chunks.push(table)
  const bytes = Buffer.concat(chunks)
  bytes.write('7f454c46010101', 0, 'hex')
  bytes.writeUInt16LE(1, 16)
  bytes.writeUInt16LE(40, 18)
  bytes.writeUInt32LE(1, 20)
  bytes.writeUInt32LE(tableAt, 32)
  bytes.writeUInt16LE(52, 40)
  bytes.writeUInt16LE(40, 46)
  bytes.writeUInt16LE(names.length, 48)
  bytes.writeUInt16LE(8, 50)
  return bytes
}
function sectionBytes(elf: ArmElf, name: string): Buffer {
  const s = elf.section(name)
  return elf.bytes.subarray(s.offset, s.offset + s.size)
}
void test('partition moves compiler strings into function address order without changing code or REL addends', () => {
  const input = fixture(),
    before = new ArmElf(input),
    out = new ArmElf(partitionStrings(input, new Set(), [1, 2]))
  assert.equal(sectionBytes(out, '.rodata.str1.1').toString(), 'early\0later\0')
  for (const name of ['.text.a', '.text.b', '.rel.text.a', '.rel.text.b'])
    assert.deepEqual(sectionBytes(out, name), sectionBytes(before, name))
  const symbols = out.symbols(out.section('.symtab'))
  assert.deepEqual(
    symbols.slice(1, 3).map((s) => s.value),
    [6, 0]
  )
  assert.equal(symbols[3].sectionIndex, 0xfff1)
  assert.deepEqual(input, fixture(), 'input stays unchanged')
})
void test('a split run retains only its used strings and preserves shared literal ownership', () => {
  const input = fixture(),
    out = new ArmElf(partitionStrings(input, new Set([2, 7]), [1]))
  assert.equal(sectionBytes(out, '.rodata.str1.1').toString(), 'early\0')
  const elf = new ArmElf(input)
  input.writeUInt32LE((2 << 8) | 3, elf.section('.rel.text.b').offset + 4)
  assert.equal(
    sectionBytes(
      new ArmElf(partitionStrings(input, new Set(), [1, 2])),
      '.rodata.str1.1'
    ).toString(),
    'early\0'
  )
})
void test('unsupported string references and malformed literals fail closed', () => {
  for (const variant of [
    'relocation',
    'section-symbol',
    'interior',
    'global',
    'unterminated',
    'wide',
    'not-relocatable',
    'writable',
    'aligned',
    'rela',
    'multiple',
    'unknown-name'
  ]) {
    const input = fixture(),
      elf = new ArmElf(input),
      sym = elf.section('.symtab'),
      rel = elf.section('.rel.text.a'),
      str = elf.section('.rodata.str1.1'),
      header = input.readUInt32LE(32) + str.index * 40
    if (variant === 'relocation') input.writeUInt32LE((2 << 8) | 26, rel.offset + 4)
    if (variant === 'section-symbol') input.writeUInt32LE((4 << 8) | 3, rel.offset + 4)
    if (variant === 'interior') input.writeUInt32LE(7, sym.offset + 2 * 16 + 4)
    if (variant === 'global') input[sym.offset + 2 * 16 + 12] = 0x10
    if (variant === 'unterminated') input[str.offset + str.size - 1] = 1
    if (variant === 'wide') input.writeUInt32LE(2, header + 36)
    if (variant === 'writable') input.writeUInt32LE(0x33, header + 8)
    if (variant === 'aligned') input.writeUInt32LE(4, header + 32)
    if (variant === 'rela') input.writeUInt32LE(4, input.readUInt32LE(32) + rel.index * 40 + 4)
    if (variant === 'multiple') input.writeUInt32LE(0x32, input.readUInt32LE(32) + 2 * 40 + 8)
    if (variant === 'unknown-name') input.write('.XX1', elf.section('.strtab').offset + 6)
    if (variant === 'not-relocatable') input.writeUInt16LE(3, 16)
    assert.throws(() => partitionStrings(input, new Set(), [1, 2]), /.+/, variant)
  }
})

void test('non-allocated merge strings such as compiler comments are preserved', () => {
  const input = fixture(),
    elf = new ArmElf(input)
  input.writeUInt32LE(0x30, input.readUInt32LE(32) + elf.section('.rodata.str1.1').index * 40 + 8)
  assert.deepEqual(partitionStrings(input, new Set(), [1, 2]), input)
})
