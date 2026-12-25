import assert from 'node:assert/strict'
import { readFileSync } from 'node:fs'
import { fileURLToPath } from 'node:url'
import { readModManifests } from '../../../tools/src/mod-manifests.js'

const source = readFileSync(fileURLToPath(new URL('./mod.c', import.meta.url)), 'utf8')
const metadata = readFileSync(fileURLToPath(new URL('./mod.txt', import.meta.url)), 'utf8')
const manifest = readModManifests(fileURLToPath(new URL('../../../', import.meta.url))).find(
  (mod) => mod.id === 'game_speed'
)
assert.ok(manifest)
assert.equal(manifest.settings[0].name, 'percent')
assert.match(metadata, /^default = off$/m)
assert.match(metadata, /setting = percent slider 100 "Speed" min=100 max=200 step=1 unit=%/)
assert.match(source, /api\.c2r_filter_int\("game_tick_period_ms", tick_period, NULL\)/)
assert.match(source, /api\.c2r_on\("setting", setting, NULL\)/)
assert.match(source, /api\.c2r_store_setting\(api.mod_id, "percent", event->value,/)
assert.doesNotMatch(source, /fopen|options\[|actors|c2r_import_setting|timer_interval\s*=/)

// Execute only this bounded C arithmetic callback as JS, with explicit casts mapped.
// This checks source policy, not C compilation, ABI dispatch or native scheduling.
const body = source.match(/static int tick_period\([^]*?\) \{([^]*?)\n\}/)?.[1]
assert.ok(body)
const translated = body
  .replace('(void)user;', '')
  .replaceAll('api.c2r_enabled(api.mod_id)', 'enabled')
  .replaceAll('api.c2r_setting(api.mod_id, "percent")', 'settingPercent')
  .replaceAll('(uint32_t)extra[2] + (uint32_t)extra[3]', '((extra[2] + extra[3]) >>> 0)')
  .replaceAll('(uint32_t)value', '(value >>> 0)')
  .replaceAll('unsigned percent =', 'const percent =')
  .replaceAll('uint64_t scaled =', 'const scaled =')
  .replaceAll('(uint64_t)value', 'value')
  .replaceAll('percent / 2', 'Math.floor(percent / 2)')
  .replaceAll('(int)scaled', 'Math.floor(scaled)')
assert.doesNotMatch(translated, /uint|\(int\)|\(void\)/)
const filter = new Function('value', 'extra', 'count', 'enabled', 'settingPercent', translated) as (
  value: number,
  extra: number[] | null,
  count: number,
  enabled: boolean,
  percent: number
) => number
let cases = 0
function check(
  value: number,
  extra: number[] | null,
  count: number,
  enabled: boolean,
  percent: number,
  expected: number
) {
  assert.equal(filter(value, extra, count, enabled, percent), expected)
  cases++
}
for (let speed = 0; speed <= 6; speed++) {
  const base = 100 - 15 * speed
  for (const delay of [-base + 1, 0, 1, 30, 10000, 2147483647 - base]) {
    const native = base + delay
    const args = [2, speed, base, delay, 1, 1]
    for (let percent = 100; percent <= 200; percent++) {
      check(native, args, 6, false, percent, native)
      check(
        native,
        args,
        6,
        true,
        percent,
        Math.max(1, Math.floor((native * 100 + Math.floor(percent / 2)) / percent))
      )
    }
    for (const percent of [0, 99, 201, 400]) check(native, args, 6, true, percent, native)
    for (const [index, value] of [
      [0, 0],
      [0, 3],
      [0, 7],
      [0, 16],
      [1, -1],
      [1, 7],
      [2, base + 1],
      [3, delay + 1],
      [4, 0],
      [4, 2],
      [5, 0]
    ]) {
      const invalid = [...args]
      invalid[index] = value
      check(native, invalid, 6, true, 200, native)
    }
    check(native, null, 6, true, 200, native)
    check(native, args, 5, true, 200, native)
  }
}
check(0, [2, 6, 10, -10, 1, 1], 6, true, 200, 0)
check(-1, [2, 6, 10, -11, 1, 1], 6, true, 200, -1)
console.log(`PASS ${cases} source-policy cases; no native/compiler/runtime validation`)
