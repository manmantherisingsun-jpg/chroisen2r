/*
 * `pnpm android:setup --accept-sdk-licenses` downloads the pinned JDK
 * 17.0.20.1+1, Android command-line tools, Gradle 8.7, SDL2 2.32.10, FreeType
 * 2.13.3 and libiconv 1.18 archives into out/android-toolchain, rejecting any
 * SHA-256 mismatch, then installs platforms;android-35, build-tools;35.0.0,
 * ndk;27.2.12479018 and cmake;3.22.1.
 *
 * It also builds static libiconv for aarch64-linux-android28 and writes
 * toolchain.json with the archive and package pins. A pass means the toolchain is
 * ready; it installs no app. It requires a Linux x64 host, curl, unzip and tar,
 * and refuses to run without the explicit license flag.
 */
import { createHash } from 'node:crypto'
import { execFileSync } from 'node:child_process'
import { existsSync, mkdirSync, readFileSync, renameSync, writeFileSync } from 'node:fs'
import { join, resolve } from 'node:path'

const archives = [
  {
    name: 'jdk17.tar.gz',
    url: 'https://aka.ms/download-jdk/microsoft-jdk-17.0.20.1-linux-x64.tar.gz',
    sha256: 'd00e5b04e9726b63d915706c7049e5297c9f40239ce8a12fcc68b7267fa91ad2',
    marker: 'jdk-17.0.20.1+1/bin/java'
  },
  {
    name: 'android-tools.zip',
    url: 'https://dl.google.com/android/repository/commandlinetools-linux-13114758_latest.zip',
    sha256: '7ec965280a073311c339e571cd5de778b9975026cfcbe79f2b1cdcb1e15317ee',
    marker: 'sdk-tools/cmdline-tools/bin/sdkmanager'
  },
  {
    name: 'gradle.zip',
    url: 'https://services.gradle.org/distributions/gradle-8.7-bin.zip',
    sha256: '544c35d6bd849ae8a5ed0bcea39ba677dc40f49df7d1835561582da2009b961d',
    marker: 'gradle-8.7/bin/gradle'
  },
  {
    name: 'sdl2.tar.gz',
    url: 'https://github.com/libsdl-org/SDL/releases/download/release-2.32.10/SDL2-2.32.10.tar.gz',
    sha256: '5f5993c530f084535c65a6879e9b26ad441169b3e25d789d83287040a9ca5165',
    marker: 'SDL2-2.32.10/CMakeLists.txt'
  },
  {
    name: 'freetype-github.tar.gz',
    url: 'https://github.com/freetype/freetype/archive/refs/tags/VER-2-13-3.tar.gz',
    sha256: 'bc5c898e4756d373e0d991bab053036c5eb2aa7c0d5c67e8662ddc6da40c4103',
    marker: 'freetype-VER-2-13-3/CMakeLists.txt'
  },
  {
    name: 'libiconv-mirror.tar.gz',
    url: 'https://mirrors.kernel.org/gnu/libiconv/libiconv-1.18.tar.gz',
    sha256: '3b08f5f4f9b4eb82f151a7040bfd6fe6c6fb922efe4b1659c66ea933276965e8',
    marker: 'libiconv-1.18/configure'
  }
]

/** Download and pin the Android toolchain under out/android-toolchain. */
export function setupAndroid(root: string, acceptSdkLicenses: boolean): void {
  if (!acceptSdkLicenses)
    throw new Error(
      "this downloads Google's Android SDK. read its license first: https://developer.android.com/studio/terms\n" +
        'if you agree, run: pnpm android:setup --accept-sdk-licenses'
    )
  if (process.platform !== 'linux' || process.arch !== 'x64')
    throw new Error('This bootstrap supports Linux x64 hosts')
  root = resolve(root)
  const tools = join(root, 'out/android-toolchain')
  const downloads = join(tools, 'downloads')
  mkdirSync(downloads, { recursive: true })
  for (const archive of archives) {
    const path = join(downloads, archive.name)
    if (!existsSync(path)) {
      const partial = `${path}.partial`
      console.log(`downloading ${archive.url}`)
      execFileSync(
        'curl',
        [
          '--fail',
          '--location',
          '--retry',
          '2',
          '--connect-timeout',
          '20',
          // Give up on a dead connection, not on a slow one.
          '--speed-limit',
          '1000',
          '--speed-time',
          '60',
          '--output',
          partial,
          archive.url
        ],
        { stdio: 'inherit' }
      )
      const digest = createHash('sha256').update(readFileSync(partial)).digest('hex')
      if (digest !== archive.sha256)
        throw new Error(`Android download hash mismatch: ${archive.name}`)
      renameSync(partial, path)
    }
    if (createHash('sha256').update(readFileSync(path)).digest('hex') !== archive.sha256)
      throw new Error(`Android cached archive hash mismatch: ${archive.name}`)
    if (!existsSync(join(tools, archive.marker))) {
      if (archive.name === 'android-tools.zip') {
        execFileSync('unzip', ['-q', path, '-d', join(tools, 'sdk-tools')], { stdio: 'inherit' })
      } else if (archive.name.endsWith('.zip')) {
        execFileSync('unzip', ['-q', path, '-d', tools], { stdio: 'inherit' })
      } else {
        execFileSync('tar', ['-xzf', path, '-C', tools], { stdio: 'inherit' })
      }
    }
  }
  const java = join(tools, 'jdk-17.0.20.1+1')
  const env = {
    ...process.env,
    JAVA_HOME: java,
    PATH: `${join(java, 'bin')}:${process.env.PATH ?? ''}`
  }
  const sdk = join(tools, 'sdk')
  const manager = join(tools, 'sdk-tools/cmdline-tools/bin/sdkmanager')
  execFileSync(manager, [`--sdk_root=${sdk}`, '--licenses'], {
    env,
    input: 'y\n'.repeat(1000),
    stdio: ['pipe', 'inherit', 'inherit']
  })
  const packages = [
    'platforms;android-35',
    'build-tools;35.0.0',
    'ndk;27.2.12479018',
    'cmake;3.22.1'
  ]
  execFileSync(manager, [`--sdk_root=${sdk}`, ...packages], { env, stdio: 'inherit' })
  const ndkBin = join(sdk, 'ndk/27.2.12479018/toolchains/llvm/prebuilt/linux-x86_64/bin')
  const iconvPrefix = join(tools, 'iconv-arm64')
  if (!existsSync(join(iconvPrefix, 'lib/libiconv.a'))) {
    const cwd = join(tools, 'libiconv-1.18')
    const compileEnv = {
      ...env,
      CC: join(ndkBin, 'aarch64-linux-android28-clang'),
      AR: join(ndkBin, 'llvm-ar'),
      RANLIB: join(ndkBin, 'llvm-ranlib'),
      CFLAGS: '-O2 -fPIC'
    }
    execFileSync(
      join(cwd, 'configure'),
      [
        '--host=aarch64-linux-android',
        `--prefix=${iconvPrefix}`,
        '--disable-shared',
        '--enable-static'
      ],
      { cwd, env: compileEnv, stdio: 'inherit' }
    )
    execFileSync('make', ['-j4'], { cwd, env: compileEnv, stdio: 'inherit' })
    execFileSync('make', ['install'], { cwd, env: compileEnv, stdio: 'inherit' })
  }
  writeFileSync(
    join(tools, 'toolchain.json'),
    JSON.stringify({ schema: 1, archives, sdkPackages: packages }, null, 2) + '\n'
  )
  console.log('Android dependencies ready in out/android-toolchain; no app installed')
}

if (process.argv[1] && resolve(process.argv[1]) === resolve(import.meta.filename))
  try {
    setupAndroid(process.cwd(), process.argv.includes('--accept-sdk-licenses'))
  } catch (error) {
    console.error(error instanceof Error ? error.message : error)
    process.exitCode = 1
  }
