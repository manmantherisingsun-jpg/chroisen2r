/*
 * `pnpm decomp:setup [--apk FILE] [--archives DIR] [--offline] [--config FILE]` prepares
 * the inputs of the byte-exact check:
 *
 *   1. the original native library, read from the user's own 1.0.6 APK
 *      (lib/armeabi/libchroisen2native.so) into lib/libchroisen2native.so, checked
 *      against the catalog's SHA-256;
 *   2. Google's NDK r10 (32-bit target) archive: the GCC 4.8 ARM toolchain the scorer
 *      compiles with, plus gold, objcopy and the thumb libgcc.a the relink links;
 *   3. Google's NDK r10e archive: the android-9 crt objects, stub libraries and
 *      platform headers, and the strip that produced retail's file layout.
 *
 * Archives are downloaded from Google's NDK endpoint into --archives (default
 * out/downloads) unless a file with the pinned size and SHA-256 is already there.
 * Only the needed parts are extracted (tar for r10, 7z for r10e's self-extracting
 * .bin). Every extracted tool and input is then checked against the pins the scorer
 * and relink check themselves; a mismatch stops the setup.
 */
import { createHash } from 'node:crypto'
import { spawnSync } from 'node:child_process'
import {
  copyFileSync,
  createReadStream,
  createWriteStream,
  existsSync,
  mkdirSync,
  readFileSync,
  renameSync,
  rmSync,
  statSync,
  writeFileSync
} from 'node:fs'
import { dirname, join, resolve } from 'node:path'
import { Readable } from 'node:stream'
import { pipeline } from 'node:stream/promises'
import { fileURLToPath } from 'node:url'
import { identifyApk } from './apk-import.js'
import { LIBGCC_ARCHIVE, LINK_TOOLS, STRIP_TOOL, VENDOR_INPUTS, DEFAULT_VENDOR } from './relink.js'

export interface PinnedArchive {
  name: string
  url: string
  size: number
  sha256: string
}

/** Google's NDK archives, pinned by size and SHA-256. */
export const NDK_R10: PinnedArchive = {
  name: 'android-ndk32-r10-linux-x86_64.tar.bz2',
  url: 'https://dl.google.com/android/ndk/android-ndk32-r10-linux-x86_64.tar.bz2',
  size: 420671390,
  sha256: '9d0b4aab6e3f34158a3698226ab7d6c8df4aa8c9cc5242da9b733ac1f988090e'
}
export const NDK_R10E: PinnedArchive = {
  name: 'android-ndk-r10e-linux-x86_64.bin',
  url: 'https://dl.google.com/android/ndk/android-ndk-r10e-linux-x86_64.bin',
  size: 401522849,
  sha256: '102d6723f67ff1384330d12c45854315d6452d6510286f4e5891e00a5a8f1d5a'
}
/** Where the port and the checks look for the user's APK (git-ignored). */
export const DEFAULT_APK = 'inputs/original/chroisen2-1.0.6.apk'
/** Where the original library sits inside the 1.0.6 APK. */
export const APK_LIBRARY = 'lib/armeabi/libchroisen2native.so'
export const R10_TOOLCHAIN = 'toolchains/arm-linux-androideabi-4.8/prebuilt/linux-x86_64'
export const R10E_PLATFORM = 'platforms/android-9/arch-arm/usr'

async function sha256File(path: string): Promise<string> {
  const hash = createHash('sha256')
  await pipeline(createReadStream(path), hash)
  return hash.digest('hex')
}

const sha256 = (bytes: Buffer): string => createHash('sha256').update(bytes).digest('hex')

/** Whether `path` holds exactly the pinned archive. */
export async function archiveMatches(path: string, pin: PinnedArchive): Promise<boolean> {
  if (!existsSync(path) || statSync(path).size !== pin.size) return false
  return (await sha256File(path)) === pin.sha256
}

async function fetchArchive(dir: string, pin: PinnedArchive, offline: boolean): Promise<string> {
  const path = join(dir, pin.name)
  if (await archiveMatches(path, pin)) return path
  if (existsSync(path))
    throw new Error(`${path} is not the pinned archive (size or SHA-256 differs)`)
  if (offline) throw new Error(`${path} is missing and --offline was given`)
  mkdirSync(dir, { recursive: true })
  const partial = `${path}.part`
  console.log(`downloading ${pin.url} (${(pin.size / 1e6).toFixed(0)} MB)`)
  const response = await fetch(pin.url)
  if (!response.ok || !response.body) throw new Error(`${pin.url}: HTTP ${String(response.status)}`)
  await pipeline(Readable.fromWeb(response.body as never), createWriteStream(partial))
  if (!(await archiveMatches(partial, pin))) {
    rmSync(partial, { force: true })
    throw new Error(`${pin.name}: downloaded file does not match the pinned size and SHA-256`)
  }
  renameSync(partial, path)
  return path
}

function run(executable: string, args: string[], cwd?: string): void {
  const result = spawnSync(executable, args, {
    cwd,
    stdio: ['ignore', 'ignore', 'pipe'],
    encoding: 'utf8'
  })
  if (result.error) throw new Error(`${executable}: ${result.error.message} (is it installed?)`)
  if (result.status !== 0)
    throw new Error(`${executable} ${args.join(' ')}: ${result.stderr.slice(-2000)}`)
}

/** Fail unless every file holds its pinned SHA-256. */
export function verifyFiles(base: string, pins: Record<string, string>): void {
  for (const [path, expected] of Object.entries(pins)) {
    const file = join(base, path)
    if (!existsSync(file)) throw new Error(`missing ${file}`)
    if (sha256(readFileSync(file)) !== expected) throw new Error(`pin mismatch: ${file}`)
  }
}

/** Extract the r10 GCC toolchain into vendor/android-ndk-r10 (tar, bzip2). */
function extractR10(root: string, archive: string, toolchain: string): void {
  const work = join(root, 'out/decomp/extract-r10')
  rmSync(work, { recursive: true, force: true })
  mkdirSync(work, { recursive: true })
  run('tar', ['-xjf', archive, '-C', work, `android-ndk-r10/${R10_TOOLCHAIN}`])
  rmSync(toolchain, { recursive: true, force: true })
  mkdirSync(dirname(toolchain), { recursive: true })
  renameSync(join(work, `android-ndk-r10/${R10_TOOLCHAIN}`), toolchain)
  rmSync(work, { recursive: true, force: true })
}

/** Extract r10e's android-9 platform and strip into vendor/android-ndk-r10e (7z). */
function extractR10e(root: string, archive: string): void {
  const work = join(root, 'out/decomp/extract-r10e')
  rmSync(work, { recursive: true, force: true })
  mkdirSync(work, { recursive: true })
  const strip = STRIP_TOOL.path.slice('vendor/'.length)
  run('7z', [
    'x',
    '-y',
    `-o${work}`,
    archive,
    `android-ndk-r10e/${R10E_PLATFORM}/lib/*`,
    `android-ndk-r10e/${R10E_PLATFORM}/include/*`,
    strip
  ])
  const vendor = join(root, 'vendor/android-ndk-r10e')
  for (const part of [R10E_PLATFORM, dirname(strip.slice('android-ndk-r10e/'.length))]) {
    const to = join(vendor, part)
    rmSync(to, { recursive: true, force: true })
    mkdirSync(dirname(to), { recursive: true })
    renameSync(join(work, 'android-ndk-r10e', part), to)
  }
  rmSync(work, { recursive: true, force: true })
}

/** Read the original library out of the APK and check it against the catalog. */
function extractLibrary(root: string, apk: string, expected: string): void {
  if (!existsSync(apk))
    throw new Error(`${apk} is missing: pass --apk with your Chroisen2 1.0.6 APK`)
  // The whole file, not just the library: the port and the launcher only take the unmodified 1.0.6 APK.
  const verdict = identifyApk(readFileSync(apk))
  if (!verdict.ok) throw new Error(`${apk}: ${verdict.message}`)
  const result = spawnSync('unzip', ['-p', apk, APK_LIBRARY], { maxBuffer: 64 * 1024 * 1024 })
  if (result.error) throw new Error(`unzip: ${result.error.message} (is it installed?)`)
  if (result.status !== 0 || !result.stdout.length) throw new Error(`${apk} has no ${APK_LIBRARY}`)
  if (sha256(result.stdout) !== expected)
    throw new Error(`${apk}: ${APK_LIBRARY} is not the 1.0.6 library (SHA-256 differs)`)
  mkdirSync(join(root, 'lib'), { recursive: true })
  writeFileSync(join(root, 'lib/libchroisen2native.so'), result.stdout)
}

export async function setup(
  root: string,
  options: { apk?: string; archives?: string; offline?: boolean; config?: string } = {}
): Promise<void> {
  const started = Date.now()
  const config = JSON.parse(
    readFileSync(resolve(root, options.config ?? 'decomp/config.json'), 'utf8')
  ) as {
    compiler: { seed: string; tools: { path: string; sha256: string }[] }
  }
  const catalog = JSON.parse(readFileSync(join(root, 'decomp/catalog.json'), 'utf8')) as {
    soSha256: string
  }
  const apk = resolve(root, options.apk ?? DEFAULT_APK)
  extractLibrary(root, apk, catalog.soSha256)
  // The port reads resources and sounds from the APK at its default place.
  const placed = join(root, DEFAULT_APK)
  if (apk !== placed) {
    mkdirSync(dirname(placed), { recursive: true })
    copyFileSync(apk, placed)
  }
  console.log(`original library: ok (APK at ${DEFAULT_APK})`)

  const archives = resolve(root, options.archives ?? 'out/downloads')
  const toolchain = resolve(root, config.compiler.seed)
  const compilerPins = Object.fromEntries(
    config.compiler.tools.map((tool) => [tool.path, tool.sha256])
  )
  const toolchainPins = {
    ...compilerPins,
    ...LINK_TOOLS,
    [LIBGCC_ARCHIVE.path]: LIBGCC_ARCHIVE.sha256
  }
  try {
    verifyFiles(toolchain, toolchainPins)
  } catch {
    extractR10(root, await fetchArchive(archives, NDK_R10, options.offline === true), toolchain)
    verifyFiles(toolchain, toolchainPins)
  }
  console.log('NDK r10 GCC 4.8 toolchain: ok')
  const r10ePins = (): void => {
    verifyFiles(join(root, DEFAULT_VENDOR), VENDOR_INPUTS)
    verifyFiles(root, { [STRIP_TOOL.path]: STRIP_TOOL.sha256 })
    if (!existsSync(join(root, 'vendor/android-ndk-r10e', R10E_PLATFORM, 'include/jni.h')))
      throw new Error('missing android-9 headers')
  }
  try {
    r10ePins()
  } catch {
    extractR10e(root, await fetchArchive(archives, NDK_R10E, options.offline === true))
    r10ePins()
  }
  console.log('NDK r10e crt, stubs, headers and strip: ok')
  console.log(`setup done in ${((Date.now() - started) / 1000).toFixed(0)} s`)
}

if (process.argv[1] && resolve(process.argv[1]) === fileURLToPath(import.meta.url)) {
  const args = process.argv.slice(2)
  const options: { apk?: string; archives?: string; offline?: boolean; config?: string } = {}
  for (let i = 0; i < args.length; i++) {
    const arg = args[i]
    if (arg === '--offline') options.offline = true
    else if ((arg === '--apk' || arg === '--archives' || arg === '--config') && args[i + 1])
      options[arg.slice(2) as 'apk' | 'archives' | 'config'] = args[++i]
    else {
      console.error('usage: pnpm decomp:setup [--apk FILE] [--archives DIR] [--offline]')
      process.exit(2)
    }
  }
  setup(process.cwd(), options).catch((error: unknown) => {
    console.error(error instanceof Error ? error.message : error)
    process.exitCode = 1
  })
}
