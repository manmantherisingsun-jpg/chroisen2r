import assert from 'node:assert/strict'
import { createHash } from 'node:crypto'
import {
  existsSync,
  mkdtempSync,
  readdirSync,
  readFileSync,
  rmSync,
  statSync,
  unlinkSync,
  writeFileSync
} from 'node:fs'
import { tmpdir } from 'node:os'
import { join } from 'node:path'
import { test, type TestContext } from 'node:test'
import { crc32, deflateRawSync } from 'node:zlib'
import {
  ApkImportError,
  defaultDataDir,
  identifyApk,
  importApk,
  readZipDirectory,
  readZipEntry,
  REFERENCE_APKS,
  REQUIRED_ENTRIES,
  verifyImport,
  type ReferenceApk
} from './apk-import.js'

const sha = (bytes: Buffer): string => createHash('sha256').update(bytes).digest('hex')

/** Minimal ZIP writer: stored or deflated entries, optional flag/CRC overrides for negative cases. */
function zip(
  items: { name: string; data: Buffer | string; deflate?: boolean; flags?: number; crc?: number }[]
): Buffer {
  const locals: Buffer[] = []
  const central: Buffer[] = []
  let offset = 0
  for (const item of items) {
    const data = Buffer.from(item.data)
    const body = item.deflate ? deflateRawSync(data) : data
    const name = Buffer.from(item.name)
    const crc = item.crc ?? crc32(data) >>> 0
    const local = Buffer.alloc(30)
    local.writeUInt32LE(0x04034b50, 0)
    local.writeUInt16LE(item.flags ?? 0, 6)
    local.writeUInt16LE(item.deflate ? 8 : 0, 8)
    local.writeUInt32LE(crc, 14)
    local.writeUInt32LE(body.length, 18)
    local.writeUInt32LE(data.length, 22)
    local.writeUInt16LE(name.length, 26)
    const entry = Buffer.alloc(46)
    entry.writeUInt32LE(0x02014b50, 0)
    entry.writeUInt16LE(item.flags ?? 0, 8)
    entry.writeUInt16LE(item.deflate ? 8 : 0, 10)
    entry.writeUInt32LE(crc, 16)
    entry.writeUInt32LE(body.length, 20)
    entry.writeUInt32LE(data.length, 24)
    entry.writeUInt16LE(name.length, 28)
    entry.writeUInt32LE(offset, 42)
    locals.push(local, name, body)
    central.push(entry, name)
    offset += 30 + name.length + body.length
  }
  const directory = Buffer.concat(central)
  const end = Buffer.alloc(22)
  end.writeUInt32LE(0x06054b50, 0)
  end.writeUInt16LE(items.length, 8)
  end.writeUInt16LE(items.length, 10)
  end.writeUInt32LE(directory.length, 12)
  end.writeUInt32LE(offset, 16)
  return Buffer.concat([...locals, directory, end])
}

const LIB = Buffer.from('fake libchroisen2native.so')

function fakeApk(extra: { name: string; data: string }[] = [], lib = LIB): Buffer {
  return zip([
    { name: 'AndroidManifest.xml', data: 'manifest' },
    { name: 'classes.dex', data: 'dex' },
    { name: 'lib/armeabi/libchroisen2native.so', data: lib, deflate: true },
    ...REQUIRED_ENTRIES.map((name) => ({ name, data: `${name} bytes`, deflate: true })),
    { name: 'assets/data/item000.dat', data: 'item table '.repeat(50), deflate: true },
    { name: 'assets/image/', data: '' },
    { name: 'res/raw/sound001.wav', data: 'second sound' },
    { name: 'res/raw/gtm_analytics', data: 'not a game asset' },
    { name: 'res/drawable/icon.png', data: 'png' },
    ...extra
  ])
}

function reference(apk: Buffer, lib = LIB): ReferenceApk[] {
  return [{ version: '9.9.9', sha256: sha(apk), size: apk.length, libSha256: sha(lib) }]
}

function scratch(t: TestContext): string {
  const dir = mkdtempSync(join(tmpdir(), 'c2r-apk-import-'))
  t.after(() => rmSync(dir, { recursive: true, force: true }))
  return dir
}

function setup(
  t: TestContext,
  apk = fakeApk()
): { apk: string; data: string; refs: ReferenceApk[] } {
  const dir = scratch(t)
  writeFileSync(join(dir, 'game.apk'), apk)
  return { apk: join(dir, 'game.apk'), data: join(dir, 'userdata'), refs: reference(apk) }
}

void test('zip reader inflates entries and rejects CRC, size and encryption faults', () => {
  const good = zip([
    { name: 'a.txt', data: 'hello', deflate: true },
    { name: 'b.txt', data: 'stored' }
  ])
  const entries = readZipDirectory(good)
  assert.deepEqual(
    entries.map((e) => [e.name, readZipEntry(good, e).toString()]),
    [
      ['a.txt', 'hello'],
      ['b.txt', 'stored']
    ]
  )
  const badCrc = zip([{ name: 'a.txt', data: 'hello', crc: 1 }])
  assert.throws(() => readZipEntry(badCrc, readZipDirectory(badCrc)[0]), /CRC-32/)
  const encrypted = zip([{ name: 'a.txt', data: 'hello', flags: 1 }])
  assert.throws(() => readZipEntry(encrypted, readZipDirectory(encrypted)[0]), /encrypted/)
  assert.throws(() => readZipDirectory(Buffer.from('not a zip at all, just text')), ApkImportError)
  const truncated = good.subarray(0, good.length - 10)
  assert.throws(() => readZipDirectory(truncated), ApkImportError)
})

void test('identifyApk tells supported, bundle, foreign, repacked and other builds apart', () => {
  const apk = fakeApk()
  const refs = reference(apk)
  const ok = identifyApk(apk, refs)
  assert.ok(ok.ok && ok.reference.version === '9.9.9')
  const check = (bytes: Buffer, reason: string): void => {
    const verdict = identifyApk(bytes, refs)
    assert.ok(!verdict.ok)
    assert.equal(verdict.reason, reason, verdict.message)
  }
  check(Buffer.from('plain text'), 'not-zip')
  check(zip([{ name: 'com.wine.chroisen2.apk', data: apk }]), 'bundle')
  check(zip([{ name: 'classes.dex', data: 'x' }]), 'not-chroisen2')
  check(fakeApk([{ name: 'META-INF/RESIGNED.SF', data: 'x' }]), 'repacked')
  check(fakeApk([], Buffer.from('another build of the library')), 'other-build')
})

void test('import extracts the shared asset set, then is idempotent and self-repairing', (t) => {
  const { apk, data, refs } = setup(t)
  const first = importApk({ apk, dataDir: data, references: refs })
  assert.equal(first.status, 'imported')
  const manifestPath = join(data, 'game', 'manifest.json')
  const manifest = JSON.parse(readFileSync(manifestPath, 'utf8')) as {
    files: { path: string }[]
    game: { version: string }
  }
  assert.deepEqual(
    manifest.files.map((f) => f.path),
    [
      'assets/SeoulNamsanL.ttf',
      'assets/data/item000.dat',
      'assets/image/logo.dat',
      'res/raw/sound000.wav',
      'res/raw/sound001.wav'
    ]
  )
  assert.equal(manifest.game.version, '9.9.9')
  assert.equal(
    readFileSync(join(first.gameDir, 'assets/data/item000.dat'), 'utf8'),
    'item table '.repeat(50)
  )
  assert.ok(!existsSync(join(first.gameDir, 'classes.dex')))
  assert.ok(!existsSync(join(first.gameDir, 'res/raw/gtm_analytics')))
  assert.deepEqual(readdirSync(join(data, 'game')).sort(), ['9.9.9', 'manifest.json'])

  const mtime = statSync(manifestPath).mtimeMs
  const second = importApk({ apk, dataDir: data, references: refs, deep: true })
  assert.equal(second.status, 'unchanged')
  assert.equal(statSync(manifestPath).mtimeMs, mtime)

  // Same-size corruption passes the quick check and is caught by --deep.
  const victim = join(first.gameDir, 'res/raw/sound001.wav')
  writeFileSync(victim, 'SECOND SOUND')
  assert.equal(importApk({ apk, dataDir: data, references: refs }).status, 'unchanged')
  assert.equal(verifyImport(data, { deep: true }).ok, false)
  const deep = importApk({ apk, dataDir: data, references: refs, deep: true })
  assert.equal(deep.status, 'repaired')
  assert.match(deep.problems.join(), /sound001/)
  assert.equal(readFileSync(victim, 'utf8'), 'second sound')

  unlinkSync(join(first.gameDir, 'assets/SeoulNamsanL.ttf'))
  assert.equal(importApk({ apk, dataDir: data, references: refs }).status, 'repaired')
  assert.ok(verifyImport(data, { deep: true }).ok)

  writeFileSync(manifestPath, '{"schema":1}')
  assert.equal(importApk({ apk, dataDir: data, references: refs }).status, 'repaired')
  assert.deepEqual(readdirSync(join(data, 'game')).sort(), ['9.9.9', 'manifest.json'])
})

void test('unsupported APKs and bad entries leave the data folder without an import', (t) => {
  const { apk, data } = setup(t)
  assert.throws(
    () => importApk({ apk, dataDir: data, references: REFERENCE_APKS }),
    (error: unknown) => error instanceof ApkImportError && error.code === 'unsupported-apk'
  )
  assert.ok(!existsSync(join(data, 'game', 'manifest.json')))

  const missing = zip([{ name: 'lib/armeabi/libchroisen2native.so', data: LIB }])
  const m = setup(t, missing)
  assert.throws(
    () => importApk({ apk: m.apk, dataDir: m.data, references: m.refs }),
    (error: unknown) => error instanceof ApkImportError && error.code === 'missing-entry'
  )
  assert.deepEqual(readdirSync(join(m.data, 'game')), [])

  const evil = fakeApk([{ name: 'assets/../../escape.txt', data: 'x' }])
  const e = setup(t, evil)
  assert.throws(
    () => importApk({ apk: e.apk, dataDir: e.data, references: e.refs }),
    (error: unknown) => error instanceof ApkImportError && error.code === 'bad-path'
  )
  assert.deepEqual(readdirSync(join(e.data, 'game')), [])
  assert.ok(!existsSync(join(e.data, 'escape.txt')))
})

void test('the import lock refuses a live importer and takes over a stale one', (t) => {
  const { apk, data, refs } = setup(t)
  importApk({ apk, dataDir: data, references: refs })
  const lock = join(data, 'game', '.import.lock')
  writeFileSync(lock, `${process.pid}\n`)
  assert.throws(
    () => importApk({ apk, dataDir: data, references: refs }),
    (error: unknown) => error instanceof ApkImportError && error.code === 'locked'
  )
  writeFileSync(lock, '2147483646\n')
  assert.equal(importApk({ apk, dataDir: data, references: refs }).status, 'unchanged')
  assert.ok(!existsSync(lock))
})

void test('defaultDataDir follows the per-OS layout', () => {
  const base = { env: {}, home: '/players/p' }
  assert.equal(
    defaultDataDir({ ...base, platform: 'win32', execPath: '/games/C2R/Chroisen2R.exe' }),
    join('/games/C2R', 'userdata')
  )
  assert.equal(
    defaultDataDir({
      ...base,
      platform: 'linux',
      env: { APPIMAGE: '/apps/Chroisen2R.AppImage' },
      execPath: '/tmp/.mount_x/usr/bin/c2r'
    }),
    join('/apps', 'userdata')
  )
  assert.equal(
    defaultDataDir({ ...base, platform: 'darwin', execPath: '/Applications/C2R.app/x' }),
    join('/players/p', 'Library', 'Application Support', 'Chroisen2R')
  )
  assert.equal(
    defaultDataDir({ ...base, platform: 'linux', env: { C2R_USERDATA: '/x' }, execPath: '/y/z' }),
    '/x'
  )
})

const retail = 'inputs/original/chroisen2-1.0.6.apk'
void test('the retail 1.0.6 APK is recognised when present', { skip: !existsSync(retail) }, () => {
  const verdict = identifyApk(readFileSync(retail))
  assert.ok(verdict.ok, verdict.ok ? '' : verdict.message)
  assert.equal(verdict.reference.version, '1.0.6')
})
