import assert from 'node:assert/strict'
import { readFileSync } from 'node:fs'
import test from 'node:test'

const source = readFileSync(new URL('./mod.c', import.meta.url), 'utf8')
const manifest = readFileSync(new URL('./mod.txt', import.meta.url), 'utf8')
const header = readFileSync(
  new URL('../../api/chroisen2r_quest_recovery.h', import.meta.url),
  'utf8'
)
const fields = ['main_progress', 'type', 'kind', 'id', 'required', 'goal'] as const

await test('package is optional adapter 2 with an explicit review action', () => {
  for (const row of ['id = quest_recovery', 'adapter = 2', 'default = off', 'version = 1'])
    assert.ok(manifest.split('\n').includes(row))
  assert.match(manifest, /^setting = review action - .* binding=quest_recovery$/m)
  assert.doesNotMatch(manifest, /default_\w+\s*=\s*on/)
})

await test('the only rule has exact vetted values and every snapshot field is compared', () => {
  const expected = [70, 5, 33, 149, 1, 1]
  assert.equal((source.match(/static const C2rQuestRecoveryRule /g) ?? []).length, 1)
  for (const [index, field] of fields.entries()) {
    assert.match(source, new RegExp(`\\.${field} = ${expected[index]}[,\\n]`))
    assert.ok(source.includes(`snapshot->${field} != vetted_rule.${field}`))
  }
  assert.match(source, /\.quantity = 1\s/)
  assert.match(source, /\.key = "ralph-helmet-main70"/)
  assert.match(source, /\.label = "Ralph's Helmet"/)
  assert.doesNotMatch(source, /\b(?:69|71|26)\b/)
  assert.equal((source.match(/event->available = 1;/g) ?? []).length, 1)
})

await test('query guards versions and enablement and clears readable refusal output', () => {
  assert.match(source, /!event \|\| event->size != sizeof\(\*event\)/)
  assert.match(source, /event->version != C2R_QUEST_RECOVERY_VERSION/)
  assert.match(source, /snapshot->size != sizeof\(\*snapshot\)/)
  assert.match(source, /snapshot->version != C2R_QUEST_RECOVERY_VERSION/)
  assert.match(source, /event->phase != C2R_QUEST_RECOVERY_QUERY/)
  assert.match(source, /!api.c2r_enabled\(api.mod_id\)/)
  assert.ok(source.indexOf('event->available = 0;') < source.indexOf('event->version !='))
  assert.ok(
    source.indexOf('event->rule = (C2rQuestRecoveryRule){0};') < source.indexOf('event->version !=')
  )
  assert.match(source, /api.c2r_on\(C2R_QUEST_RECOVERY_EVENT, query, NULL\)/)
})

await test('public POD and policy have no mutation or replay capability', () => {
  assert.match(header, /#define C2R_QUEST_RECOVERY_VERSION 1u/)
  assert.match(header, /#define C2R_QUEST_RECOVERY_EVENT "quest_recovery"/)
  assert.match(header, /char key\[96\];/)
  assert.match(header, /char label\[160\];/)
  assert.match(header, /uint32_t available;/)
  assert.doesNotMatch(header, /\(\*|void\s*\*|char\s*\*/)
  const calls = [...source.matchAll(/api\.(\w+)\(/g)].map((match) => match[1])
  assert.deepEqual(calls.sort(), ['c2r_enabled', 'c2r_on'])
  assert.doesNotMatch(source, /\b(?:fopen|open|write|system|socket|fetch|EV071|c2r_data_once)\s*\(/)
  assert.match(
    readFileSync(new URL('../../api/chroisen2r_mod.h', import.meta.url), 'utf8'),
    /#include "chroisen2r_quest_recovery.h"/
  )
})
