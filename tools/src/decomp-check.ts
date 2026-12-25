/*
 * `pnpm decomp:check [--status FILE] [--expected FILE] [--relink FILE]` reads the scorer's
 * fresh result and the relink comparison and checks them against the committed
 * expectation (decomp/status.json):
 *
 *   - every catalog function is byte-exact (size, ARM/Thumb mode and SHA-256 after
 *     supported relocations), and each one's resolved SHA-256 equals the expectation;
 *   - the relinked, stripped library is byte-identical to the original (same SHA-256).
 *
 * It only reads results. `pnpm decomp:verify` runs the scorer and the relink first.
 */
import { existsSync, readFileSync } from 'node:fs'
import { resolve } from 'node:path'
import { fileURLToPath } from 'node:url'

interface ScoreRow {
  name: string
  address: string
  status: string
  targetHash: string
  resolvedHash?: string
}
interface ExpectedRow {
  name: string
  address: string
  status: string
  targetSha256: string
  resolvedSha256?: string
}
export interface CheckResult {
  exact: number
  functions: number
  exactBytes: number
  catalogBytes: number
  relinkIdentical: boolean
  failures: string[]
}

/** Compare one scorer result and relink comparison with the expectation. */
export function checkDecomp(
  score: {
    targetHash: string
    exactFunctionCount: number
    matchedBytes: number
    catalogFunctionCount: number
    catalogBytes: number
    functions: ScoreRow[]
  },
  expected: { librarySha256: string; functions: ExpectedRow[] },
  relink: {
    retailSha256: string
    stripped?: { run?: boolean; identical?: boolean; sha256?: string }
  }
): CheckResult {
  const failures: string[] = []
  if (score.targetHash !== expected.librarySha256)
    failures.push('scored a different original library')
  const want = new Map(expected.functions.map((row) => [row.address, row]))
  if (score.functions.length !== expected.functions.length)
    failures.push(
      `${String(score.functions.length)} functions scored, ${String(expected.functions.length)} expected`
    )
  for (const row of score.functions) {
    const expect = want.get(row.address)
    if (!expect) failures.push(`${row.name} (${row.address}) is not in the expectation`)
    else if (row.status !== 'exact') failures.push(`${row.name} (${row.address}) is ${row.status}`)
    else if (row.targetHash !== expect.targetSha256 || row.resolvedHash !== expect.resolvedSha256)
      failures.push(`${row.name} (${row.address}) resolved to a different SHA-256`)
  }
  if (score.exactFunctionCount !== score.catalogFunctionCount)
    failures.push(
      `${String(score.exactFunctionCount)}/${String(score.catalogFunctionCount)} functions exact`
    )
  const stripped = relink.stripped
  const relinkIdentical =
    stripped?.run === true && stripped.identical === true && stripped.sha256 === relink.retailSha256
  if (!relinkIdentical)
    failures.push('relinked stripped library is not byte-identical to the original')
  if (relink.retailSha256 !== expected.librarySha256)
    failures.push('relink compared a different original library')
  return {
    exact: score.exactFunctionCount,
    functions: score.catalogFunctionCount,
    exactBytes: score.matchedBytes,
    catalogBytes: score.catalogBytes,
    relinkIdentical,
    failures
  }
}

if (process.argv[1] && resolve(process.argv[1]) === fileURLToPath(import.meta.url)) {
  const args = process.argv.slice(2)
  const option = (flag: string, fallback: string): string => {
    const at = args.indexOf(flag)
    return at >= 0 && args[at + 1] ? args[at + 1] : fallback
  }
  const read = (path: string): never => {
    if (!existsSync(path)) {
      console.error(`${path} is missing: run pnpm decomp:verify, it makes both reports first`)
      process.exit(1)
    }
    return JSON.parse(readFileSync(resolve(path), 'utf8')) as never
  }
  const result = checkDecomp(
    read(option('--status', 'out/decomp/status.json')),
    read(option('--expected', 'decomp/status.json')),
    read(option('--relink', 'out/relink/comparison.json'))
  )
  console.log(
    `bytes exact: ${String(result.exact)}/${String(result.functions)} functions, ` +
      `${String(result.exactBytes)}/${String(result.catalogBytes)} bytes`
  )
  console.log(
    `relinked library byte-identical to the original: ${result.relinkIdentical ? 'yes' : 'no'}`
  )
  for (const failure of result.failures.slice(0, 50)) console.log(`FAIL ${failure}`)
  console.log(result.failures.length ? `FAIL (${String(result.failures.length)})` : 'PASS')
  if (result.failures.length) process.exitCode = 1
}
