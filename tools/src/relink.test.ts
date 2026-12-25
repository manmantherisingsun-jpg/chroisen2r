/*
 * `pnpm test` runs this node:test file for tools/src/relink.ts. It covers the pure parts of the
 * relink recipe on synthetic inputs: pinned-input verification (accepted, missing and
 * changed files), original-object starts from EXIDX_CANTUNWIND markers (and the marker
 * inside a function that must fail), run cutting, branch and veneer decoding, byte
 * differences split by relocation words, and the two object edits (undefining a symbol,
 * bridging a local reference through a hidden global).
 *
 * A pass proves those cases on the fixtures. It does not link the library: `pnpm decomp:relink`
 * measures that, and per-function exactness stays with `pnpm decomp:score`.
 */
import assert from 'node:assert/strict'
import { mkdtempSync, writeFileSync } from 'node:fs'
import { tmpdir } from 'node:os'
import { join } from 'node:path'
import { test } from 'node:test'
import { ArmElf } from './elf.js'
import {
  abiOrderSource,
  addBridgeSymbols,
  armBranchTarget,
  cutRuns,
  diffBytes,
  exidxEntries,
  fileDifferences,
  functionAddresses,
  isVeneer,
  linkGroups,
  makeUndefined,
  objectOf,
  objectStarts,
  orderedSubsequence,
  outOfOrder,
  rawRelocations,
  thumbBranchTarget,
  verifyPinned
} from './relink.js'

void test('verifyPinned accepts pinned files and fails closed on missing or changed ones', () => {
  const directory = mkdtempSync(join(tmpdir(), 'relink-pins-'))
  writeFileSync(join(directory, 'crtbegin_so.o'), 'abc')
  const pin = 'ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad'
  assert.equal(verifyPinned(directory, { 'crtbegin_so.o': pin })[0].sha256, pin)
  assert.throws(() => verifyPinned(directory, { 'crtend_so.o': pin }), /Missing pinned/)
  writeFileSync(join(directory, 'crtbegin_so.o'), 'abd')
  assert.throws(() => verifyPinned(directory, { 'crtbegin_so.o': pin }), /changed/)
})

function exidx(base: number, entries: [number, number][]): Buffer {
  const bytes = Buffer.alloc(entries.length * 8)
  entries.forEach(([target, value], i) => {
    bytes.writeUInt32LE((target - (base + i * 8)) & 0x7fffffff, i * 8)
    bytes.writeUInt32LE(value, i * 8 + 4)
  })
  return bytes
}

void test('object starts come from CANTUNWIND markers after the first function', () => {
  const base = 0x9000
  const entries = exidxEntries(
    exidx(base, [
      [0x1000, 0x80b0b0b0],
      [0x1100, 1],
      [0x1100, 0x80b0b0b0],
      [0x1202, 1],
      [0x1204, 0x80b0b0b0]
    ]),
    base
  )
  assert.deepEqual(
    entries.map((e) => [e.address, e.cantUnwind]),
    [
      [0x1000, false],
      [0x1100, true],
      [0x1100, false],
      [0x1202, true],
      [0x1204, false]
    ]
  )
  const functions = [
    { address: 0x1000, size: 0x100 },
    { address: 0x1100, size: 0x102 },
    { address: 0x1204, size: 0x10 }
  ]
  const starts = objectStarts(entries, functions)
  assert.deepEqual(starts, [0x1000, 0x1100, 0x1202])
  assert.equal(objectOf(starts, 0x1204), 2)
  assert.equal(objectOf(starts, 0x1100), 1)
  assert.throws(() => objectOf(starts, 0xfff), /before the first object/)
  // A marker inside a function body contradicts the object model.
  const inside = exidxEntries(exidx(base, [[0x1080, 1]]), base)
  assert.throws(() => objectStarts(inside, functions), /inside a function/)
  assert.throws(() => exidxEntries(Buffer.alloc(12), base), /Malformed/)
})

void test('runs break on unit, object and section-order changes', () => {
  const runs = cutRuns([
    { unit: 1, section: 4, address: 0x10, object: 0 },
    { unit: 1, section: 2, address: 0x40, object: 0 }, // section order goes backwards
    { unit: 1, section: 7, address: 0x50, object: 0 },
    { unit: 2, section: 3, address: 0x60, object: 0 }, // another unit
    { unit: 1, section: 9, address: 0x70, object: 0 },
    { unit: 1, section: 10, address: 0x80, object: 1 }, // another object
    { unit: 1, section: 5, address: 0x20, object: 0 }
  ])
  assert.deepEqual(
    runs.map((run) => run.map((entry) => entry.address)),
    [[0x10, 0x20], [0x40, 0x50], [0x60], [0x70], [0x80]]
  )
})

void test('branch and veneer decoding', () => {
  const bl = Buffer.alloc(4)
  // BL +0x100 from 0x2000: offset field 0x80 halfwords.
  bl.writeUInt16LE(0xf000, 0)
  bl.writeUInt16LE(0xf880, 2)
  assert.equal(thumbBranchTarget(bl, 0, 0x2000), 0x2104)
  // BLX lands word-aligned.
  bl.writeUInt16LE(0xe880, 2)
  assert.equal(thumbBranchTarget(bl, 0, 0x2002), 0x2104)
  assert.throws(() => thumbBranchTarget(Buffer.from([0, 0, 0, 0]), 0, 0), /Not a Thumb/)
  assert.equal(armBranchTarget(0xeb000010, 0x1000), 0x1048)
  assert.equal(armBranchTarget(0xeafffffe, 0x1000), 0x1000)
  assert.throws(() => armBranchTarget(0xe1a00000, 0), /Not an ARM branch/)
  const veneer = Buffer.alloc(16)
  veneer.writeUInt32LE(0x46c04778, 0)
  veneer.writeUInt32LE(0xe59fc000, 4)
  veneer.writeUInt32LE(0xe08cf00f, 8)
  veneer.writeInt32LE(-0x100, 12)
  assert.equal(isVeneer(veneer, 0), 16 - 0x100)
  veneer.writeUInt32LE(0xe59fc004, 4)
  assert.equal(isVeneer(veneer, 0), undefined)
  assert.equal(isVeneer(veneer, 4), undefined)
})

void test('byte differences are split into relocation words and code', () => {
  const a = Buffer.from('0011223344556677', 'hex')
  const b = Buffer.from('0011ff3344556600', 'hex')
  assert.deepEqual(diffBytes(a, b, [4]), {
    differing: 2,
    inRelocations: 1,
    firstMismatch: 2,
    lastMismatch: 7
  })
  assert.deepEqual(diffBytes(a, a), {
    differing: 0,
    inRelocations: 0,
    firstMismatch: null,
    lastMismatch: null
  })
  assert.equal(diffBytes(a, a.subarray(0, 6)).differing, 2)
})

/** Minimal ARM relocatable: .text (8 B), .rodata (4 B), .symtab, .strtab, .rel.text, .shstrtab. */
function object(): Buffer {
  const shstr = Buffer.from('\0.text\0.rodata\0.symtab\0.strtab\0.rel.text\0.shstrtab\0')
  const names = { text: 1, rodata: 7, symtab: 15, strtab: 23, rel: 31, shstrtab: 41 }
  const str = Buffer.from('\0.LC0\0fn\0')
  const symbols = Buffer.alloc(16 * 4)
  // 1: section symbol .rodata, 2: local .LC0 in .rodata at 0, 3: global fn in .text.
  symbols[16 + 12] = 3
  symbols.writeUInt16LE(2, 16 + 14)
  symbols.writeUInt32LE(1, 32)
  symbols.writeUInt16LE(2, 32 + 14)
  symbols.writeUInt32LE(6, 48)
  symbols.writeUInt32LE(1, 48 + 4)
  symbols.writeUInt32LE(8, 48 + 8)
  symbols[48 + 12] = (1 << 4) | 2
  symbols.writeUInt16LE(1, 48 + 14)
  const rel = Buffer.alloc(16)
  rel.writeUInt32LE(4, 0)
  rel.writeUInt32LE((2 << 8) | 3, 4)
  rel.writeUInt32LE(0, 8)
  rel.writeUInt32LE((1 << 8) | 3, 12)
  const text = Buffer.alloc(8)
  const rodata = Buffer.from('abc\0')
  const parts = [text, rodata, symbols, str, rel, shstr]
  let offset = 52
  const offsets = parts.map((part) => {
    const at = offset
    offset += (part.length + 3) & ~3
    return at
  })
  const headerAt = offset
  const bytes = Buffer.alloc(headerAt + 40 * 7)
  bytes.write('7f454c46010101', 0, 'hex')
  bytes.writeUInt16LE(1, 16)
  bytes.writeUInt16LE(40, 18)
  bytes.writeUInt32LE(1, 20)
  bytes.writeUInt32LE(headerAt, 32)
  bytes.writeUInt16LE(52, 40)
  bytes.writeUInt16LE(40, 46)
  bytes.writeUInt16LE(7, 48)
  bytes.writeUInt16LE(6, 50)
  parts.forEach((part, i) => part.copy(bytes, offsets[i]))
  const header = (index: number, fields: number[]) =>
    fields.forEach((value, i) => bytes.writeUInt32LE(value, headerAt + index * 40 + i * 4))
  header(1, [names.text, 1, 6, 0, offsets[0], 8, 0, 0, 4, 0])
  header(2, [names.rodata, 1, 2, 0, offsets[1], 4, 0, 0, 4, 0])
  header(3, [names.symtab, 2, 0, 0, offsets[2], 64, 4, 3, 4, 16])
  header(4, [names.strtab, 3, 0, 0, offsets[3], str.length, 0, 0, 1, 0])
  header(5, [names.rel, 9, 0x40, 0, offsets[4], 16, 3, 1, 4, 8])
  header(6, [names.shstrtab, 3, 0, 0, offsets[5], shstr.length, 0, 0, 1, 0])
  return bytes
}

void test('makeUndefined turns a global definition into an undefined reference', () => {
  const bytes = object()
  assert.equal(makeUndefined(bytes, new Set(['fn', '.LC0'])), 1) // locals are never touched
  const fn = new ArmElf(bytes).symbols(new ArmElf(bytes).section('.symtab'))[3]
  assert.deepEqual([fn.name, fn.sectionIndex, fn.value, fn.binding], ['fn', 0, 0, 1])
})

void test('addBridgeSymbols exports and imports through hidden globals', () => {
  const exported = new ArmElf(
    addBridgeSymbols(
      object(),
      [{ name: '__relink_u0_2_0', section: 2, value: 0, type: 0 }],
      new Map()
    )
  )
  const added = exported.symbols(exported.section('.symtab'))[4]
  assert.deepEqual(
    [added.name, added.sectionIndex, added.binding, added.visibility],
    ['__relink_u0_2_0', 2, 1, 2]
  )
  const imported = new ArmElf(
    addBridgeSymbols(
      object(),
      [],
      new Map([
        [2, '__relink_u0_2_0'],
        [1, '__relink_u0_2_x']
      ])
    )
  )
  const symbols = imported.symbols(imported.section('.symtab'))
  const relocations = rawRelocations(imported, imported.section('.rel.text'))
  assert.deepEqual(
    relocations.map((r) => [
      symbols[r.symbolIndex].name,
      symbols[r.symbolIndex].sectionIndex,
      r.type
    ]),
    [
      ['__relink_u0_2_0', 0, 3],
      ['__relink_u0_2_x', 0, 3]
    ]
  )
  // The original sections are untouched and the object still parses.
  assert.equal(imported.section('.rodata').size, 4)
  assert.equal(addBridgeSymbols(object(), [], new Map()).length, object().length)
})

void test('orderedSubsequence counts names kept in reference order', () => {
  assert.equal(orderedSubsequence(['a', 'b', 'c', 'd'], ['a', 'b', 'c', 'd']), 4)
  assert.equal(orderedSubsequence(['a', 'b', 'c', 'd'], ['d', 'a', 'b', 'c']), 3)
  assert.equal(orderedSubsequence(['a', 'b', 'c', 'd'], ['d', 'c', 'b', 'a']), 1)
  // Names missing from the reference are ignored.
  assert.equal(orderedSubsequence(['a', 'b'], ['x', 'b', 'a', 'y']), 1)
  assert.equal(orderedSubsequence([], ['a']), 0)
})

void test('abiOrderSource emits declarations only and rejects anything else', () => {
  assert.equal(
    abiOrderSource(['__cxa_finalize', 'startClet']),
    '\t.syntax unified\n\t.global __cxa_finalize\n\t.global startClet\n'
  )
  assert.throws(() => abiOrderSource({ names: ['a'] }), /JSON array/)
  assert.throws(() => abiOrderSource([]), /JSON array/)
  assert.throws(() => abiOrderSource(['a', 'a']), /unique/)
  assert.throws(() => abiOrderSource(['a\n\t.word 0']), /JSON array/)
  assert.throws(() => abiOrderSource([7]), /JSON array/)
})

void test('linkGroups links original objects whole and archive members one unit each', () => {
  const piece = (index: number, unit: number, object: number, address: number) => ({
    index,
    unit,
    object,
    address
  })
  // Objects 0-1 are -ffunction-sections objects; 2-3 are the libgcc archive region.
  const pieces = [
    piece(0, 5, 0, 0x110),
    piece(1, 4, 0, 0x100),
    piece(2, 4, 1, 0x200),
    piece(3, 7, 2, 0x300),
    piece(4, 8, 2, 0x340),
    piece(5, 9, 2, 0x380),
    piece(6, 9, 2, 0x390),
    piece(7, 6, 3, 0x400)
  ]
  const groups = linkGroups(pieces, 4, 2)
  assert.deepEqual(
    groups.map((g) => [g.object, g.unit, g.pieces.map((p) => p.index)]),
    [
      [0, undefined, [1, 0]],
      [1, undefined, [2]],
      [2, 7, [3]],
      [2, 8, [4]],
      [2, 9, [5, 6]],
      [3, 6, [7]]
    ]
  )
  // Without an archive region (or with the genuine members linked instead) every
  // object stays whole, and the archive objects are left out when objectCount stops there.
  assert.equal(linkGroups(pieces, 4, 4).length, 4)
  assert.deepEqual(
    linkGroups(pieces, 2, 2).map((g) => g.object),
    [0, 1]
  )
  assert.throws(() => linkGroups([piece(0, 1, 1, 0x10)], 2, 2), /object 0 has no pieces/)
  // An archive-region object without pieces fails too.
  assert.throws(
    () => linkGroups([piece(0, 1, 0, 0), piece(1, 2, 2, 8)], 3, 1),
    /object 1 has no pieces/
  )
  assert.throws(
    () => linkGroups([piece(0, 1, 0, 0), piece(1, 2, 0, 4), piece(2, 1, 0, 8)], 1, 0),
    /not address-contiguous: 1/
  )
  assert.throws(
    () => linkGroups([piece(0, 1, 0, 0), piece(1, 1, 1, 4)], 2, 0, (u) => `unit${u}`),
    /spans original objects: unit1/
  )
})

void test('functionAddresses resolves globals and unique statics only', () => {
  const symbol = (name: string, value: number, binding: number, type = 2, sectionIndex = 9) => ({
    name,
    value,
    size: 4,
    type,
    binding,
    visibility: 0,
    sectionIndex
  })
  const where = functionAddresses([
    symbol('global', 0x101, 1),
    symbol('weak', 0x201, 2),
    symbol('unique_static', 0x301, 0),
    symbol('twice', 0x401, 0),
    symbol('twice', 0x501, 0),
    symbol('shadowed', 0x601, 0),
    symbol('shadowed', 0x701, 1),
    symbol('object', 0x800, 1, 1),
    symbol('undefined', 0, 1, 2, 0),
    symbol('absolute', 0x901, 0, 2, 0xfff1)
  ])
  assert.deepEqual([...where].sort(), [
    ['global', 0x100],
    ['shadowed', 0x700],
    ['unique_static', 0x300],
    ['weak', 0x200]
  ])
})

void test('fileDifferences attributes file bytes to retail sections or headers', () => {
  const retail = new ArmElf(object())
  const text = retail.section('.text')
  const rodata = retail.section('.rodata')
  const same = fileDifferences(retail, object())
  assert.equal(same.identical, true)
  assert.equal(same.differingBytes, 0)
  assert.deepEqual(same.bySection, {})
  assert.equal(same.size, retail.bytes.length)
  const changed = object()
  changed[text.offset + 1] ^= 1
  changed[rodata.offset] ^= 1
  changed[rodata.offset + 2] ^= 1
  changed[3] ^= 1 // ELF identification: a header byte
  const result = fileDifferences(retail, changed)
  assert.equal(result.identical, false)
  assert.equal(result.differingBytes, 4)
  assert.deepEqual(result.bySection, { '.text': 1, '.rodata': 2, '(headers)': 1 })
  // A size difference counts in full and is reported apart.
  const shorter = fileDifferences(retail, object().subarray(0, retail.bytes.length - 3))
  assert.equal(shorter.differingBytes, 3)
  assert.deepEqual(shorter.bySection, { '(size)': 3 })
  assert.equal(shorter.identical, false)
})

void test('outOfOrder lists the names outside one longest retail-ordered subsequence', () => {
  assert.deepEqual(outOfOrder(['a', 'b', 'c', 'd'], ['a', 'b', 'c', 'd']), [])
  assert.deepEqual(outOfOrder(['a', 'b', 'c', 'd'], ['d', 'a', 'b', 'c']), ['d'])
  assert.deepEqual(outOfOrder(['a', 'b', 'c', 'd'], ['a', 'c', 'b', 'd']).length, 1)
  assert.deepEqual(outOfOrder(['a', 'b'], ['x', 'b', 'a', 'y']).length, 1)
  assert.deepEqual(outOfOrder([], ['a']), [])
  const reference = ['a', 'b', 'c', 'd', 'e', 'f']
  const order = ['a', 'e', 'b', 'c', 'f', 'd']
  assert.equal(
    order.length - outOfOrder(reference, order).length,
    orderedSubsequence(reference, order)
  )
})
