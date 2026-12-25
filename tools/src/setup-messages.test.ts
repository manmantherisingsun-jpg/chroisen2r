/*
 * The score and relink commands run before the setup must say in one line what is
 * missing and which command brings it, and exit non-zero without a Node stack trace.
 * Each case runs the command itself on an empty temporary root; no game file is read.
 */
import assert from 'node:assert/strict'
import { spawnSync } from 'node:child_process'
import { mkdirSync, mkdtempSync, rmSync, writeFileSync } from 'node:fs'
import { tmpdir } from 'node:os'
import { join } from 'node:path'
import { test } from 'node:test'

const config = {
  compiler: { seed: 'vendor/compiler', directory: 'out/toolchain', tools: [] },
  profile: { args: [] },
  units: []
}

function command(tool: string, root: string): { status: number | null; output: string } {
  const result = spawnSync(
    process.execPath,
    ['--import', 'tsx', join(import.meta.dirname, tool), '--root', root, '--config', 'config.json'],
    { cwd: join(import.meta.dirname, '..'), encoding: 'utf8', timeout: 60_000 }
  )
  return { status: result.status, output: result.stdout + result.stderr }
}

function plainFailure(run: { status: number | null; output: string }, message: RegExp): void {
  assert.equal(run.status, 1, run.output)
  assert.match(run.output, message)
  assert.doesNotMatch(run.output, /^\s+at .*\(?.*:\d+:\d+\)?$/m, 'a stack trace was printed')
  assert.doesNotMatch(run.output, /node:internal|Node\.js v\d/)
  assert.ok(run.output.trim().split('\n').length <= 2, run.output)
}

void test('score and relink before the setup name the missing piece and the command', (t) => {
  const root = mkdtempSync(join(tmpdir(), 'c2r-setup-messages-'))
  t.after(() => rmSync(root, { recursive: true, force: true }))
  writeFileSync(join(root, 'config.json'), JSON.stringify(config))

  // Nothing set up: the library out of the APK is asked for first.
  for (const tool of ['match-score.ts', 'relink.ts'])
    plainFailure(
      command(tool, root),
      /libchroisen2native\.so is missing: .*`pnpm decomp:setup --apk FILE`/
    )

  // A library but no unpacked compiler.
  mkdirSync(join(root, 'lib'))
  writeFileSync(join(root, 'lib/libchroisen2native.so'), 'not read')
  for (const tool of ['match-score.ts', 'relink.ts'])
    plainFailure(command(tool, root), /vendor\/compiler is missing: .*`pnpm decomp:setup`/)

  // The compiler archive is unpacked but the scorer has not copied it yet.
  mkdirSync(join(root, 'vendor/compiler'), { recursive: true })
  plainFailure(command('relink.ts', root), /out\/toolchain is missing: run `pnpm \S+:score` first/)
})

void test('score refuses an unknown option in one line', () => {
  const run = spawnSync(
    process.execPath,
    ['--import', 'tsx', join(import.meta.dirname, 'match-score.ts'), '--no-such-option'],
    { cwd: join(import.meta.dirname, '..'), encoding: 'utf8', timeout: 60_000 }
  )
  plainFailure({ status: run.status, output: run.stdout + run.stderr }, /^Usage: pnpm \S+:score /)
})
