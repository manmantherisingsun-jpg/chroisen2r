/*
 * Imports the player's own Chroisen2 APK into a launcher data directory.
 *
 *   node --import tsx tools/src/apk-import.ts import <apk> [--data DIR] [--force] [--deep] [--json]
 *   node --import tsx tools/src/apk-import.ts verify [--data DIR] [--deep] [--json]
 *   node --import tsx tools/src/apk-import.ts identify <apk> [--json]
 *
 * `import` checks the APK's SHA-256 against REFERENCE_APKS, extracts the entries that
 * `isOriginalAssetEntry` (tools/src/original-assets.ts) selects, checks every
 * entry's CRC-32 and size, and writes `<data>/game/<version>/<entry name>` plus
 * `<data>/game/manifest.json`. Entry names stay as in the APK (`assets/...`,
 * `res/raw/soundNNN.wav`): those are the names the port host already asks its APK reader for.
 *
 * Idempotent: a second run with the same APK finds the manifest, checks every file's size (and
 * SHA-256 with --deep) and returns `unchanged` without writing anything. A damaged or partial import
 * is rebuilt (`repaired`). Extraction goes to a staging folder and the manifest is renamed into
 * place last, so an interrupted import never looks complete. A lock file keeps two importers apart.
 *
 * The zip reader is pure TypeScript (node:zlib), so the launcher needs no unzip binary on Windows or
 * macOS. Default --data is $C2R_USERDATA or ./userdata/port; `defaultDataDir` gives the packaged
 * launcher's per-OS folder.
 */
import { createHash, randomBytes } from 'node:crypto'
import {
  closeSync,
  existsSync,
  lstatSync,
  mkdirSync,
  openSync,
  readFileSync,
  renameSync,
  rmSync,
  unlinkSync,
  writeFileSync,
  writeSync
} from 'node:fs'
import { dirname, join, resolve, sep } from 'node:path'
import { crc32, inflateRawSync } from 'node:zlib'
import { isOriginalAssetEntry, originalAssetDestinations } from './original-assets.js'

export interface ReferenceApk {
  version: string
  sha256: string
  size: number
  /** lib/armeabi/libchroisen2native.so inside it; tells a repacked 1.0.6 from another build. */
  libSha256: string
}

/** The retail APKs the matched source was built against. Only 1.0.6 exists today. */
export const REFERENCE_APKS: readonly ReferenceApk[] = [
  {
    version: '1.0.6',
    sha256: 'c439a0f488a1ae4f8a531b79c230999383abeb551df05014d6731edf3b3aaf8e',
    size: 48696449,
    libSha256: 'fee0332947eae9c4697362cc3cdc2d55f904dbfbe45c2295244b430a7b013988'
  }
]

/** Entries the port cannot start without (font for DrawText, title archive, first sound). */
export const REQUIRED_ENTRIES = [
  'assets/SeoulNamsanL.ttf',
  'assets/image/logo.dat',
  'res/raw/sound000.wav'
] as const

const GAME_LIB = 'lib/armeabi/libchroisen2native.so'
export const MANIFEST_SCHEMA = 1
const MANIFEST_KIND = 'chroisen2r-game-import'

export interface ZipEntry {
  name: string
  method: number
  flags: number
  crc32: number
  compressedSize: number
  size: number
  localOffset: number
}

export interface ImportedFile {
  path: string
  size: number
  sha256: string
}

export interface ImportManifest {
  schema: typeof MANIFEST_SCHEMA
  kind: typeof MANIFEST_KIND
  game: { version: string; apkSha256: string; apkSize: number }
  /** Folder under `<data>/game/` that holds the files; paths below are relative to it. */
  root: string
  layout: 'apk-entries'
  fileCount: number
  totalBytes: number
  /** SHA-256 over "path\tsize\tsha256\n" lines in `files` order. */
  listSha256: string
  files: ImportedFile[]
  importedAt: string
}

export type ApkVerdict =
  | { ok: true; sha256: string; size: number; reference: ReferenceApk }
  | {
      ok: false
      sha256: string
      size: number
      reason: 'not-zip' | 'bundle' | 'not-chroisen2' | 'repacked' | 'other-build'
      message: string
    }

export interface ImportResult {
  status: 'imported' | 'unchanged' | 'repaired'
  dataDir: string
  gameDir: string
  manifestPath: string
  version: string
  apkSha256: string
  fileCount: number
  totalBytes: number
  /** Why an existing import was rebuilt (empty for `imported`/`unchanged`). */
  problems: string[]
}

export class ApkImportError extends Error {
  constructor(
    readonly code: 'unsupported-apk' | 'bad-zip' | 'locked' | 'missing-entry' | 'bad-path',
    message: string
  ) {
    super(message)
    this.name = 'ApkImportError'
  }
}

const sha256 = (bytes: Buffer | string): string => createHash('sha256').update(bytes).digest('hex')

/** Parses the central directory. Rejects ZIP64, multi-disk, encrypted and out-of-bounds entries. */
export function readZipDirectory(zip: Buffer): ZipEntry[] {
  const fail = (why: string): never => {
    throw new ApkImportError('bad-zip', `Not a readable APK/ZIP: ${why}`)
  }
  const minEnd = Math.max(0, zip.length - 22 - 0xffff)
  let end = -1
  for (let i = zip.length - 22; i >= minEnd; i--)
    if (zip.readUInt32LE(i) === 0x06054b50) {
      end = i
      break
    }
  if (end < 0) fail('no end-of-central-directory record')
  if (zip.readUInt16LE(end + 4) !== 0 || zip.readUInt16LE(end + 6) !== 0) fail('multi-disk archive')
  const count = zip.readUInt16LE(end + 10)
  const size = zip.readUInt32LE(end + 12)
  const offset = zip.readUInt32LE(end + 16)
  if (count === 0xffff || offset === 0xffffffff) fail('ZIP64 is not supported')
  if (offset + size > end) fail('central directory out of bounds')
  const entries: ZipEntry[] = []
  let cursor = offset
  for (let i = 0; i < count; i++) {
    if (cursor + 46 > offset + size || zip.readUInt32LE(cursor) !== 0x02014b50)
      fail(`bad central directory entry ${i}`)
    const nameLength = zip.readUInt16LE(cursor + 28)
    const entry: ZipEntry = {
      name: zip.subarray(cursor + 46, cursor + 46 + nameLength).toString('utf8'),
      flags: zip.readUInt16LE(cursor + 8),
      method: zip.readUInt16LE(cursor + 10),
      crc32: zip.readUInt32LE(cursor + 16),
      compressedSize: zip.readUInt32LE(cursor + 20),
      size: zip.readUInt32LE(cursor + 24),
      localOffset: zip.readUInt32LE(cursor + 42)
    }
    if (entry.localOffset + 30 + entry.compressedSize > offset) fail(`${entry.name} out of bounds`)
    entries.push(entry)
    cursor += 46 + nameLength + zip.readUInt16LE(cursor + 30) + zip.readUInt16LE(cursor + 32)
  }
  return entries
}

/** Inflates one entry and checks its local header name, size and CRC-32. */
export function readZipEntry(zip: Buffer, entry: ZipEntry): Buffer {
  const fail = (why: string): never => {
    throw new ApkImportError('bad-zip', `${entry.name}: ${why}`)
  }
  if (entry.flags & 1) fail('encrypted entry')
  const local = entry.localOffset
  if (zip.readUInt32LE(local) !== 0x04034b50) fail('bad local header')
  const nameLength = zip.readUInt16LE(local + 26)
  if (zip.subarray(local + 30, local + 30 + nameLength).toString('utf8') !== entry.name)
    fail('local header name differs from the central directory')
  const start = local + 30 + nameLength + zip.readUInt16LE(local + 28)
  const raw = zip.subarray(start, start + entry.compressedSize)
  if (raw.length !== entry.compressedSize) fail('truncated data')
  let data: Buffer
  if (entry.method === 0) data = Buffer.from(raw)
  else if (entry.method === 8) data = inflateRawSync(raw, { maxOutputLength: entry.size + 1 })
  else return fail(`compression method ${entry.method} is not supported`)
  if (data.length !== entry.size) fail(`size ${data.length}, expected ${entry.size}`)
  if (crc32(data) >>> 0 !== entry.crc32) fail('CRC-32 mismatch')
  return data
}

/** Says whether these bytes are a supported retail APK, and if not, what they look like. */
export function identifyApk(
  bytes: Buffer,
  references: readonly ReferenceApk[] = REFERENCE_APKS
): ApkVerdict {
  const digest = sha256(bytes)
  const supported = references.map((r) => r.version).join(', ')
  const reference = references.find((r) => r.sha256 === digest && r.size === bytes.length)
  if (reference) return { ok: true, sha256: digest, size: bytes.length, reference }
  const no = (
    reason: Exclude<ApkVerdict, { ok: true }>['reason'],
    message: string
  ): ApkVerdict => ({
    ok: false,
    sha256: digest,
    size: bytes.length,
    reason,
    message
  })
  let entries: ZipEntry[]
  try {
    entries = readZipDirectory(bytes)
  } catch {
    return no('not-zip', 'This file is not an APK (no ZIP directory).')
  }
  const inner = entries.filter((e) => /\.apk$/i.test(e.name)).map((e) => e.name)
  if (inner.length)
    return no(
      'bundle',
      `This is an app bundle (XAPK/APKM/APKS) holding ${inner.join(', ')}. Extract the base APK and choose that.`
    )
  const lib = entries.find((e) => e.name === GAME_LIB)
  if (!lib) return no('not-chroisen2', 'This APK is not The Chronicles of Chroisen 2.')
  let libDigest = ''
  try {
    libDigest = sha256(readZipEntry(bytes, lib))
  } catch {
    // An unreadable game library still means "some Chroisen2 build"; fall through.
  }
  const sameCode = references.find((r) => r.libSha256 === libDigest)
  if (sameCode)
    return no(
      'repacked',
      `This is a modified or re-signed copy of Chroisen2 ${sameCode.version} (game code matches, the APK does not). Use the unmodified APK.`
    )
  return no(
    'other-build',
    `This is a Chroisen2 build the port does not support. Supported: ${supported} (SHA-256 ${references.map((r) => r.sha256).join(', ')}).`
  )
}

/** Per-OS launcher data folder. Pure: callers pass the facts. */
export function defaultDataDir(facts: {
  platform: NodeJS.Platform
  env: Record<string, string | undefined>
  execPath: string
  home: string
}): string {
  const { platform, env, execPath, home } = facts
  if (env.C2R_USERDATA) return env.C2R_USERDATA
  if (platform === 'darwin') return join(home, 'Library', 'Application Support', 'Chroisen2R')
  if (platform === 'linux' && env.APPIMAGE) return join(dirname(env.APPIMAGE), 'userdata')
  // Windows portable and plain Linux executables keep userdata/ beside the program.
  return join(dirname(execPath), 'userdata')
}

function listSha256(files: ImportedFile[]): string {
  return sha256(files.map((f) => `${f.path}\t${f.size}\t${f.sha256}\n`).join(''))
}

function readManifest(path: string): ImportManifest | undefined {
  if (!existsSync(path)) return undefined
  try {
    const value = JSON.parse(readFileSync(path, 'utf8')) as ImportManifest
    if (
      value.schema !== MANIFEST_SCHEMA ||
      value.kind !== MANIFEST_KIND ||
      value.layout !== 'apk-entries' ||
      !/^\d+(\.\d+)*$/.test(value.root) ||
      !Array.isArray(value.files) ||
      value.fileCount !== value.files.length ||
      listSha256(value.files) !== value.listSha256
    )
      return undefined
    return value
  } catch {
    return undefined
  }
}

/** Checks an import against its manifest. Quick: type and size of every file. Deep: also SHA-256. */
export function verifyImport(
  dataDir: string,
  options: { deep?: boolean } = {}
): { ok: boolean; problems: string[]; manifest?: ImportManifest } {
  const manifest = readManifest(join(dataDir, 'game', 'manifest.json'))
  if (!manifest) return { ok: false, problems: ['no valid game/manifest.json'] }
  const base = join(dataDir, 'game', manifest.root)
  const problems: string[] = []
  for (const file of manifest.files) {
    const path = join(base, file.path)
    let ok = false
    try {
      const stat = lstatSync(path)
      ok = stat.isFile() && stat.size === file.size
      if (ok && options.deep) ok = sha256(readFileSync(path)) === file.sha256
    } catch {
      ok = false
    }
    if (!ok) problems.push(`${file.path}: missing or changed`)
    if (problems.length >= 20) {
      problems.push('(more problems not listed)')
      break
    }
  }
  return { ok: problems.length === 0, problems, manifest }
}

function processAlive(pid: number): boolean {
  try {
    process.kill(pid, 0)
    return true
  } catch (error) {
    return (error as NodeJS.ErrnoException).code === 'EPERM'
  }
}

/** Exclusive lock file holding the importer's pid. A lock left by a dead process is taken over. */
function acquireLock(path: string): () => void {
  for (let attempt = 0; attempt < 2; attempt++) {
    try {
      const fd = openSync(path, 'wx')
      writeSync(fd, `${process.pid}\n`)
      closeSync(fd)
      return () => rmSync(path, { force: true })
    } catch (error) {
      if ((error as NodeJS.ErrnoException).code !== 'EEXIST') throw error
      const pid = Number.parseInt(readFileSync(path, 'utf8'), 10)
      if (Number.isInteger(pid) && pid > 0 && processAlive(pid))
        throw new ApkImportError('locked', `Another import is running (pid ${pid}, ${path}).`)
      unlinkSync(path)
    }
  }
  throw new ApkImportError('locked', `Could not take the import lock ${path}.`)
}

/** Imports (or re-checks) the player's APK into `<dataDir>/game`. See the file header. */
export function importApk(options: {
  apk: string
  dataDir: string
  force?: boolean
  deep?: boolean
  references?: readonly ReferenceApk[]
  now?: () => Date
}): ImportResult {
  const dataDir = resolve(options.dataDir)
  const bytes = readFileSync(options.apk)
  const verdict = identifyApk(bytes, options.references)
  if (!verdict.ok) throw new ApkImportError('unsupported-apk', verdict.message)
  const version = verdict.reference.version
  const gameRoot = join(dataDir, 'game')
  const manifestPath = join(gameRoot, 'manifest.json')
  mkdirSync(gameRoot, { recursive: true })
  const release = acquireLock(join(gameRoot, '.import.lock'))
  const cleanup: string[] = []
  try {
    let problems: string[] = []
    const existing = readManifest(manifestPath)
    if (existing && existing.game.apkSha256 === verdict.sha256 && !options.force) {
      const check = verifyImport(dataDir, { deep: options.deep })
      if (check.ok)
        return {
          status: 'unchanged',
          dataDir,
          gameDir: join(gameRoot, existing.root),
          manifestPath,
          version,
          apkSha256: verdict.sha256,
          fileCount: existing.fileCount,
          totalBytes: existing.totalBytes,
          problems: []
        }
      problems = check.problems
    } else if (existsSync(manifestPath) && !existing) problems = ['game/manifest.json was invalid']

    const entries = readZipDirectory(bytes).filter((e) => isOriginalAssetEntry(e.name))
    const names = new Set<string>()
    for (const entry of entries) {
      try {
        originalAssetDestinations(entry.name) // the path rules: allowed characters, no traversal
      } catch (error) {
        throw new ApkImportError('bad-path', (error as Error).message)
      }
      if (names.has(entry.name))
        throw new ApkImportError('bad-zip', `Duplicate entry ${entry.name}`)
      names.add(entry.name)
    }
    for (const required of REQUIRED_ENTRIES)
      if (!names.has(required)) throw new ApkImportError('missing-entry', `APK lacks ${required}`)

    const staging = join(gameRoot, `.staging-${randomBytes(6).toString('hex')}`)
    cleanup.push(staging)
    mkdirSync(staging)
    const files: ImportedFile[] = []
    for (const entry of [...entries].sort((a, b) => (a.name < b.name ? -1 : 1))) {
      const data = readZipEntry(bytes, entry)
      const target = join(staging, ...entry.name.split('/'))
      if (!target.startsWith(staging + sep)) throw new ApkImportError('bad-path', entry.name)
      mkdirSync(dirname(target), { recursive: true })
      writeFileSync(target, data, { flag: 'wx' })
      files.push({ path: entry.name, size: data.length, sha256: sha256(data) })
    }
    const manifest: ImportManifest = {
      schema: MANIFEST_SCHEMA,
      kind: MANIFEST_KIND,
      game: { version, apkSha256: verdict.sha256, apkSize: verdict.size },
      root: version,
      layout: 'apk-entries',
      fileCount: files.length,
      totalBytes: files.reduce((sum, f) => sum + f.size, 0),
      listSha256: listSha256(files),
      files,
      importedAt: (options.now ?? (() => new Date()))().toISOString()
    }
    const gameDir = join(gameRoot, version)
    if (existsSync(gameDir)) {
      const old = join(gameRoot, `.old-${randomBytes(6).toString('hex')}`)
      cleanup.push(old)
      renameSync(gameDir, old)
    }
    renameSync(staging, gameDir)
    const temporary = `${manifestPath}.tmp-${process.pid}`
    cleanup.push(temporary)
    writeFileSync(temporary, `${JSON.stringify(manifest, null, 2)}\n`)
    renameSync(temporary, manifestPath) // commit point
    if (existing && existing.root !== version) cleanup.push(join(gameRoot, existing.root))
    return {
      status: problems.length ? 'repaired' : 'imported',
      dataDir,
      gameDir,
      manifestPath,
      version,
      apkSha256: verdict.sha256,
      fileCount: manifest.fileCount,
      totalBytes: manifest.totalBytes,
      problems
    }
  } finally {
    for (const path of cleanup) rmSync(path, { recursive: true, force: true })
    release()
  }
}

function main(argv: string[]): number {
  const [command, ...rest] = argv
  const flags = new Set(rest.filter((a) => a.startsWith('--') && a !== '--data'))
  const dataIndex = rest.indexOf('--data')
  const dataDir =
    dataIndex >= 0 ? rest[dataIndex + 1] : (process.env.C2R_USERDATA ?? join('userdata', 'port'))
  const positional = rest.filter(
    (a, i) => !a.startsWith('--') && (dataIndex < 0 || i !== dataIndex + 1)
  )
  const json = flags.has('--json')
  const print = (value: object, text: string): void =>
    console.log(json ? JSON.stringify(value, null, 2) : text)
  const usage = (): number => {
    console.error(
      'usage: apk-import.ts import <apk> [--data DIR] [--force] [--deep] [--json]\n' +
        '       apk-import.ts verify [--data DIR] [--deep] [--json]\n' +
        '       apk-import.ts identify <apk> [--json]'
    )
    return 2
  }
  if (!dataDir) return usage()
  try {
    if (command === 'import' && positional.length === 1) {
      const result = importApk({
        apk: positional[0],
        dataDir,
        force: flags.has('--force'),
        deep: flags.has('--deep')
      })
      print(
        result,
        `${result.status}: Chroisen2 ${result.version}, ${result.fileCount} files, ${result.totalBytes} bytes in ${result.gameDir}` +
          (result.problems.length ? `\nrepaired: ${result.problems.join('; ')}` : '')
      )
      return 0
    }
    if (command === 'verify' && positional.length === 0) {
      const { ok, problems, manifest } = verifyImport(dataDir, { deep: flags.has('--deep') })
      print(
        { ok, problems, version: manifest?.game.version, fileCount: manifest?.fileCount },
        ok
          ? `ok: Chroisen2 ${manifest?.game.version}, ${manifest?.fileCount} files${flags.has('--deep') ? ' (SHA-256 checked)' : ''}`
          : `not ok:\n${problems.join('\n')}`
      )
      return ok ? 0 : 1
    }
    if (command === 'identify' && positional.length === 1) {
      const verdict = identifyApk(readFileSync(positional[0]))
      print(
        verdict,
        verdict.ok ? `supported: Chroisen2 ${verdict.reference.version}` : verdict.message
      )
      return verdict.ok ? 0 : 1
    }
  } catch (error) {
    if (!(error instanceof ApkImportError)) throw error
    console.error(`${error.code}: ${error.message}`)
    return 1
  }
  return usage()
}

if (process.argv[1] && resolve(process.argv[1]) === resolve(new URL(import.meta.url).pathname))
  process.exitCode = main(process.argv.slice(2))
