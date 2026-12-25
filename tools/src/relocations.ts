/*
 * No package.json script runs this module directly. `pnpm test` and
 * tools/src/match-score.ts import it for Thumb BL addend/write helpers and
 * PLT/GOT relocation resolution.
 *
 * The helpers reject unaligned or out-of-range Thumb branches and unsupported
 * ELF dynamic tables. ARM B/BL/BLX sites (R_ARM_JUMP24, R_ARM_CALL, from
 * libgcc's assembly) resolve only to a same-mode target, or Thumb for BLX,
 * that armBranchTarget proves. Tests cover the supported ARMv5 cases; other
 * relocation types and a complete original library relink are not proved.
 */
import { ArmElf, type ElfRelocation, type ElfSymbol } from './elf.js'
import { resolveDefinedArmVeneer } from './defined-arm-veneer.js'
import { candidateDataKind, exportedDataObject, type DataLink } from './data-objects.js'

/** Decode the signed branch displacement of an ARMv5 Thumb BL/BLX pair at `offset`. */
export function thumbCallAddend(bytes: Buffer, offset: number): number {
  const upper = bytes.readUInt16LE(offset)
  const lower = bytes.readUInt16LE(offset + 2)
  if ((upper & 0xf800) !== 0xf000 || (lower & 0xf800) !== 0xf800) {
    throw new Error('Only ARMv5 Thumb BL relocations are supported')
  }
  const encoded = ((upper & 0x7ff) << 12) | ((lower & 0x7ff) << 1)
  return (encoded << 9) >> 9
}

/** Encode `displacement` into the ARMv5 Thumb BL/BLX pair at `offset`; throws if out of range. */
export function writeThumbCall(bytes: Buffer, offset: number, displacement: number): void {
  if (displacement % 2 !== 0 || displacement < -0x400000 || displacement > 0x3ffffe) {
    throw new Error('Thumb BL target is unaligned or outside ARMv5 range')
  }
  bytes.writeUInt16LE(0xf000 | ((displacement >> 12) & 0x7ff), offset)
  bytes.writeUInt16LE(0xf800 | ((displacement >> 1) & 0x7ff), offset + 2)
}

const pltCallTargets = new WeakMap<ArmElf, Map<string, number>>()
const pltStubTargets = new WeakMap<ArmElf, Map<string, number>>()

/** The ARM `.plt` stub named by one `.rel.plt` JUMP_SLOT; an ARM BL enters the stub directly. */
function externalPltStub(target: ArmElf, name: string): number {
  externalPltCalls(target)
  const stub = pltStubTargets.get(target)?.get(name)
  if (stub === undefined) throw new Error(`No original PLT stub: ${name}`)
  return stub
}

/** Find the one DT_PLTGOT base recorded in `.dynamic`, asserting it falls inside `.got`. */
export function originalGotBase(target: ArmElf): number {
  const dynamic = target.section('.dynamic')
  if (dynamic.type !== 6 || dynamic.entrySize !== 8 || dynamic.size % 8 !== 0)
    throw new Error('Unsupported ELF dynamic table')
  const bases: number[] = []
  for (let offset = dynamic.offset; offset < dynamic.offset + dynamic.size; offset += 8) {
    const tag = target.bytes.readUInt32LE(offset)
    if (tag === 0) break
    if (tag === 3) bases.push(target.bytes.readUInt32LE(offset + 4))
  }
  const got = target.section('.got')
  if (
    bases.length !== 1 ||
    bases[0] % 4 !== 0 ||
    bases[0] < got.address ||
    bases[0] + 4 > got.address + got.size
  )
    throw new Error('Expected one DT_PLTGOT base inside .got')
  return bases[0]
}

function armRotatedImmediate(word: number): number {
  const immediate = word & 0xff
  const rotation = ((word >>> 8) & 15) * 2
  return ((immediate >>> rotation) | (immediate << ((32 - rotation) & 31))) >>> 0
}

// `&` is a signed 32-bit op; the opcode check needs the unsigned word.
function armOpcode(word: number): number {
  return (word & 0xfffff000) >>> 0
}

/**
 * Thumb BL/BLX sites branch to a veneer (`bx pc`), not the ARM `.plt` stub.
 * The stub's GOT slot is one `.rel.plt` JUMP_SLOT, so the veneer names that symbol.
 * Callers still have to land on that veneer; a different symbol is a different branch.
 */
function externalPltCalls(target: ArmElf): Map<string, number> {
  const cached = pltCallTargets.get(target)
  if (cached) return cached
  const plt = target.section('.plt')
  const jumps = target.relocations(target.section('.rel.plt')).filter((entry) => entry.type === 22)
  if (plt.size < 20 || (plt.size - 20) % 12 !== 0) throw new Error('Unsupported ARM PLT layout')
  const stubSymbol = new Map<number, string>()
  const stubs = new Map<string, number>()
  const stubNames = new Set<string>()
  const used = new Set<number>()
  for (let address = plt.address + 20; address + 12 <= plt.address + plt.size; address += 12) {
    const stub = target.atAddress(address, 12)
    const first = stub.readUInt32LE(0)
    const second = stub.readUInt32LE(4)
    const third = stub.readUInt32LE(8)
    if (
      armOpcode(first) !== 0xe28fc000 ||
      armOpcode(second) !== 0xe28cc000 ||
      armOpcode(third) !== 0xe5bcf000
    ) {
      throw new Error('Unsupported ARM PLT stub')
    }
    const got =
      (address + 8 + armRotatedImmediate(first) + armRotatedImmediate(second) + (third & 0xfff)) >>>
      0
    const matches = jumps.filter((entry) => entry.offset === got)
    if (matches.length !== 1 || !matches[0].symbol.name || used.has(got)) {
      throw new Error(`Expected one PLT symbol at GOT 0x${got.toString(16)}`)
    }
    used.add(got)
    const name = matches[0].symbol.name
    if (stubNames.has(name)) throw new Error(`Duplicate PLT symbol ${name}`)
    stubNames.add(name)
    stubSymbol.set(address, name)
    stubs.set(name, address)
  }
  if (used.size !== jumps.length) throw new Error('Not every .rel.plt JUMP_SLOT is a PLT stub')
  const veneers = new Map<string, number>()
  for (const section of target.sections) {
    if (section.type !== 1 || (section.flags & 4) === 0) continue
    const bytes = target.bytes.subarray(section.offset, section.offset + section.size)
    for (let offset = 0; offset + 16 <= bytes.length; offset += 2) {
      if (
        bytes.readUInt16LE(offset) !== 0x4778 ||
        bytes.readUInt16LE(offset + 2) !== 0x46c0 ||
        bytes.readUInt32LE(offset + 4) !== 0xe59fc000 ||
        bytes.readUInt32LE(offset + 8) !== 0xe08cf00f
      ) {
        continue
      }
      const veneer = section.address + offset
      const name = stubSymbol.get(veneer + 16 + bytes.readInt32LE(offset + 12))
      if (!name) continue
      if (veneers.has(name)) throw new Error(`Expected one Thumb PLT veneer for ${name}`)
      veneers.set(name, veneer | 1)
    }
  }
  pltCallTargets.set(target, veneers)
  pltStubTargets.set(target, stubs)
  return veneers
}

function isCandidateReadOnly(section: { name: string } | undefined): boolean {
  return !!section && (section.name === '.rodata' || section.name.startsWith('.rodata.'))
}

function originalReadOnlyHolds(target: ArmElf, address: number, size: number): boolean {
  return target.sections.some(
    (section) =>
      (section.name === '.rodata' || section.name === '.data.rel.ro') &&
      address >= section.address &&
      address + size <= section.address + section.size
  )
}

/** Only straight-line Thumb instructions known to preserve the loaded register. */
function thumbPreservesRegister(op: number, register: number): boolean {
  if (op < 0x2000) return (op & 7) !== register
  if (op < 0x4000) return (op & 0xf800) === 0x2800 || ((op >> 8) & 7) !== register
  if ((op & 0xfc00) === 0x4000) {
    const operation = (op >> 6) & 15
    return [8, 10, 11].includes(operation) || (op & 7) !== register
  }
  if ((op & 0xfc00) === 0x4400) {
    const operation = (op >> 8) & 3
    const destination = (op & 7) | ((op >> 4) & 8)
    return operation !== 3 && destination !== 15 && (operation === 1 || destination !== register)
  }
  if ((op & 0xf800) === 0x4800) return ((op >> 8) & 7) !== register
  if ((op & 0xf000) === 0x5000) return (op & 0x0e00) < 0x0600 || (op & 7) !== register
  if ((op & 0xe000) === 0x6000 || (op & 0xf000) === 0x8000)
    return (op & 0x0800) === 0 || (op & 7) !== register
  if ((op & 0xf000) === 0x9000) return (op & 0x0800) === 0 || ((op >> 8) & 7) !== register
  if ((op & 0xf000) === 0xa000) return ((op >> 8) & 7) !== register
  if ((op & 0xf000) === 0xc000)
    return ((op >> 8) & 7) !== register && ((op & 0x0800) === 0 || (op & (1 << register)) === 0)
  if ((op & 0xff00) === 0xbc00) return (op & (1 << register)) === 0
  if ((op & 0xff00) === 0xb000 || (op & 0xfe00) === 0xb400) return true
  return false
}

/** Reachable instructions exclude pools after returns/branches and Thumb switch tables. */
function thumbCodeOffsets(bytes: Buffer, base: number, target?: ArmElf): Set<number> {
  const offsets = new Set<number>()
  const pending = [0]
  const switches = new Map(
    target
      ? target
          .symbols(target.section('.dynsym'))
          .filter((entry) => entry.name.startsWith('__gnu_thumb1_case_'))
          .map((entry) => [entry.value & ~1, entry.name] as const)
      : []
  )
  while (pending.length) {
    const offset = pending.pop()!
    if (offset < 0 || offset + 2 > bytes.length || offsets.has(offset)) continue
    offsets.add(offset)
    const op = bytes.readUInt16LE(offset)
    if ((op & 0xf800) === 0xf000) {
      if (offset + 4 > bytes.length || (bytes.readUInt16LE(offset + 2) & 0xf800) !== 0xf800)
        continue
      const destination = base + offset + 4 + thumbCallAddend(bytes, offset)
      const local = destination - base
      // Thumb-1 GCC emits `bl` as a far jump inside a large function (LR is
      // saved in the prologue): follow it as a branch with no fall-through.
      // Offset 0 stays a self-recursive call.
      if (local > 0 && local < bytes.length) pending.push(local)
      else if (!switches.has(destination)) pending.push(offset + 4)
      else {
        const name = switches.get(destination)!
        const signature =
          name === '__gnu_thumb1_case_uqi'
            ? '02b4714649084900095c49008e4402bc7047'
            : name === '__gnu_thumb1_case_uhi'
              ? '03b47146490840004900095a49008e4403bc7047'
              : name === '__gnu_thumb1_case_si'
                ? '03b47146023189088000890008584018864603bcf746'
                : ''
        if (
          !signature ||
          !target!
            .atAddress(destination, signature.length / 2)
            .equals(Buffer.from(signature, 'hex'))
        )
          continue
        let count: number | null = null
        for (let guard = Math.max(0, offset - 16); guard + 4 <= offset; guard += 2) {
          const cmp = bytes.readUInt16LE(guard)
          if ((cmp & 0xf800) !== 0x2800) continue
          const branch = bytes.readUInt16LE(guard + 2)
          const selector = (cmp >> 8) & 7
          let path: number
          if ((branch & 0xff00) === 0xd800) path = guard + 4
          else if ((branch & 0xff00) === 0xd900) path = guard + 6 + ((branch << 24) >> 23)
          else continue
          // Follow only the in-range edge; intervening straight-line
          // instructions must preserve the selector in r0.
          if (selector !== 0) {
            if (path + 2 > offset || bytes.readUInt16LE(path) !== (0x1c00 | (selector << 3)))
              continue
            path += 2
          }
          while (path < offset && thumbPreservesRegister(bytes.readUInt16LE(path), 0)) path += 2
          if (path === offset) count = (cmp & 255) + 1
        }
        const table =
          name === '__gnu_thumb1_case_si' ? ((base + offset + 6) & ~3) - base : offset + 4
        const width = name === '__gnu_thumb1_case_si' ? 4 : name === '__gnu_thumb1_case_uhi' ? 2 : 1
        if (count !== null && table + count * width <= bytes.length) {
          const arms: number[] = []
          for (let index = 0; index < count; index++) {
            const at = table + index * width
            const delta =
              width === 4
                ? bytes.readInt32LE(at)
                : width === 2
                  ? bytes.readUInt16LE(at) * 2
                  : bytes[at] * 2
            arms.push(table + delta)
          }
          if (
            arms.every(
              (arm) => arm >= table + count * width && arm % 2 === 0 && arm + 2 <= bytes.length
            )
          )
            pending.push(...arms)
        }
      }
      continue
    }
    if ((op & 0xf000) === 0xd000) {
      if ((op & 0x0f00) >= 0x0e00) continue
      pending.push(offset + 4 + ((op << 24) >> 23), offset + 2)
      continue
    }
    if ((op & 0xf800) === 0xe000) {
      pending.push(offset + 4 + ((op << 21) >> 20))
      continue
    }
    if ((op & 0xff87) === 0x4780) {
      pending.push(offset + 2)
      continue
    }
    if ((op & 0xff00) === 0xbd00 || (op & 0xff87) === 0x4700) continue
    if ((op & 0xfc00) === 0x4400 && ((op & 7) | ((op >> 4) & 8)) === 15) continue
    if (op >= 0xe800) continue
    pending.push(offset + 2)
  }
  return offsets
}

function thumbLiteralReferences(
  bytes: Buffer,
  base: number,
  target?: ArmElf
): { poolOffset: number; pc: number; adjustment: number }[] {
  const references: { poolOffset: number; pc: number; adjustment: number }[] = []
  const code = target
    ? thumbCodeOffsets(bytes, base, target)
    : new Set(Array.from({ length: Math.floor(bytes.length / 2) }, (_, index) => index * 2))
  for (const index of code) {
    const word = bytes.readUInt16LE(index)
    if ((word & 0xf800) !== 0x4800) continue
    const register = (word >> 8) & 7
    const poolOffset = ((base + index + 4) & ~3) + (word & 0xff) * 4 - base
    if (poolOffset < 0 || poolOffset + 4 > bytes.length) continue
    const visited = new Set<number>()
    for (let next = index + 2; code.has(next) && next + 2 <= bytes.length; next += 2) {
      if (visited.has(next)) break
      visited.add(next)
      const op = bytes.readUInt16LE(next)
      if ((op & 0xf800) === 0xe000) {
        next = next + 4 + ((op << 21) >> 20) - 2
        continue
      }
      if (op === (0x4478 | register)) {
        const pc = base + next + 4
        references.push({ poolOffset, pc, adjustment: 0 })
        let adjustment = 0
        for (let after = next + 2; code.has(after) && after + 2 <= bytes.length; after += 2) {
          const following = bytes.readUInt16LE(after)
          if ((following & 0xf000) === 0x3000 && ((following >> 8) & 7) === register) {
            adjustment += (following & 0xff) * ((following & 0x0800) === 0 ? 1 : -1)
            references.push({ poolOffset, pc, adjustment })
          } else if (!thumbPreservesRegister(following, register)) break
        }
        break
      }
      if (
        (op & 0xf800) === 0xf000 &&
        next + 4 <= bytes.length &&
        (bytes.readUInt16LE(next + 2) & 0xf800) === 0xf800 &&
        register >= 4
      ) {
        next += 2
        continue
      }
      if ((op & 0xff87) === 0x4780 && register >= 4) continue
      if (!thumbPreservesRegister(op, register)) break
    }
  }
  return references
}

function thumbLiteralReference(bytes: Buffer, base: number, poolOffset: number): number | null {
  const pcs = new Set(
    thumbLiteralReferences(bytes, base)
      .filter((entry) => entry.poolOffset === poolOffset)
      .map((entry) => entry.pc)
  )
  return pcs.size === 1 ? [...pcs][0] : null
}

function localObjectBytes(object: ArmElf, symbol: ElfSymbol, sectionOffset: number): Buffer | null {
  const section = object.sections[symbol.sectionIndex]
  if (!isCandidateReadOnly(section)) return null
  if (section.name.startsWith('.rodata.str')) {
    const start = section.offset + sectionOffset
    if (start < section.offset || start >= section.offset + section.size)
      throw new Error('Local string outside section')
    const end = object.bytes.indexOf(0, start)
    if (end < 0 || end >= section.offset + section.size)
      throw new Error('Unterminated local string')
    return object.bytes.subarray(start, end + 1)
  }
  const sized =
    symbol.size > 0
      ? symbol
      : object
          .symbols(object.section('.symtab'))
          .find(
            (entry) =>
              entry.sectionIndex === symbol.sectionIndex &&
              entry.type === 1 &&
              entry.size > 0 &&
              entry.value === sectionOffset
          )
  const size =
    sized && sized.value === sectionOffset
      ? sized.size
      : symbol.type === 3
        ? section.size - sectionOffset
        : 0
  if (size <= 0 || sectionOffset < 0)
    throw new Error(`Unsupported object-local reference: ${symbol.name}`)
  const start = section.offset + sectionOffset
  if (start < section.offset || start + size > section.offset + section.size)
    throw new Error('Local table exceeds section')
  if (
    object.sections
      .filter((entry) => entry.type === 9 && entry.info === section.index)
      .some((entry) =>
        object
          .relocations(entry)
          .some((rel) => rel.offset < sectionOffset + size && rel.offset + 4 > sectionOffset)
      )
  )
    throw new Error('Local table contains unresolved relocations')
  return object.bytes.subarray(start, start + size)
}

/**
 * A local .rodata relocation matches only when the original pool resolves
 * inside .rodata/.data.rel.ro and those bytes equal the candidate object.
 * The returned address is the relocation symbol (the slot, for GOT_BREL).
 */
function localReadOnly(
  target: ArmElf,
  object: ArmElf,
  fnBytes: Buffer,
  relocation: ElfRelocation,
  base: number,
  poolOffset: number,
  kind: 'rel32' | 'gotoff' | 'gotbrel'
): { destination: number; matches: boolean } | null {
  const symbol = relocation.symbol
  const section = object.sections[symbol.sectionIndex]
  if (!isCandidateReadOnly(section)) return null
  const addend = fnBytes.readInt32LE(poolOffset)
  const place = base + poolOffset
  if (kind === 'rel32') {
    const reference = thumbLiteralReference(fnBytes, base, poolOffset)
    if (reference === null)
      throw new Error(`Unsupported object-local reference: ${symbol.name}: no Thumb PC anchor`)
    const sectionOffset = symbol.value + addend - (place - reference)
    const bytes = localObjectBytes(object, symbol, sectionOffset)
    if (!bytes) return null
    // Only addresses actually formed by this original function are candidates.
    // Searching all .rodata would prove existence, but not that the original used it.
    const originals = target
      .symbols(target.section('.dynsym'))
      .filter((entry) => entry.type === 2 && (entry.value & ~1) === base && entry.size > 0)
    if (originals.length !== 1 || (originals[0].value & 1) === 0)
      throw new Error('Expected one original Thumb function for local reference')
    const original = target.atAddress(base, originals[0].size)
    // Preserve the corresponding-site proof even for switch arms that the
    // conservative reachability walk cannot enter without decoding their tables.
    const corresponding = thumbLiteralReferences(original, base).filter(
      (entry) => entry.poolOffset === poolOffset && entry.pc === reference && entry.adjustment === 0
    )
    if (corresponding.length > 0) {
      const content = (original.readInt32LE(poolOffset) + reference) >>> 0
      if (
        originalReadOnlyHolds(target, content, bytes.length) &&
        target.atAddress(content, bytes.length).equals(bytes)
      )
        return { destination: (content - (sectionOffset - symbol.value)) >>> 0, matches: true }
    }
    const contents = new Set<number>()
    for (const entry of thumbLiteralReferences(original, base, target)) {
      const content = (original.readInt32LE(entry.poolOffset) + entry.pc + entry.adjustment) >>> 0
      if (
        originalReadOnlyHolds(target, content, bytes.length) &&
        target.atAddress(content, bytes.length).equals(bytes)
      )
        contents.add(content)
    }
    if (contents.size !== 1)
      throw new Error(
        `Unsupported object-local reference: ${symbol.name}: ${contents.size} content-verified original addresses`
      )
    // Recover S from the proven content address and the candidate's intra-object addend.
    return { destination: ([...contents][0] - (sectionOffset - symbol.value)) >>> 0, matches: true }
  }
  const originalWord = target.atAddress(place, 4).readInt32LE(0)
  let destination: number
  let content: number
  if (kind === 'gotoff') {
    destination = (originalWord - addend + originalGotBase(target)) >>> 0
    content = destination
  } else {
    const slot = (originalWord - addend + originalGotBase(target)) >>> 0
    const got = target.section('.got')
    if (slot < got.address || slot + 4 > got.address + got.size)
      throw new Error(`Unsupported object-local reference: ${symbol.name}`)
    destination = slot
    content = target.atAddress(slot, 4).readUInt32LE(0)
  }
  // A section symbol's addend includes the PC distance. The ADD separates it
  // from the object's offset so the sized symbol, not the whole section, is compared.
  const sectionOffset = section.name.startsWith('.rodata.str')
    ? symbol.value
    : symbol.size > 0
      ? symbol.value
      : (() => {
          const reference = thumbLiteralReference(fnBytes, base, poolOffset)
          if (reference === null)
            throw new Error(`Unsupported object-local reference: ${symbol.name}`)
          return symbol.value + addend - (place - reference)
        })()
  if (!Number.isSafeInteger(sectionOffset) || sectionOffset < 0)
    throw new Error(`Unsupported object-local reference: ${symbol.name}`)
  const bytes = localObjectBytes(object, symbol, sectionOffset)
  if (!bytes) return null
  if (!originalReadOnlyHolds(target, content, bytes.length))
    throw new Error(`Unsupported object-local reference: ${symbol.name}`)
  return { destination, matches: target.atAddress(content, bytes.length).equals(bytes) }
}

/**
 * a REL32 or GOTOFF32 word against writable data that is not a GLOBAL
 * default-visibility object: a LOCAL object or section symbol in the unit's
 * .data/.bss, a hidden definition, or a hidden undefined name that retail does
 * not export. Returns null for every other symbol, so the existing paths keep
 * deciding them. The address comes only from `data` (the run's layout proof in
 * tools/src/data-objects.ts); the function's own original pool word is never read.
 * The returned destination is S, the address of the relocation's symbol.
 */
function localWritable(
  target: ArmElf,
  object: ArmElf,
  fnBytes: Buffer,
  relocation: ElfRelocation,
  base: number,
  poolOffset: number,
  kind: 'rel32' | 'gotoff',
  data: DataLink | undefined
): { destination: number } | null {
  const symbol = relocation.symbol
  const hidden = symbol.sectionIndex === 0
  if (hidden) {
    if (symbol.visibility !== 2 || symbol.binding !== 1 || (symbol.type !== 0 && symbol.type !== 1))
      return null
    const exported = target
      .symbols(target.section('.dynsym'))
      .some((entry) => entry.name === symbol.name && entry.sectionIndex !== 0)
    if (exported) return null
  } else {
    if (candidateDataKind(object, symbol.sectionIndex) === null) return null
    if (symbol.type === 1 && symbol.binding === 1 && symbol.visibility === 0) return null
  }
  const name = symbol.name || object.sections[symbol.sectionIndex]?.name || '(section)'
  const fail = (why: string): never => {
    throw new Error(`Unsupported object-local reference: ${name} (${why})`)
  }
  if (!data) return fail('local writable data needs the scorer run registry')
  const addend = fnBytes.readInt32LE(poolOffset)
  let fromSymbol = addend
  if (kind === 'rel32') {
    // The REL addend carries the PC distance; separate it from the object offset.
    const reference = thumbLiteralReference(fnBytes, base, poolOffset)
    if (reference === null) return fail('no Thumb PC anchor')
    fromSymbol = addend - (base + poolOffset - reference)
  }
  if (hidden) {
    const { address, size } = data.hiddenObject(symbol.name)
    if (fromSymbol < 0 || fromSymbol >= size) fail('access outside the object')
    return { destination: address }
  }
  let owner: ElfSymbol
  let inside: number
  if (symbol.sectionIndex === 0xfff2) {
    if (symbol.type !== 1) fail('unsupported COMMON symbol')
    owner = symbol
    inside = fromSymbol
  } else {
    if (symbol.type !== 1 && symbol.type !== 3) fail('unsupported symbol type')
    const sectionOffset = symbol.value + fromSymbol
    const covering = object
      .symbols(object.section('.symtab'))
      .filter(
        (entry) =>
          entry.sectionIndex === symbol.sectionIndex &&
          entry.type === 1 &&
          entry.size > 0 &&
          entry.value <= sectionOffset &&
          sectionOffset < entry.value + entry.size
      )
    if (covering.length !== 1) fail(`${covering.length} objects cover the accessed offset`)
    owner = covering[0]
    if (
      symbol.type === 1 &&
      (owner.name !== symbol.name || owner.value !== symbol.value || owner.size !== symbol.size)
    )
      fail('access outside the named object')
    inside = sectionOffset - owner.value
  }
  if (inside < 0 || inside >= owner.size) fail('access outside the object')
  const localObject = owner.binding === 0 && owner.visibility === 0
  const hiddenObject = owner.binding === 1 && owner.visibility === 2
  if (!localObject && !hiddenObject)
    fail('PC- or GOT-relative word against an object that is neither LOCAL nor hidden')
  const address = data.definedObject(object, owner)
  // S + fromSymbol must equal the bound object address plus the accessed offset.
  return { destination: (address + inside - fromSymbol) >>> 0 }
}

/** Resolve proven addresses without masking instruction or literal-pool differences. */
/**
 * Proof state for same-object calls. `active` rejects cycles; `proven` remembers
 * a local callee only after its own resolveFunction result matched one export.
 */
interface CallProof {
  active: Set<string>
  proven: Map<string, number>
}

export function resolveFunction(
  target: ArmElf,
  object: ArmElf,
  name: string,
  address: number,
  proving: CallProof = { active: new Set<string>(), proven: new Map<string, number>() },
  data?: DataLink
): {
  bytes: Buffer
  relocations: { offset: number; type: number; symbol: string; destination: number }[]
} {
  const fn = object.function(name, { zeroSizeExtent: true })
  const symbols = target.symbols(target.section('.dynsym'))
  const got = target.section('.got')
  const dynamicRelocations = target.relocations(target.section('.rel.dyn'))
  const resolved: { offset: number; type: number; symbol: string; destination: number }[] = []
  function executableSection(elf: ArmElf, sectionIndex: number): boolean {
    if (sectionIndex === 0 || sectionIndex >= 0xff00) return false
    const section = elf.sections[sectionIndex]
    return section !== undefined && section.type === 1 && (section.flags & 4) !== 0
  }
  function definedFunctionAddress(symbol: ElfSymbol): number | undefined {
    if (symbol.type !== 2) return undefined
    if (symbol.size === 0 || !executableSection(object, symbol.sectionIndex))
      throw new Error(
        `Defined function reference rejected: ${symbol.name} (unsupported object-local call)`
      )
    if (symbol.binding === 1 && symbol.visibility === 0) return globalDefinedFunction(symbol)
    if (symbol.binding === 0 && symbol.visibility === 0) return localDefinedFunction(symbol)
    throw new Error(
      `Defined function reference rejected: ${symbol.name} (unsupported object-local call)`
    )
  }
  function globalDefinedFunction(symbol: ElfSymbol): number {
    const definitions = object
      .symbols(object.section('.symtab'))
      .filter(
        (entry) =>
          entry.name === symbol.name && entry.sectionIndex !== 0 && entry.sectionIndex < 0xff00
      )
    const exports = symbols.filter(
      (entry) =>
        entry.name === symbol.name &&
        entry.type === 2 &&
        entry.binding === symbol.binding &&
        entry.visibility === 0 &&
        entry.size > 0 &&
        executableSection(target, entry.sectionIndex)
    )
    const exported = exports[0]
    if (
      definitions.length !== 1 ||
      exports.length !== 1 ||
      exported === undefined ||
      exported.size !== symbol.size ||
      (exported.value & 1) !== (symbol.value & 1)
    )
      throw new Error(
        `Defined function reference rejected: ${symbol.name} (unsupported object-local call)`
      )
    return exported.value
  }
  function localDefinedFunction(symbol: ElfSymbol): number {
    if (symbol.name === '') throw new Error('Defined function reference rejected')
    const cached = proving.proven.get(symbol.name)
    if (cached !== undefined) return cached
    if (proving.active.has(symbol.name) || proving.active.size >= 32)
      throw new Error(
        `Defined function reference rejected: ${symbol.name} (unsupported object-local call)`
      )
    const definitions = object
      .symbols(object.section('.symtab'))
      .filter(
        (entry) =>
          entry.name === symbol.name &&
          entry.type === 2 &&
          entry.sectionIndex !== 0 &&
          entry.sectionIndex < 0xff00
      )
    if (definitions.length !== 1)
      throw new Error(
        `Defined function reference rejected: ${symbol.name} (unsupported object-local call)`
      )
    const pool = symbols.filter(
      (entry) =>
        entry.type === 2 &&
        entry.binding === 1 &&
        entry.visibility === 0 &&
        entry.size === symbol.size &&
        (entry.value & 1) === (symbol.value & 1) &&
        entry.name !== '' &&
        executableSection(target, entry.sectionIndex)
    )
    proving.active.add(symbol.name)
    const matches: ElfSymbol[] = []
    try {
      for (const exported of pool) {
        let resolvedCallee: { bytes: Buffer }
        try {
          resolvedCallee = resolveFunction(
            target,
            object,
            symbol.name,
            exported.value & ~1,
            proving,
            data
          )
        } catch {
          continue
        }
        if (resolvedCallee.bytes.length !== exported.size) continue
        if (resolvedCallee.bytes.equals(target.atAddress(exported.value & ~1, exported.size)))
          matches.push(exported)
      }
    } finally {
      proving.active.delete(symbol.name)
    }
    const match = matches[0]
    if (matches.length !== 1 || match === undefined || match.name !== symbol.name)
      throw new Error(
        `Defined function reference rejected: ${symbol.name} (unsupported object-local call)`
      )
    proving.proven.set(symbol.name, match.value)
    return match.value
  }
  /**
   * The symbol address S (with its Thumb bit) for an ARM B/BL/BLX relocation whose REL
   * addend is `addend`. Accepted targets:
   * - a branch that lands inside this function's own bytes, so the slice comparison
   *   covers it (the symbol may be a label, section symbol or nested entry point);
   * - an undefined symbol: its original `.dynsym` definition, or else the ARM `.plt`
   *   stub that one `.rel.plt` JUMP_SLOT names;
   * - a GLOBAL default-visibility function defined elsewhere in this candidate. It counts
   *   only when the one export of that name, size and mode exists and the callee's own
   *   candidate bytes, resolved recursively, equal the original export's whole range.
   */
  function armBranchTarget(relocation: ElfRelocation, addend: number): number {
    const symbol = relocation.symbol
    if (symbol.sectionIndex === fn.section.index) {
      const thumb = symbol.type === 2 ? symbol.value & 1 : 0
      const symbolOffset = symbol.value - thumb - fn.offset
      const landing = symbolOffset + addend + 8
      if (landing >= 0 && landing < fn.bytes.length) return (address + symbolOffset) | thumb
    }
    if (addend !== -8)
      throw new Error(`ARM branch to ${symbol.name} has an unsupported addend ${addend}`)
    if (symbol.sectionIndex === 0) {
      const original = symbols.find(
        (entry) => entry.name === symbol.name && entry.sectionIndex !== 0
      )
      if (original) {
        if (original.type !== 2) throw new Error(`ARM branch to non-function ${symbol.name}`)
        return original.value
      }
      return externalPltStub(target, symbol.name)
    }
    if (
      symbol.type !== 2 ||
      symbol.binding !== 1 ||
      symbol.visibility !== 0 ||
      !executableSection(object, symbol.sectionIndex)
    )
      throw new Error(`Unsupported object-local reference: ${symbol.name}`)
    const value = globalDefinedFunction(symbol)
    const cached = proving.proven.get(symbol.name)
    if (cached !== undefined) return cached
    if (proving.active.has(symbol.name) || proving.active.size >= 32)
      throw new Error(`Defined function reference rejected: ${symbol.name} (recursive call proof)`)
    proving.active.add(symbol.name)
    try {
      const callee = resolveFunction(target, object, symbol.name, value & ~1, proving, data)
      if (!callee.bytes.equals(target.atAddress(value & ~1, symbol.size)))
        throw new Error(`Defined function reference rejected: ${symbol.name} (callee differs)`)
    } finally {
      proving.active.delete(symbol.name)
    }
    proving.proven.set(symbol.name, value)
    return value
  }
  /**
   * Only the original BL at the same place proves which stub: it must be an unconditional BL whose word-aligned
   * stub has exactly this pattern, lies in one executable section, reaches the Thumb callee
   * that the candidate names, and overlaps no sized function.
   */
  function armToThumbStub(place: number, thumbTarget: number): number {
    const original = target.atAddress(place, 4).readUInt32LE(0)
    if (original >>> 24 !== 0xeb) throw new Error('Original ARM call is not an unconditional BL')
    const stub = (place + 8 + (((original & 0xffffff) << 8) >> 6)) >>> 0
    if (stub % 4 !== 0) throw new Error('ARM-to-Thumb stub is not word aligned')
    const home = target.sections.filter(
      (section) =>
        section.type === 1 &&
        (section.flags & 6) === 6 &&
        stub >= section.address &&
        stub + 16 <= section.address + section.size
    )
    if (home.length !== 1) throw new Error('ARM-to-Thumb stub is not in executable code')
    const bytes = target.atAddress(stub, 16)
    if (
      bytes.readUInt32LE(0) !== 0xe59fc004 ||
      bytes.readUInt32LE(4) !== 0xe08fc00c ||
      bytes.readUInt32LE(8) !== 0xe12fff1c
    )
      throw new Error('Unsupported ARM-to-Thumb stub pattern')
    if ((stub + 12 + bytes.readInt32LE(12)) >>> 0 !== thumbTarget)
      throw new Error('ARM-to-Thumb stub destination disagrees with the Thumb callee')
    for (const symbol of symbols) {
      if (symbol.type !== 2 || symbol.sectionIndex === 0 || symbol.size === 0) continue
      const start = symbol.value & ~1
      if (start < stub + 16 && start + symbol.size > stub)
        throw new Error('Sized function overlaps ARM-to-Thumb stub')
    }
    return stub
  }
  function symbolAddress(
    relocation: ElfRelocation,
    allowPlt = false,
    sameTextExport = allowPlt
  ): number {
    const symbol = relocation.symbol
    if (symbol.sectionIndex === fn.section.index) {
      const thumb = symbol.type === 2 ? symbol.value & 1 : 0
      const offset = symbol.value - thumb - fn.offset
      if (offset < 0 || offset >= fn.bytes.length) {
        // It resolves to the one export of that name, size, mode and
        // binding; a GOT word must then still find the one original slot holding it. ABS32
        // and REL32 words stay rejected.
        if (
          sameTextExport &&
          symbol.type === 2 &&
          (symbol.binding === 1 || symbol.binding === 2) &&
          symbol.visibility === 0
        )
          return globalDefinedFunction(symbol)
        throw new Error('Local reference outside function')
      }
      return (address + offset) | thumb
    }
    if (symbol.sectionIndex !== 0) {
      if (
        symbol.type === 1 &&
        symbol.binding === 1 &&
        symbol.visibility === 0 &&
        candidateDataKind(object, symbol.sectionIndex) !== null
      )
        return exportedDataObject(target, object, symbol)
      throw new Error(`Unsupported object-local reference: ${symbol.name}`)
    }
    const original = symbols.find((entry) => entry.name === symbol.name && entry.sectionIndex !== 0)
    if (original) return original.value
    if (symbol.name === '__exidx_start' || symbol.name === '__exidx_end') {
      const exidx = target.sections.filter((section) => section.name === '.ARM.exidx')
      if (exidx.length !== 1 || exidx[0].type !== 0x70000001)
        throw new Error(`No original .ARM.exidx for ${symbol.name}`)
      return symbol.name === '__exidx_start' ? exidx[0].address : exidx[0].address + exidx[0].size
    }
    if (allowPlt) {
      const veneer = externalPltCalls(target).get(symbol.name)
      if (veneer !== undefined) return veneer
    }
    throw new Error(`No original defined symbol: ${symbol.name}`)
  }
  function gotSlots(name: string, value?: number): number[] {
    return dynamicRelocations
      .filter(
        (entry) =>
          entry.offset >= got.address &&
          entry.offset + 4 <= got.address + got.size &&
          ((entry.type === 21 &&
            entry.symbol.name === name &&
            (value !== undefined || entry.symbol.sectionIndex === 0)) ||
            (value !== undefined &&
              entry.type === 23 &&
              target.atAddress(entry.offset, 4).readUInt32LE(0) === value))
      )
      .map((entry) => entry.offset)
  }
  /**
   * a GOT word (GOT_BREL or GOT_PREL) naming a FUNC the unit defines in another
   * section (a whole original module built with -ffunction-sections that takes a sibling's
   * address). It resolves exactly like an extern of that name: only a GLOBAL
   * default-visibility function with one definition in the unit, matched to the one export
   * of that name, binding, size and mode; the caller then still needs the one original GOT
   * slot that holds that address.
   * Returns undefined for every symbol that is not such a FUNC.
   */
  function definedFunctionGotValue(symbol: ElfSymbol): number | undefined {
    if (
      symbol.type !== 2 ||
      symbol.sectionIndex === 0 ||
      symbol.sectionIndex >= 0xff00 ||
      symbol.sectionIndex === fn.section.index
    )
      return undefined
    if (
      symbol.binding !== 1 ||
      symbol.visibility !== 0 ||
      symbol.size === 0 ||
      !executableSection(object, symbol.sectionIndex)
    )
      throw new Error(
        `Defined function reference rejected: ${symbol.name} (GOT word to a function that is not a sized GLOBAL default-visibility definition)`
      )
    // The extern spelling takes the first defined .dynsym entry of the name; require it to be
    // the only one, so both spellings always name the same address.
    if (
      symbols.filter((entry) => entry.name === symbol.name && entry.sectionIndex !== 0).length !== 1
    )
      throw new Error(
        `Defined function reference rejected: ${symbol.name} (not exactly one original definition of the name)`
      )
    return globalDefinedFunction(symbol)
  }
  function gotAddress(relocation: ElfRelocation): number {
    const name = relocation.symbol.name
    // An undefined import has no address. Its one GLOB_DAT slot is the value a
    // GOT_PREL pool word must name; a different symbol is a different slot.
    let value: number | undefined = definedFunctionGotValue(relocation.symbol)
    if (value === undefined)
      try {
        value = symbolAddress(relocation, false, true)
      } catch (error) {
        if (!(error instanceof Error) || !error.message.startsWith('No original defined symbol:'))
          throw error
      }
    const slots = gotSlots(name, value)
    if (slots.length !== 1)
      throw new Error(`Expected one original GOT slot for ${name}, found ${slots.length}`)
    return slots[0]
  }
  for (const relocation of fn.relocations) {
    const offset = relocation.offset - fn.offset
    if (offset + 4 > fn.bytes.length) throw new Error('Relocation exceeds function')
    const place = address + offset
    let destination: number
    switch (relocation.type) {
      case 10: {
        const otherSection =
          relocation.symbol.sectionIndex !== 0 &&
          relocation.symbol.sectionIndex !== fn.section.index
        const defined = otherSection ? definedFunctionAddress(relocation.symbol) : undefined
        destination = defined !== undefined ? defined : symbolAddress(relocation, true)
        if (defined === undefined && (destination & 1) === 0) {
          try {
            destination = resolveDefinedArmVeneer({
              target,
              candidate: {
                thumb: (fn.symbol.value & 1) !== 0,
                size: fn.bytes.length,
                bytes: fn.bytes,
                relocationOffset: offset,
                referenceSectionIndex: relocation.symbol.sectionIndex
              },
              originalFunctionName: name,
              originalFunctionAddress: address,
              originalFunctionSize: fn.symbol.binding === 0 ? fn.bytes.length : undefined,
              referencedOriginalSymbolName: relocation.symbol.name,
              thumbCallAddend
            })
          } catch (cause) {
            // A different candidate layout can move the call. Resolve only a
            // unique veneer already entered by reachable original BL sites.
            const original = symbols.find(
              (entry) => entry.name === name && entry.value === address + 1
            )
            const veneers = new Set<number>()
            if (
              original &&
              (fn.symbol.value & 1) !== 0 &&
              thumbCallAddend(fn.bytes, offset) === -4
            ) {
              const bytes = target.atAddress(address, original.size)
              for (const site of thumbCodeOffsets(bytes, address, target)) {
                if (
                  site + 4 > bytes.length ||
                  (bytes.readUInt16LE(site) & 0xf800) !== 0xf000 ||
                  (bytes.readUInt16LE(site + 2) & 0xf800) !== 0xf800
                )
                  continue
                const proof = Buffer.from(bytes)
                writeThumbCall(proof, site, -4)
                try {
                  veneers.add(
                    resolveDefinedArmVeneer({
                      target,
                      candidate: {
                        thumb: true,
                        size: proof.length,
                        bytes: proof,
                        relocationOffset: site,
                        referenceSectionIndex: relocation.symbol.sectionIndex
                      },
                      originalFunctionName: name,
                      originalFunctionAddress: address,
                      referencedOriginalSymbolName: relocation.symbol.name,
                      thumbCallAddend
                    })
                  )
                } catch {
                  /* An unrelated call is not evidence for this symbol. */
                }
              }
            }
            if (veneers.size !== 1)
              throw new Error('ARM interworking veneer proof failed', { cause })
            destination = [...veneers][0]
          }
        }
        const addend = thumbCallAddend(fn.bytes, offset)
        writeThumbCall(fn.bytes, offset, (destination & ~1) + addend - place)
        break
      }
      case 96:
        destination = gotAddress(relocation)
        fn.bytes.writeUInt32LE((destination + fn.bytes.readInt32LE(offset) - place) >>> 0, offset)
        break
      case 25:
        if (
          relocation.symbol.name !== '_GLOBAL_OFFSET_TABLE_' ||
          relocation.symbol.sectionIndex !== 0 ||
          relocation.symbol.value !== 0
        )
          throw new Error('Unsupported R_ARM_BASE_PREL symbol')
        // B(S) + A - P: GCC's addend carries the distance from the pool to
        // the instruction that adds PC. Preserve it rather than copying a pool word.
        destination = originalGotBase(target)
        fn.bytes.writeUInt32LE((destination + fn.bytes.readInt32LE(offset) - place) >>> 0, offset)
        break
      case 26: {
        const local = localReadOnly(
          target,
          object,
          fn.bytes,
          relocation,
          address,
          offset,
          'gotbrel'
        )
        if (local) {
          destination = local.destination
          if (local.matches)
            fn.bytes.writeUInt32LE(
              (destination + fn.bytes.readInt32LE(offset) - originalGotBase(target)) >>> 0,
              offset
            )
          break
        }
        destination = gotAddress(relocation)
        fn.bytes.writeUInt32LE(
          (destination + fn.bytes.readInt32LE(offset) - originalGotBase(target)) >>> 0,
          offset
        )
        break
      }
      case 2:
        destination = symbolAddress(relocation)
        fn.bytes.writeUInt32LE((destination + fn.bytes.readInt32LE(offset)) >>> 0, offset)
        break
      case 3: {
        const writable = localWritable(
          target,
          object,
          fn.bytes,
          relocation,
          address,
          offset,
          'rel32',
          data
        )
        if (writable) {
          destination = writable.destination
          fn.bytes.writeUInt32LE((destination + fn.bytes.readInt32LE(offset) - place) >>> 0, offset)
          break
        }
        const local = localReadOnly(target, object, fn.bytes, relocation, address, offset, 'rel32')
        if (local) {
          destination = local.destination
          if (local.matches)
            fn.bytes.writeUInt32LE(
              (destination + fn.bytes.readInt32LE(offset) - place) >>> 0,
              offset
            )
          break
        }
        destination = symbolAddress(relocation)
        fn.bytes.writeUInt32LE((destination + fn.bytes.readInt32LE(offset) - place) >>> 0, offset)
        break
      }
      case 24: {
        const writable = localWritable(
          target,
          object,
          fn.bytes,
          relocation,
          address,
          offset,
          'gotoff',
          data
        )
        if (writable) {
          destination = writable.destination
          fn.bytes.writeUInt32LE(
            (destination + fn.bytes.readInt32LE(offset) - originalGotBase(target)) >>> 0,
            offset
          )
          break
        }
        const local = localReadOnly(target, object, fn.bytes, relocation, address, offset, 'gotoff')
        if (!local) throw new Error(`Unsupported relocation 24 for ${relocation.symbol.name}`)
        destination = local.destination
        if (local.matches)
          fn.bytes.writeUInt32LE(
            (destination + fn.bytes.readInt32LE(offset) - originalGotBase(target)) >>> 0,
            offset
          )
        break
      }
      case 28:
      case 29: {
        // R_ARM_CALL (unconditional BL, or BLX to Thumb) and R_ARM_JUMP24 (B, or a
        // conditional BL), each with its REL addend in imm24 (libgcc's ARM assembly).
        const word = fn.bytes.readUInt32LE(offset)
        const condition = word >>> 28
        // Bit 24 is L (link) for B/BL and H (halfword) for BLX.
        const bit24 = (word & 0x01000000) !== 0
        const blx = condition === 15
        const accepted =
          relocation.type === 28
            ? blx || (bit24 && condition === 14)
            : !blx && !(bit24 && condition === 14)
        if ((word & 0x0e000000) !== 0x0a000000 || !accepted)
          throw new Error(`Relocation ${relocation.type} is not on a supported ARM branch`)
        if ((place & 3) !== 0) throw new Error('ARM branch is not word aligned')
        const addend = (((word & 0xffffff) << 8) >> 6) + (blx && bit24 ? 2 : 0)
        destination = armBranchTarget(relocation, addend)
        if (blx && (destination & 1) === 0) throw new Error('ARM BLX to ARM code is unsupported')
        if (!blx && (destination & 3) !== 0) {
          if (relocation.type !== 28 || (destination & 1) === 0)
            throw new Error('ARM branch to Thumb code is unsupported')
          try {
            destination = armToThumbStub(place, destination)
          } catch (cause) {
            throw new Error('ARM branch to Thumb code is unsupported', { cause })
          }
        }
        const displacement = (destination & ~1) + addend - place
        if (displacement < -0x2000000 || displacement > (blx ? 0x1fffffe : 0x1fffffc))
          throw new Error('ARM branch target is outside range')
        const fixed = blx ? (word & 0xfe000000) | ((displacement & 2) << 23) : word & 0xff000000
        fn.bytes.writeUInt32LE((fixed | ((displacement >> 2) & 0xffffff)) >>> 0, offset)
        break
      }
      default:
        throw new Error(`Unsupported relocation ${relocation.type} for ${relocation.symbol.name}`)
    }
    resolved.push({ offset, type: relocation.type, symbol: relocation.symbol.name, destination })
  }
  return { bytes: fn.bytes, relocations: resolved }
}
