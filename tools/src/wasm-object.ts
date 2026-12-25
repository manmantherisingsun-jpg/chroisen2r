/*
 * read and edit the symbols of a relocatable WebAssembly object (clang -c output, "linking" version 2).
 *
 * tools/src/port-build.ts edits ELF objects with objcopy (weaken donor copies, rename references). LLVM's objcopy does
 * neither for wasm, and wasm needs one more thing: every call carries its full signature, and a call whose
 * declaration disagrees with the definition traps instead of passing a stale register. This module reads each
 * symbol's signature and rewrites the "linking" and "import" sections; code, data and relocations refer to
 * symbols by index, so they stay byte for byte as clang wrote them.
 */
const SECTION_TYPE = 1
const SECTION_IMPORT = 2
const SECTION_FUNCTION = 3
const SYMBOL_TABLE = 8
const SEGMENT_INFO = 5

export const SYMTAB_FUNCTION = 0
export const SYMTAB_DATA = 1
const SYMTAB_SECTION = 3
export const FLAG_WEAK = 1
export const FLAG_LOCAL = 2
export const FLAG_UNDEFINED = 0x10
export const FLAG_EXPLICIT_NAME = 0x40

const VALUE_TYPES: Record<number, string> = {
  0x7f: 'i32',
  0x7e: 'i64',
  0x7d: 'f32',
  0x7c: 'f64',
  0x7b: 'v128',
  0x70: 'funcref',
  0x6f: 'externref'
}

export interface Signature {
  params: string[]
  results: string[]
}
export interface WasmSymbol {
  kind: number
  flags: number
  name: string
  /** Function, global, table or section index (not for data). */
  index: number
  segment?: number
  offset?: number
  size?: number
  signature?: Signature
}
interface Section {
  id: number
  name?: string
  /** The section's contents, without id and size (custom: with its name). */
  body: Buffer
}

class Reader {
  at = 0
  constructor(readonly bytes: Buffer) {}
  get done(): boolean {
    return this.at >= this.bytes.length
  }
  byte(): number {
    if (this.done) throw new Error('wasm object: read past the end')
    return this.bytes[this.at++]
  }
  uleb(): number {
    let value = 0
    for (let scale = 1; ; scale *= 128) {
      const byte = this.byte()
      value += (byte & 127) * scale
      if (byte < 128) return value
    }
  }
  take(size: number): Buffer {
    if (this.at + size > this.bytes.length) throw new Error('wasm object: truncated')
    return this.bytes.subarray(this.at, (this.at += size))
  }
  text(): string {
    return this.take(this.uleb()).toString('utf8')
  }
}

export function uleb(value: number): Buffer {
  const out: number[] = []
  do {
    const byte = value % 128
    value = Math.floor(value / 128)
    out.push(value ? byte | 128 : byte)
  } while (value)
  return Buffer.from(out)
}
const text = (value: string): Buffer => {
  const bytes = Buffer.from(value, 'utf8')
  return Buffer.concat([uleb(bytes.length), bytes])
}

/** `i32,i32->i32`: the key two declarations of one function are compared by. */
export const signatureKey = (s: Signature): string =>
  `${s.params.join(',')}->${s.results.join(',')}`

export class WasmObject {
  private readonly sections: Section[] = []
  private readonly types: Signature[] = []
  /** Import entries: module, field, and the raw descriptor bytes that follow them. */
  private readonly imports: { module: string; field: string; kind: number; desc: Buffer }[] = []
  private readonly functionTypes: number[] = []
  readonly segments: { name: string; alignment: number; flags: number }[] = []
  readonly symbols: WasmSymbol[] = []

  constructor(bytes: Buffer) {
    if (bytes.length < 8 || bytes.readUInt32BE(0) !== 0x0061736d || bytes.readUInt32LE(4) !== 1)
      throw new Error('not a wasm object')
    const reader = new Reader(bytes)
    reader.at = 8
    while (!reader.done) {
      const id = reader.byte()
      const body = reader.take(reader.uleb())
      this.sections.push({ id, body, name: id === 0 ? new Reader(body).text() : undefined })
    }
    for (const section of this.sections) {
      const r = new Reader(section.body)
      if (section.id === SECTION_TYPE) this.readTypes(r)
      else if (section.id === SECTION_IMPORT) this.readImports(r)
      else if (section.id === SECTION_FUNCTION)
        for (let n = r.uleb(); n > 0; n--) this.functionTypes.push(r.uleb())
    }
    const linking = this.sections.find((s) => s.name === 'linking')
    if (!linking) throw new Error('wasm object without a linking section')
    this.readLinking(linking)
  }

  private readTypes(r: Reader): void {
    const list = (): string[] =>
      Array.from({ length: r.uleb() }, () => {
        const code = r.byte()
        const name = VALUE_TYPES[code]
        if (!name) throw new Error(`wasm object: value type ${String(code)}`)
        return name
      })
    for (let n = r.uleb(); n > 0; n--) {
      if (r.byte() !== 0x60) throw new Error('wasm object: unsupported type form')
      const params = list()
      this.types.push({ params, results: list() })
    }
  }

  private readImports(r: Reader): void {
    for (let n = r.uleb(); n > 0; n--) {
      const module = r.text()
      const field = r.text()
      const start = r.at
      const kind = r.byte()
      if (kind === 0) r.uleb()
      else if (kind === 1 || kind === 2) {
        if (kind === 1) r.byte()
        const flags = r.byte()
        r.uleb()
        if (flags & 1) r.uleb()
      } else if (kind === 3) r.take(2)
      else if (kind === 4) {
        r.byte()
        r.uleb()
      } else throw new Error(`wasm object: import kind ${String(kind)}`)
      this.imports.push({ module, field, kind, desc: r.bytes.subarray(start, r.at) })
    }
  }

  private importOf(kind: number, index: number): (typeof this.imports)[number] | undefined {
    return this.imports.filter((i) => i.kind === kind)[index]
  }

  private readLinking(section: Section): void {
    const r = new Reader(section.body)
    r.text()
    const version = r.uleb()
    if (version !== 2) throw new Error(`wasm object: linking version ${String(version)}`)
    while (!r.done) {
      const type = r.byte()
      const s = new Reader(r.take(r.uleb()))
      if (type === SEGMENT_INFO)
        for (let n = s.uleb(); n > 0; n--)
          this.segments.push({ name: s.text(), alignment: s.uleb(), flags: s.uleb() })
      if (type !== SYMBOL_TABLE) continue
      for (let n = s.uleb(); n > 0; n--) this.symbols.push(this.readSymbol(s))
    }
  }

  private readSymbol(s: Reader): WasmSymbol {
    const kind = s.byte()
    const flags = s.uleb()
    const undefinedSymbol = (flags & FLAG_UNDEFINED) !== 0
    if (kind === SYMTAB_DATA) {
      const name = s.text()
      if (undefinedSymbol) return { kind, flags, name, index: -1 }
      return { kind, flags, name, index: -1, segment: s.uleb(), offset: s.uleb(), size: s.uleb() }
    }
    const index = s.uleb()
    if (kind === SYMTAB_SECTION) return { kind, flags, name: '', index }
    /* Function 0, global 2, event 4, table 5 -> import kinds 0, 3, 4, 1. */
    const importKind = { 0: 0, 2: 3, 4: 4, 5: 1 }[kind]
    if (importKind === undefined) throw new Error(`wasm object: symbol kind ${String(kind)}`)
    const name =
      !undefinedSymbol || flags & FLAG_EXPLICIT_NAME
        ? s.text()
        : (this.importOf(importKind, index)?.field ?? '')
    const symbol: WasmSymbol = { kind, flags, name, index }
    if (kind === SYMTAB_FUNCTION) symbol.signature = this.functionSignature(index)
    return symbol
  }

  private functionSignature(index: number): Signature {
    const imported = this.imports.filter((i) => i.kind === 0)
    const type =
      index < imported.length
        ? new Reader(imported[index].desc.subarray(1)).uleb()
        : this.functionTypes[index - imported.length]
    const signature = this.types[type]
    if (!signature) throw new Error(`wasm object: function ${String(index)} has no type`)
    return signature
  }

  /** Global (non-local) defined functions and data, by name. */
  defined(kind: number): WasmSymbol[] {
    return this.symbols.filter(
      (s) => s.kind === kind && !(s.flags & FLAG_UNDEFINED) && !(s.flags & FLAG_LOCAL)
    )
  }
  undefinedFunctions(): WasmSymbol[] {
    return this.symbols.filter((s) => s.kind === SYMTAB_FUNCTION && s.flags & FLAG_UNDEFINED)
  }

  /** Rename every global symbol (definition and references alike, as objcopy --redefine-sym). */
  rename(from: string, to: string): boolean {
    let hit = false
    for (const symbol of this.symbols) {
      if (symbol.name !== from || symbol.flags & FLAG_LOCAL) continue
      symbol.name = to
      hit = true
      if (symbol.kind !== SYMTAB_FUNCTION || !(symbol.flags & FLAG_UNDEFINED)) continue
      const entry = this.importOf(0, symbol.index)
      if (entry) entry.field = to
    }
    return hit
  }
  weaken(name: string): void {
    for (const symbol of this.symbols)
      if (symbol.name === name && !(symbol.flags & (FLAG_UNDEFINED | FLAG_LOCAL)))
        symbol.flags |= FLAG_WEAK
  }

  bytes(): Buffer {
    const out: Buffer[] = [Buffer.from([0, 0x61, 0x73, 0x6d, 1, 0, 0, 0])]
    for (const section of this.sections) {
      const body =
        section.id === SECTION_IMPORT
          ? Buffer.concat([
              uleb(this.imports.length),
              ...this.imports.map((i) => Buffer.concat([text(i.module), text(i.field), i.desc]))
            ])
          : section.name === 'linking'
            ? this.linkingBody(section)
            : section.body
      out.push(Buffer.from([section.id]), uleb(body.length), body)
    }
    return Buffer.concat(out)
  }

  private linkingBody(section: Section): Buffer {
    const r = new Reader(section.body)
    r.text()
    r.uleb()
    const out: Buffer[] = [text('linking'), uleb(2)]
    while (!r.done) {
      const type = r.byte()
      let body = r.take(r.uleb())
      if (type === SYMBOL_TABLE)
        body = Buffer.concat([uleb(this.symbols.length), ...this.symbols.map(symbolBytes)])
      out.push(Buffer.from([type]), uleb(body.length), body)
    }
    return Buffer.concat(out)
  }
}

function symbolBytes(symbol: WasmSymbol): Buffer {
  const head = Buffer.concat([Buffer.from([symbol.kind]), uleb(symbol.flags)])
  const undefinedSymbol = (symbol.flags & FLAG_UNDEFINED) !== 0
  if (symbol.kind === SYMTAB_DATA)
    return Buffer.concat(
      undefinedSymbol
        ? [head, text(symbol.name)]
        : [
            head,
            text(symbol.name),
            uleb(symbol.segment ?? 0),
            uleb(symbol.offset ?? 0),
            uleb(symbol.size ?? 0)
          ]
    )
  if (symbol.kind === SYMTAB_SECTION) return Buffer.concat([head, uleb(symbol.index)])
  return Buffer.concat(
    undefinedSymbol && !(symbol.flags & FLAG_EXPLICIT_NAME)
      ? [head, uleb(symbol.index)]
      : [head, uleb(symbol.index), text(symbol.name)]
  )
}
