/*
 * `pnpm decomp:score [--rebuild]` scores candidate functions against the original
 * ARM slices. --rebuild bypasses the object cache; otherwise a cached object is
 * reused when its receipt still matches.
 *
 * Phases: read decomp/config.json; check lib/libchroisen2native.so against
 * decomp/catalog.json; seed out/decomp/toolchain from the pinned compiler
 * copy and re-hash every pinned tool; check compiler --version and -dumpmachine,
 * then the cc1 and as the relocated driver actually selects; per unit validate
 * the flags, syntax-check with -Wall -Werror -fsyntax-only, hash the source and
 * preprocessed text to key out/decomp/cache/<manifestHash>/, compile or reuse
 * candidate.o; finally resolve each catalog function into
 * exact/near/unsupported/no candidate.
 *
 * Outputs: out/decomp/status.json, out/decomp/scoreboard.md, and one <name>.json evidence
 * file per compared function. --config selects another config and --output another place
 * for the first two.
 *
 * Safety: a pinned tool, compiler or library hash that differs, an ARM/Thumb mode
 * mismatch or a relocation it can't resolve is an error or an inexact function, never a pass.
 *
 * Examples:
 *   pnpm decomp:score --rebuild
 *   pnpm decomp:score
 */
import { createHash } from 'node:crypto'
import { spawnSync } from 'node:child_process'
import { cpSync, existsSync, mkdirSync, readFileSync, renameSync, writeFileSync } from 'node:fs'
import { dirname, join, resolve } from 'node:path'
import { fileURLToPath } from 'node:url'
import { ArmElf } from './elf.js'
import { resolveFunction } from './relocations.js'
import { DataLink } from './data-objects.js'
import { effectiveUnitArgs } from './match-profile.js'

interface Unit {
  source: string
  functions: string[]
  profileArgs?: string[]
  args: string[]
}
interface Config {
  compiler: {
    id: string
    seed: string
    directory: string
    version: string
    target: string
    tools: { path: string; sha256: string }[]
  }
  profile: { id: string; args: string[] }
  units: Unit[]
}
interface CatalogFunction {
  addr: string
  symbol: string
  names: string[]
  bodySize: number
  declaredSize: number
  sha256: string
}
interface Result {
  name: string
  names: string[]
  address: string
  status: 'exact' | 'near' | 'no candidate' | 'unsupported'
  targetSize: number
  targetHash: string
  candidateSize?: number
  resolvedHash?: string
  differingBytes?: number
  firstMismatch?: number | null
  error?: string
  source?: string
  sourceHash?: string
  manifestHash?: string
  objectHash?: string
  evidence?: string
  relocations?: { offset: number; type: number; symbol: string; destination: number }[]
}
const hash = (value: Buffer | string): string => createHash('sha256').update(value).digest('hex')
const readJson = <T>(path: string): T => JSON.parse(readFileSync(path, 'utf8')) as T
function writeJson(path: string, value: unknown): void {
  mkdirSync(dirname(path), { recursive: true })
  const temporary = `${path}.${process.pid}.tmp`
  writeFileSync(temporary, JSON.stringify(value, null, 2) + '\n')
  renameSync(temporary, path)
}
function run(executable: string, args: string[]): string {
  const result = spawnSync(executable, args, {
    encoding: 'utf8',
    timeout: 120_000,
    maxBuffer: 32 * 1024 * 1024
  })
  if (result.error || result.status !== 0)
    throw new Error(`${executable}: ${result.error?.message ?? result.stderr}`)
  return result.stdout
}

/** Count positions where `original` and `candidate` differ, and the offset of the first one. */
export function byteDifference(
  original: Buffer,
  candidate: Buffer
): {
  differingBytes: number
  firstMismatch: number | null
} {
  let differingBytes = 0
  let firstMismatch: number | null = null
  for (let offset = 0; offset < Math.max(original.length, candidate.length); offset++) {
    if (original[offset] !== candidate[offset]) {
      differingBytes++
      firstMismatch ??= offset
    }
  }
  return { differingBytes, firstMismatch }
}

/**
 * Compare one resolved candidate symbol against its catalog row. Normally the symbol's
 * declared size equals the row's body, and the whole slice must match. An entry point
 * that falls through into the following catalog functions (libgcc's assembly) declares
 * more bytes than its body: the candidate must declare the same size, and its whole
 * declared range must match the original as one group. The row then reports its body
 * slice and SHA-256, and every differing byte anywhere in the group counts.
 */
export function compareCatalogSlice(
  row: { bodySize: number; declaredSize: number; sha256: string },
  originalDeclared: Buffer,
  resolved: Buffer
): {
  status: 'exact' | 'near'
  bytes: Buffer
  resolvedHash: string
  differingBytes: number
  firstMismatch: number | null
} {
  if (originalDeclared.length !== row.declaredSize)
    throw new Error('Original range does not match the declared size')
  let bytes = resolved
  if (row.bodySize !== row.declaredSize) {
    if (row.bodySize > row.declaredSize || resolved.length !== row.declaredSize)
      throw new Error('Overlapping symbol requires group verification')
    bytes = resolved.subarray(0, row.bodySize)
  }
  const difference = byteDifference(originalDeclared, resolved)
  const resolvedHash = hash(bytes)
  const status = difference.differingBytes === 0 && resolvedHash === row.sha256 ? 'exact' : 'near'
  return { status, bytes, resolvedHash, ...difference }
}

/**
 * What the setup has not put in place yet, as one line for the user, or null. The library
 * comes out of the user's APK and the compiler out of the pinned NDK archive.
 */
export function missingSetup(
  root: string,
  config: { compiler: { seed: string; directory: string } }
): string | null {
  const library = join(root, 'lib/libchroisen2native.so')
  if (!existsSync(library))
    return `${library} is missing: it comes out of your own 1.0.6 APK, run \`pnpm decomp:setup --apk FILE\` first`
  const seed = resolve(root, config.compiler.seed)
  if (!existsSync(resolve(root, config.compiler.directory)) && !existsSync(seed))
    return `${seed} is missing: the pinned compiler is not unpacked, run \`pnpm decomp:setup\` first`
  return null
}

/**
 * Compile each configured unit (reusing a cached object when its receipt still matches),
 * resolve every catalog function's relocations against the live `.so`, classify each as
 * exact/near/unsupported/no candidate, and write the result JSON plus the scoreboard markdown.
 */
export function score(
  root: string,
  rebuild = false,
  options: { config?: string; output?: string } = {}
): void {
  const configPath = resolve(root, options.config ?? 'decomp/config.json')
  const output = options.output ? resolve(root, options.output) : root
  const matchesPath = join(output, 'out/decomp/status.json')
  const scoreboardPath = join(output, 'out/decomp/scoreboard.md')
  mkdirSync(dirname(scoreboardPath), { recursive: true })
  const config = readJson<Config>(configPath)
  const library = join(root, 'lib/libchroisen2native.so')
  const missing = missingSetup(root, config)
  if (missing) {
    console.error(missing)
    process.exit(1)
  }
  const target = new ArmElf(readFileSync(library))
  const catalog = readJson<{ soSha256: string; functions: CatalogFunction[] }>(
    join(root, 'decomp/catalog.json')
  )
  if (hash(target.bytes) !== catalog.soSha256) throw new Error('Library/catalog hash mismatch')
  const directory = resolve(root, config.compiler.directory)
  if (!existsSync(directory))
    cpSync(resolve(root, config.compiler.seed), directory, { recursive: true })
  for (const tool of config.compiler.tools) {
    if (hash(readFileSync(join(directory, tool.path))) !== tool.sha256)
      throw new Error(`Pinned tool changed: ${tool.path}`)
  }
  const executable = join(directory, config.compiler.tools[0].path)
  const version = run(executable, ['--version']).split('\n')[0]
  const machine = run(executable, ['-dumpmachine']).trim()
  if (version !== config.compiler.version || machine !== config.compiler.target)
    throw new Error('Pinned compiler identity mismatch')
  // Check the tools the relocated driver actually selects, not just the copied files.
  for (const [index, toolName] of ['cc1', 'as'].entries()) {
    const selected = run(executable, [`-print-prog-name=${toolName}`]).trim()
    if (hash(readFileSync(selected)) !== config.compiler.tools[index + 1].sha256)
      throw new Error(`Driver selected unpinned ${toolName}`)
  }
  writeJson(join(root, 'out/decomp/compiler.json'), {
    ...config.compiler,
    profile: config.profile
  })
  const candidates = new Map<
    string,
    { unit: Unit; object: ArmElf; manifestHash: string; sourceHash: string }
  >()
  const objects: ArmElf[] = []
  // Units compile one after another; unchanged ones come from the cache.
  for (const unit of config.units) {
    const source = resolve(root, unit.source)
    const args = effectiveUnitArgs(config.profile.args, unit)
    const sourceHash = hash(readFileSync(source))
    const syntaxCommand = [...args, '-Wall', '-Werror', '-fsyntax-only', source]
    run(executable, syntaxCommand)
    const preprocessed = run(executable, [...args, '-E', source])
    const manifest = {
      compiler: config.compiler,
      args,
      source: unit.source,
      sourceHash,
      preprocessedHash: hash(preprocessed)
    }
    const manifestHash = hash(JSON.stringify(manifest))
    const cache = join(root, 'out/decomp/cache', manifestHash)
    const objectPath = join(cache, 'candidate.o')
    mkdirSync(cache, { recursive: true })
    const receiptPath = join(cache, 'object.json')
    if (
      rebuild ||
      !existsSync(objectPath) ||
      !existsSync(receiptPath) ||
      readJson<{ sha256: string }>(receiptPath).sha256 !== hash(readFileSync(objectPath))
    ) {
      run(executable, [...args, '-c', source, '-o', objectPath])
      writeJson(receiptPath, { sha256: hash(readFileSync(objectPath)) })
    }
    writeJson(join(cache, 'compiler.json'), {
      ...manifest,
      executable,
      syntaxCommand,
      command: [...args, '-c', source, '-o', objectPath]
    })
    const object = new ArmElf(readFileSync(objectPath))
    if (object.type !== 1) throw new Error('Expected relocatable candidate ELF')
    objects.push(object)
    for (const name of unit.functions) {
      if (candidates.has(name)) throw new Error(`Duplicate candidate: ${name}`)
      if (!catalog.functions.some((fn) => fn.names.includes(name)))
        throw new Error(`Unknown function: ${name}`)
      object.function(name, { zeroSizeExtent: true })
      candidates.set(name, { unit, object, manifestHash, sourceHash })
    }
  }
  // LOCAL and hidden writable data of every configured unit compete for the same
  // unexported retail slots, so their binding is proven over the whole run.
  const data = new DataLink(target, objects)
  const results: Result[] = catalog.functions.map((fn) => {
    const original = target.atAddress(Number(fn.addr), fn.bodySize)
    if (hash(original) !== fn.sha256) throw new Error(`Catalog slice hash mismatch: ${fn.addr}`)
    const name = fn.names.find((name) => candidates.has(name)) ?? fn.names[0]
    const candidate = candidates.get(name)
    const common = {
      name,
      names: fn.names,
      address: fn.addr,
      targetSize: fn.bodySize,
      targetHash: fn.sha256
    }
    if (!candidate) return { ...common, status: 'no candidate' }
    const { unit, object, manifestHash, sourceHash } = candidate
    const evidence = `out/decomp/cache/${manifestHash}/${name}.json`
    const provenance = {
      source: unit.source,
      sourceHash,
      manifestHash,
      objectHash: hash(object.bytes),
      evidence
    }
    try {
      const grouped = fn.bodySize !== fn.declaredSize
      if (
        grouped &&
        object.function(name, { zeroSizeExtent: true }).symbol.size !== fn.declaredSize
      )
        throw new Error('Overlapping symbol requires group verification')
      if (
        (object.function(name, { zeroSizeExtent: true }).symbol.value & 1) !==
        (Number(fn.symbol) & 1)
      )
        throw new Error('ARM/Thumb mode mismatch')
      const resolved = resolveFunction(target, object, name, Number(fn.addr), undefined, data)
      const declared = grouped ? target.atAddress(Number(fn.addr), fn.declaredSize) : original
      const { status, bytes, resolvedHash, ...difference } = compareCatalogSlice(
        fn,
        declared,
        resolved.bytes
      )
      const result: Result = {
        ...common,
        ...provenance,
        status,
        candidateSize: bytes.length,
        resolvedHash,
        ...difference,
        relocations: resolved.relocations
      }
      writeJson(join(root, evidence), {
        ...result,
        targetBytes: original.toString('hex'),
        candidateBytes: bytes.toString('hex'),
        // A fall-through entry point is compared over its whole declared range.
        ...(grouped && {
          groupSize: fn.declaredSize,
          groupTargetBytes: declared.toString('hex'),
          groupCandidateBytes: resolved.bytes.toString('hex')
        })
      })
      return result
    } catch (error) {
      const result: Result = {
        ...common,
        ...provenance,
        status: 'unsupported',
        error: error instanceof Error ? error.message : String(error)
      }
      writeJson(join(root, evidence), result)
      return result
    }
  })
  const exact = results.filter((row) => row.status === 'exact')
  const matchedBytes = exact.reduce((sum, row) => sum + row.targetSize, 0)
  const catalogBytes = results.reduce((sum, row) => sum + row.targetSize, 0)
  const summary = {
    exactFunctionCount: exact.length,
    matchedBytes,
    catalogFunctionCount: results.length,
    catalogBytes,
    functionPercent: (100 * exact.length) / results.length,
    bytePercent: (100 * matchedBytes) / catalogBytes,
    nearFunctionCount: results.filter((row) => row.status === 'near').length,
    unsupportedFunctionCount: results.filter((row) => row.status === 'unsupported').length,
    noCandidateFunctionCount: results.filter((row) => row.status === 'no candidate').length
  }
  const trivial = exact.filter((row) => row.targetSize <= 4)
  const sources = [...new Set(config.units.map((unit) => unit.source))].map((source) => {
    const rows = results.filter((row) => row.source === source)
    const exactRows = rows.filter((row) => row.status === 'exact')
    return {
      source,
      candidates: rows.length,
      exactFunctions: exactRows.length,
      exactBytes: exactRows.reduce((sum, row) => sum + row.targetSize, 0)
    }
  })
  writeJson(matchesPath, {
    schema: 1,
    targetHash: catalog.soSha256,
    config: options.config ?? 'decomp/config.json',
    configHash: hash(readFileSync(configPath)),
    compiler: config.compiler,
    profile: config.profile,
    scope:
      'Complete function slices, matching mode/size/SHA-256, supported relocations resolved, including a Thumb call only when its PLT symbol matches or reachable original calls prove one defined ARM interworking veneer, a GOT-relative pool word only when its imported symbol matches or names a GLOBAL default-visibility function the unit defines, as the one export of that name, binding, size and mode held by one original GOT slot, a BASE_PREL anchor resolved from the original GOT base with its own PC addend, a local .rodata string or table only when its bytes match the object at the resolved address, an ARM B/BL/BLX only in the same mode as its target (BLX to Thumb) when it lands inside the function, names an original definition or the ARM PLT stub of an import, or names a same-object GLOBAL function whose own resolved bytes equal its one export, a writable data object the unit defines only as the one equal-size export of its name (GLOBAL default visibility) or, when LOCAL or hidden, as the one unexported, non-padding original .data/.bss slot that fits it and no other object of the run, a same-.text GLOBAL or WEAK call (whole-module libgcc objects) only to the one export of its name, size, mode and binding, __exidx_start/__exidx_end as the original .ARM.exidx bounds, an ARM BL to Thumb code only through the gold ARM-to-Thumb stub that the original BL at that place enters, a zero-size assembly entry point over its extent to the next function symbol, and a fall-through entry point only when its whole declared range matches; no masked exact claims or complete relink.',
    ...summary,
    trivialExactFunctionCount: trivial.length,
    trivialExactBytes: trivial.reduce((sum, row) => sum + row.targetSize, 0),
    sources,
    functions: results
  })
  const lines = [
    '# Matching scoreboard',
    '',
    `Regenerate: \`pnpm decomp:score\` (\`--rebuild\` bypasses object cache).`,
    '',
    `Exact: ${exact.length}/${results.length} functions (${summary.functionPercent.toFixed(4)}%); ${matchedBytes}/${catalogBytes} bytes (${summary.bytePercent.toFixed(4)}%).`,
    '',
    `Near: ${summary.nearFunctionCount}; unsupported: ${summary.unsupportedFunctionCount}; no candidate: ${summary.noCandidateFunctionCount}.`,
    '',
    `${trivial.length} exact slices are at most four bytes (empty/constant bodies); ${exact.length - trivial.length} are larger. Trivial slices count toward catalogue coverage, not compiler identification.`,
    '',
    'Exact requires complete size, ARM/Thumb mode and SHA-256 after supported relocation resolution. No bytes are masked. A Thumb BL/BLX to an external symbol is resolved to the original PLT veneer when .rel.plt names that same symbol; a different symbol remains a different branch. A defined ARM call requires one verified interworking veneer entered by an original reachable BL; displaced calls still compare at their candidate offsets. A GOT-relative literal is resolved to the original slot when .rel.dyn has one R_ARM_GLOB_DAT for that undefined symbol; a different imported symbol remains a different slot. A GOT word naming a GLOBAL default-visibility function defined in another section of the unit resolves like an extern of it: the one export of that name, binding, size and mode, then the one original GOT slot holding that address; LOCAL, WEAK, hidden, zero-size, non-executable or duplicate definitions, a size or mode that differs from the export, a name with more than one original definition, and ABS32/REL32 words fail closed. R_ARM_BASE_PREL for _GLOBAL_OFFSET_TABLE_ resolves from DT_PLTGOT and preserves the candidate PC addend; R_ARM_GOT_BREL resolves the named slot relative to that base. A local .rodata string or table is accepted only when the bytes at the resolved address match that object; a different string or table remains a different pool word. A word pointing elsewhere differs. An ARM B/BL (R_ARM_JUMP24/R_ARM_CALL) resolves only to ARM code, and a BLX only to Thumb code: inside the function, to the original definition or ARM PLT stub of an import, or to a same-object GLOBAL function whose own resolved bytes equal its one export. A GLOBAL default-visibility .data/.bss/COMMON object defined in the unit resolves like an extern of it, only to the one original export of that name with equal size, storage kind and alignment. A LOCAL or hidden object (or a hidden undefined name retail does not export) resolves through REL32 or GOTOFF32 only to the one original .data/.bss range that no export covers, is not alignment padding, fits its exact size, alignment and (for .data) unrelocated initializer, and fits no other such object of the run; the original word of the scored function is never consulted. A GLOBAL or WEAK function called inside its own .text (libgcc is built without -ffunction-sections) resolves to the one export of that name, size, mode and binding; __exidx_start/__exidx_end resolve to the original .ARM.exidx bounds; an ARM BL (R_ARM_CALL) to Thumb code resolves only through the gold ARM-to-Thumb stub that the original BL at the same place enters, with the exact stub pattern and callee; a static caller proves a defined ARM veneer only inside an extent no export overlaps; a zero-size assembly entry point (no .size) extends to the next function symbol or section end. An entry point that falls through into the next catalog function is exact only when the candidate declares the same size and that whole declared range matches; the row reports its body slice. Unknown relocations, unresolved imports and other overlaps fail closed. Near counts every differing byte, including missing or extra bytes. Prototypes and complete relinking remain unproved.',
    '',
    'Toolchain/flags are pinned in `decomp/config.json`, copied under `out/decomp/toolchain` and checked on every run. Per-function raw bytes, relocation and compilation receipts live in `out/decomp/cache/`. GCC 4.8 is identified; the original NDK revision and all flags are not uniquely identified.',
    '',
    '| Matching source | Candidates | Exact functions | Exact bytes |',
    '| --- | ---: | ---: | ---: |',
    ...sources.map(
      (row) =>
        `| [${row.source}](../../${row.source}) | ${row.candidates} | ${row.exactFunctions} | ${row.exactBytes} |`
    ),
    '',
    '| Function | ELF address | Bytes | Candidate | Status |',
    '| --- | --- | ---: | --- | --- |',
    ...results.map(
      (row) =>
        `| ${row.name} | ${row.address} | ${row.targetSize} | ${row.source ? `[${row.source}](../../${row.source})` : '—'} | ${row.status === 'near' ? `near: ${row.differingBytes} bytes differ (${row.candidateSize} compiled)` : row.status === 'unsupported' ? `unsupported: ${row.error}` : row.status} |`
    ),
    ''
  ]
  writeFileSync(scoreboardPath, lines.join('\n'))
  console.log(JSON.stringify(summary, null, 2))
}

if (process.argv[1] && resolve(process.argv[1]) === fileURLToPath(import.meta.url)) {
  const args = process.argv.slice(2)
  const options: { config?: string; output?: string } = {}
  let root = resolve(import.meta.dirname, '../..')
  for (let index = 0; index < args.length; index++) {
    const arg = args[index]
    if ((arg === '--config' || arg === '--output') && args[index + 1]?.startsWith('-') === false) {
      options[arg === '--config' ? 'config' : 'output'] = args[++index]
    } else if (arg === '--root' && args[index + 1]?.startsWith('-') === false) {
      root = resolve(args[++index])
    } else if (arg !== '--rebuild') {
      console.error(
        'Usage: pnpm decomp:score [--rebuild] [--config path] [--output directory] [--root directory]'
      )
      process.exit(1)
    }
  }
  score(root, args.includes('--rebuild'), options)
}
