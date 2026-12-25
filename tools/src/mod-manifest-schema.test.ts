import assert from 'node:assert/strict'
import fs, { mkdirSync, mkdtempSync, readFileSync, rmSync, writeFileSync } from 'node:fs'
import { stripTypeScriptTypes, syncBuiltinESMExports } from 'node:module'
import { tmpdir } from 'node:os'
import { join } from 'node:path'
import { test, type TestContext } from 'node:test'
import { defaultValue, parseModManifestSources } from './mod-manifest-schema.js'

function entry(id = 'example', extra = ''): { id: string; text: string } {
  return {
    id,
    text: `id = ${id}\nname = Example\ndescription = Example behavior.\nversion = 1\nauthor = test\nadapter = 2\ndefault = off\n${extra}`
  }
}

function temporaryRoot(t: TestContext): string {
  const root = mkdtempSync(join(tmpdir(), 'c2r-manifest-schema-'))
  t.after(() => rmSync(root, { recursive: true, force: true }))
  return root
}

void test('supplied text imports and parses from an empty cwd with filesystem operations failing', async (t) => {
  const root = temporaryRoot(t)
  const source = readFileSync(new URL('./mod-manifest-schema.ts', import.meta.url), 'utf8')
  // Strip types before installing spies so the TS loader itself needs no filesystem access.
  const javascript = stripTypeScriptTypes(source)
  assert.doesNotMatch(source, /^\s*import\b/m)
  const cwd = process.cwd()
  const attempts: string[] = []
  const fail =
    (name: string): (() => never) =>
    () => {
      attempts.push(name)
      throw new Error(`Unexpected filesystem operation: ${name}`)
    }
  process.chdir(root)
  try {
    for (const name of [
      'accessSync',
      'existsSync',
      'lstatSync',
      'statSync',
      'realpathSync',
      'readFileSync',
      'readdirSync',
      'openSync',
      'readSync',
      'writeSync',
      'writeFileSync',
      'appendFileSync',
      'mkdirSync',
      'mkdtempSync',
      'rmSync',
      'unlinkSync',
      'renameSync',
      'copyFileSync',
      'readFile',
      'readdir',
      'open',
      'writeFile',
      'createReadStream',
      'createWriteStream'
    ] as const)
      t.mock.method(fs, name, fail(name))
    for (const name of [
      'access',
      'lstat',
      'stat',
      'realpath',
      'readFile',
      'readdir',
      'open',
      'writeFile',
      'appendFile',
      'mkdir',
      'mkdtemp',
      'rm',
      'unlink',
      'rename',
      'copyFile'
    ] as const)
      t.mock.method(fs.promises, name, fail(`promises.${name}`))
    syncBuiltinESMExports()
    const imported: unknown = await import(`data:text/javascript,${encodeURIComponent(javascript)}`)
    assert.ok(typeof imported === 'object' && imported !== null)
    assert.ok('parseModManifestSources' in imported)
    assert.equal(typeof imported.parseModManifestSources, 'function')
    const parse = imported.parseModManifestSources as typeof parseModManifestSources
    assert.deepEqual(parse([entry()]), parseModManifestSources([entry()]))
    assert.deepEqual(parse([]), [])
    assert.deepEqual(attempts, [])
  } finally {
    t.mock.restoreAll()
    syncBuiltinESMExports()
    process.chdir(cwd)
  }
})

void test('quoted fields, comments, setting metadata and named defaults retain their original forms', () => {
  const input = entry(
    'example',
    [
      'default_android = on',
      'default_ios = off',
      'default_web = on',
      'default_desktop = off',
      'symbol = EXAMPLE',
      'native_builtin = mod.c',
      'setting = enabled toggle on "Enabled #1" "A # description" legacy=old_enabled symbol=ENABLED # trailing',
      'setting = rate choice fast "Attack rate" "slow|normal|fast" "Speed prose" binding=turbo_rate',
      'setting = size slider 100 "Size" min=50 max=200 step=5 unit=%',
      'setting = review action - "Review" binding=quest_recovery',
      ''
    ].join('\n')
  )
  input.text = input.text
    .replace('name = Example', 'name = "Quoted # name" # discarded')
    .replaceAll('\n', '\r\n')
  const [mod] = parseModManifestSources([input])
  assert.equal(mod.fields.name, '"Quoted # name"')
  assert.deepEqual(
    Object.fromEntries(Object.entries(mod.fields).filter(([key]) => key.startsWith('default'))),
    {
      default: 'off',
      default_android: 'on',
      default_ios: 'off',
      default_web: 'on',
      default_desktop: 'off'
    }
  )
  assert.deepEqual(mod.settings[0], {
    name: 'enabled',
    kind: 'toggle',
    value: 'on',
    label: 'Enabled #1',
    description: 'A # description',
    labels: [],
    options: { legacy: 'old_enabled', symbol: 'ENABLED' }
  })
  assert.deepEqual(mod.settings[1].labels, ['slow', 'normal', 'fast'])
  assert.equal(mod.settings[1].description, 'Speed prose')
  assert.deepEqual(mod.settings.map(defaultValue), [1, 2, 100, 0])
})

void test('input entries remain untouched while order, locale ties and dependency graphs are validated', () => {
  const entries = [
    entry('zeta', 'requires = beta, alpha\n'),
    entry('beta', 'order = 1\nrequires = alpha\n'),
    entry('alpha', 'order = 1\n')
  ]
  const before = structuredClone(entries)
  for (const item of entries) Object.freeze(item)
  Object.freeze(entries)
  const mods = parseModManifestSources(entries)
  assert.deepEqual(entries, before)
  assert.deepEqual(
    mods.map((mod) => mod.id),
    ['alpha', 'beta', 'zeta']
  )
  assert.equal(mods[2].fields.order, undefined)
  assert.equal(mods[2].fields.default_android, undefined)
  mods[0].fields.name = 'Changed result'
  assert.deepEqual(entries, before)
  assert.deepEqual(parseModManifestSources([]), [])
})

void test('duplicate supplied ids reject explicitly', () => {
  assert.throws(() => parseModManifestSources([entry(), entry()]), {
    message: 'example: duplicate supplied id'
  })
})

void test('line and token failures preserve exact messages', () => {
  const cases: [string, string][] = [
    ['not a field', 'example: invalid manifest line not a field'],
    ['name = Again', 'example: duplicate name'],
    ['constructor = value', 'example: duplicate constructor'],
    ['setting = size bogus 1 "Size"', 'example: invalid setting size bogus 1 "Size"'],
    ['setting = size toggle on ""', 'example: invalid setting size toggle on ""'],
    ['setting = Bad toggle on "Bad"', 'example: invalid or duplicate setting Bad'],
    [
      'setting = size toggle on "Size"\nsetting = size toggle off "Other"',
      'example: invalid or duplicate setting size'
    ],
    ['unknown = on', 'example: unknown field unknown'],
    ['setting = size toggle on "Size" mystery=x', 'example: unknown setting option mystery']
  ]
  for (const [extra, message] of cases)
    assert.throws(() => parseModManifestSources([entry('example', extra)]), { message })
})

void test('required fields, ids, adapters, paths and module defaults preserve rejection behavior', () => {
  for (const key of ['name', 'description', 'version', 'author', 'adapter', 'default']) {
    const input = entry()
    input.text = input.text.replace(new RegExp(`^${key} = .*\\n`, 'm'), '')
    assert.throws(() => parseModManifestSources([input]), { message: `example: missing ${key}` })
  }
  for (const input of [
    { ...entry(), id: 'other' },
    entry('Upper'),
    { ...entry(), text: entry().text.replace('id = example', 'id =') }
  ])
    assert.throws(() => parseModManifestSources([input]), { message: `${input.id}: invalid id` })
  const replacements: [string, string, string][] = [
    ['adapter = 2', 'adapter = 3', 'invalid adapter'],
    ['default = off', 'default = yes', 'invalid default']
  ]
  for (const [from, to, error] of replacements)
    assert.throws(
      () => parseModManifestSources([{ ...entry(), text: entry().text.replace(from, to) }]),
      { message: `example: ${error}` }
    )
  for (const [extra, error] of [
    ['default_android = yes', 'invalid default_android'],
    ['default_ios = yes', 'invalid default_ios'],
    ['default_web = yes', 'invalid default_web'],
    ['default_desktop = yes', 'invalid default_desktop'],
    ['order = -1', 'invalid order'],
    ['order = 1.5', 'invalid order'],
    ['order = nope', 'invalid order'],
    ['native_builtin = other.c', 'native_builtin must be mod.c'],
    ['script = ../main.lua', 'invalid script path'],
    ['network = optional', 'invalid network capability']
  ])
    assert.throws(() => parseModManifestSources([entry('example', extra)]), {
      message: `example: ${error}`
    })
})

void test('setting defaults and slider boundaries retain their rejection behavior', () => {
  for (const [setting, message] of [
    ['x toggle yes "X"', 'example: invalid toggle default'],
    ['x action on "X" binding=controller', 'example: invalid action default'],
    ['x choice unknown "X" a|b', 'Invalid default: x'],
    ['x choice -1 "X" a|b', 'Invalid default: x'],
    ['x choice 0.5 "X" a|b', 'Invalid default: x'],
    ['x choice 2 "X" a|b', 'example: invalid choice default'],
    ['x choice 0 "X"', 'example: invalid choice default'],
    ...[
      '101 "X" min=50 max=200 step=5',
      '0 "X" min=-1 max=10 step=1',
      '0 "X" min=0 max=2147483648 step=1',
      '0 "X" min=10 max=0 step=1',
      '0 "X" min=0 max=10 step=0',
      '0 "X" min=0.5 max=10 step=1',
      '11 "X" min=0 max=10 step=1',
      '0 "X" min=1 max=10 step=1',
      '0 "X"'
    ].map((tail) => [`x slider ${tail}`, 'example: invalid slider range or default'])
  ])
    assert.throws(() => parseModManifestSources([entry('example', `setting = ${setting}`)]), {
      message
    })
})

void test('legacy keys and explicit C symbols keep collection-wide collision checks', () => {
  for (const [extra, message] of [
    ['setting = x toggle off "X" legacy=Bad', 'example: invalid legacy key'],
    ['symbol = lowercase', 'example: invalid or duplicate C symbol lowercase'],
    [
      'symbol = SAME\nsetting = x toggle off "X" symbol=SAME',
      'example: invalid or duplicate C symbol SAME'
    ],
    ['setting = x toggle off "X" symbol=bad', 'example: invalid or duplicate C symbol bad']
  ])
    assert.throws(() => parseModManifestSources([entry('example', extra)]), { message })
  assert.throws(
    () =>
      parseModManifestSources([
        entry('alpha', 'setting = x toggle off "X" legacy=shared'),
        entry('beta', 'setting = y toggle off "Y" legacy=shared')
      ]),
    { message: 'beta: duplicate profile key shared' }
  )
  assert.throws(
    () =>
      parseModManifestSources([entry('alpha', 'symbol = SAME'), entry('beta', 'symbol = SAME')]),
    { message: 'beta: invalid or duplicate C symbol SAME' }
  )
})

void test('missing dependencies and self or multi-module cycles preserve exact messages', () => {
  assert.throws(() => parseModManifestSources([entry('example', 'requires = missing')]), {
    message: 'missing: unknown built-in dependency'
  })
  assert.throws(() => parseModManifestSources([entry('example', 'requires = example')]), {
    message: 'example: dependency cycle'
  })
  assert.throws(
    () =>
      parseModManifestSources([
        entry('alpha', 'requires = beta'),
        entry('beta', 'requires = alpha')
      ]),
    { message: 'alpha: dependency cycle' }
  )
})

void test('existing permissive token, option and number quirks remain accepted', () => {
  const [mod] = parseModManifestSources([
    entry(
      'example',
      [
        'order = 0x10',
        'script = main.lua',
        'native_builtin = mod.c',
        'network =',
        'setting = x choice 0x1 "X" a|b "first prose" "ignored prose" binding=first binding=last legacy=',
        'setting = y slider 0 "Y" min= max=10 step=1',
        'setting = z toggle off "Z" symbol=',
        'setting = review action - "Review" binding=unknown'
      ].join('\n')
    )
  ])
  assert.equal(mod.fields.order, '0x10')
  assert.equal(mod.fields.network, '')
  assert.equal(mod.settings[0].options.binding, 'last')
  assert.equal(mod.settings[0].description, 'first prose')
  assert.equal(mod.settings[0].options.legacy, '')
  assert.deepEqual(mod.settings.map(defaultValue), [1, 0, 0, 0])
  assert.equal(mod.settings[3].options.binding, 'unknown')
})

void test('reader preserves an earlier parse error before a later missing manifest', async (t) => {
  const root = temporaryRoot(t)
  for (const id of ['alpha', 'beta']) mkdirSync(join(root, 'mods/builtin', id), { recursive: true })
  writeFileSync(join(root, 'mods/builtin/alpha/mod.txt'), 'invalid line\n')
  const { readModManifests } = await import('./mod-manifests.js')
  assert.throws(() => readModManifests(root), {
    message: 'alpha: invalid manifest line invalid line'
  })
})

