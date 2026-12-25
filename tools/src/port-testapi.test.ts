/*
 * node:test checks for the test API helpers in tools/src/port-build.ts: JSON line
 * parsing, the scoped game-process command, replay row keys and the testapi-demo acceptance rules. No
 * compiler, program or APK is run.
 */
import assert from 'node:assert/strict'
import { test } from 'node:test'
import {
  checkTestapiDemo,
  parseTestapi,
  replayRowKey,
  scopedCommand,
  type TestapiEvent
} from './port-build.js'

void test('parseTestapi keeps JSON lines with an ev field and skips the rest', () => {
  const stdout = [
    'shot out/x/a.png tick 3 adler32 0000abcd',
    '{"ev":"state","tick":3,"map":500,"fb":"0000abcd"}',
    '{not json',
    '{"tick":4}',
    'log tick 4: hello',
    '{"ev":"exit","code":0}'
  ].join('\n')
  assert.deepEqual(
    parseTestapi(stdout).map((e) => e.ev),
    ['state', 'exit']
  )
  assert.equal(parseTestapi(stdout)[0].map, 500)
})

void test('scopedCommand caps memory, lowers priority and adds a kill timeout', () => {
  const [cmd, args] = scopedCommand('/p/chroisen2-port', ['--testapi'], 300, true)
  assert.equal(cmd, 'systemd-run')
  assert.deepEqual(args.slice(0, 5), ['--user', '--scope', '-q', '-p', 'MemoryMax=2G'])
  assert.deepEqual(args.slice(-4), ['KILL', '300', '/p/chroisen2-port', '--testapi'])
  assert.ok(args.includes('nice') && args.includes('19'))
  const [plain, plainArgs] = scopedCommand('/p/chroisen2-port', [], 10, false)
  assert.equal(plain, 'nice')
  assert.deepEqual(plainArgs, ['-n', '19', 'timeout', '-s', 'KILL', '10', '/p/chroisen2-port'])
})

void test('replayRowKey ignores the output folder but keeps value and tick', () => {
  assert.equal(
    replayRowKey({ kind: 'shot', name: '20-reload-menu', value: '0a0b0c0d', tick: 302 }),
    'shot 20-reload-menu 0a0b0c0d 302'
  )
})

function demoEvents(): TestapiEvent[] {
  return [
    { ev: 'state', map: 500 },
    { ev: 'ok', cmd: 'warp' },
    { ev: 'wait', ok: true },
    { ev: 'ok', cmd: 'snapshot', tick: 887 },
    { ev: 'restore', tick: 887 },
    { ev: 'wait', ok: true },
    {
      ev: 'state',
      map: 505,
      mainQuest: 5,
      gold: 12345,
      level: 10,
      quests: [{ id: 0 }, { id: 3 }],
      completed: [3]
    },
    { ev: 'exit', code: 0 }
  ]
}

void test('checkTestapiDemo passes a complete demo and names each broken rule', () => {
  assert.deepEqual(checkTestapiDemo(demoEvents(), 0), [])
  const broken = demoEvents()
  broken[2] = { ev: 'wait', ok: false }
  broken[4] = { ev: 'restore', tick: 937 }
  broken.splice(1, 0, { ev: 'err', cmd: 'give', msg: 'bag full' })
  const failures = checkTestapiDemo(broken, 3)
  assert.ok(failures.some((f) => f.startsWith('command errors')))
  assert.ok(failures.some((f) => f.startsWith('wait-until')))
  assert.ok(failures.includes('restore did not resume at the snapshot tick'))
  assert.ok(failures.some((f) => f.startsWith('exit 3')))
  const noQuest = demoEvents()
  noQuest[6] = { ...noQuest[6], gold: 1, completed: [] }
  assert.deepEqual(checkTestapiDemo(noQuest, 0), [
    'final gold 1, want 12345',
    'quest 3 not completed'
  ])
})
