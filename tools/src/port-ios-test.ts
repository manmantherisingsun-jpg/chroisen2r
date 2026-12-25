/*
 * `port-ios.ts test`. Runs the built simulator app on a Mac without opening a window: a wrong APK is
 * refused, the user's APK dropped into the app's folder is accepted, then the port/replays scripts play a new game
 * until SAVE and a second launch loads it, first frame by frame (--headless) and then through the SDL window. The
 * game's sound goes to SDL's dummy driver, so the Mac stays silent.
 *
 * It keeps its own simulator device set inside the remote folder, so the Mac's own simulators are not touched. The
 * APK is copied to that folder for the test. Afterwards it is removed, the app with its own copy is uninstalled from
 * the test simulator, and the script checks that no APK is left in the folder. Screenshots and test.json go to
 * out/port-ios/test/.
 */
import { execFileSync } from 'node:child_process'
import { copyFileSync, mkdirSync, rmSync, writeFileSync } from 'node:fs'
import { join } from 'node:path'
import { checkReplay, parseReplay } from './port-build.js'
import { replayDifferences } from './port-units.js'

const APP_ID = 'io.github.chroisen2r.port'
const PARTS = ['m1-new-game', 'm1-reload']

/** Runs in bash on the Mac, inside the remote folder. Prints `@@name` before each part of the result. */
export const DEVICE_SCRIPT = `
set -u
sim() { xcrun simctl --set "$PWD/sims" "$@"; }
# The simulator plays through the Mac's speakers. SDL's dummy audio driver keeps the run silent.
export SIMCTL_CHILD_SDL_AUDIO_DRIVER=dummy
# Also runs when a step fails: no APK and no booted simulator stay behind. Uninstalling removes the app's own copy.
cleanup() {
  if [ -n "\${id:-}" ]; then
    sim uninstall "$id" ${APP_ID} 2>/dev/null
    sim shutdown "$id" 2>/dev/null
  fi
  rm -f chroisen2.apk
}
trap cleanup EXIT
mkdir -p sims
rm -rf test && mkdir -p test/saves
id=$(cat sims/id 2>/dev/null)
if ! sim list devices | grep -q "\${id:-none}"; then
  runtime=$(xcrun simctl list runtimes | grep -o 'com.apple.CoreSimulator.SimRuntime.iOS-[0-9-]*' | tail -1)
  type=$(xcrun simctl list devicetypes | grep -oE 'com.apple.CoreSimulator.SimDeviceType.iPhone-1[5-9]\\)' | tr -d ')' | tail -1)
  id=$(sim create chroisen2r "$type" "$runtime") && echo "$id" > sims/id
fi
sim boot "$id" 2>/dev/null
sim bootstatus "$id" -b > /dev/null
sim uninstall "$id" ${APP_ID} 2>/dev/null
sim install "$id" build-iphonesimulator/Release-iphonesimulator/Chroisen2R.app || exit 1
data=$(sim get_app_container "$id" ${APP_ID} data)
shot() { sim io "$id" screenshot "test/$1.png" > /dev/null 2>&1; }
play() { # name, options
  name=$1; shift
  SIMCTL_CHILD_C2R_LOG_CONSOLE=1 sim launch --console --terminate-running-process "$id" ${APP_ID} "$@" > "test/$name.log" 2>&1
}
sim launch "$id" ${APP_ID} > /dev/null
sleep 6
head -c 1000000 chroisen2.apk > "$data/Documents/wrong.apk"
sleep 5
shot setup-wrong-apk
echo @@refused
ls "$data/Library/Application Support" | grep -c apk
rm "$data/Documents/wrong.apk"
cp chroisen2.apk "$data/tmp/new.apk" && mv "$data/tmp/new.apk" "$data/Documents/mine.apk"
for i in $(seq 40); do grep -q '^canvas' "$data/Documents/logs/game.log" && break; sleep 1; done
sleep 8
shot title
echo @@started
cat "$data/Documents/logs/game.log"
for part in ${PARTS.join(' ')}; do
  play "$part" --headless --no-mods --script "$PWD/stage/replays/$part.txt" --saves "$PWD/test/saves" --out "$PWD/test"
  echo "@@$part"; cat "test/$part.log"
done
rm -rf "$data/Documents/saves"
for part in ${PARTS.join(' ')}; do
  play "$part-window" --sdl-script "$PWD/stage/replays/$part.txt" &
  while ! grep -q 'shot.*\\(12-town-walked\\|23-reloaded-field\\)' "test/$part-window.log" 2>/dev/null; do
    kill -0 $! 2>/dev/null || break; sleep 1
  done
  shot "$part-window"
  wait
  echo "@@$part-window"; cat "test/$part-window.log"
done
cleanup
echo @@left
find . -name '*.apk' | wc -l
echo @@done
`

export function testIos(
  root: string,
  apk: string,
  options: { host?: string; remote: string; compare?: string }
): void {
  const { host, remote } = options
  const base = host ? remote : join(root, 'out/port-ios')
  const out = join(root, 'out/port-ios/test')
  rmSync(out, { recursive: true, force: true })
  mkdirSync(out, { recursive: true })
  if (host) execFileSync('scp', ['-q', '-o', 'BatchMode=yes', apk, `${host}:${base}/chroisen2.apk`])
  else copyFileSync(apk, join(base, 'chroisen2.apk'))
  const script = `cd '${base}' || exit 1\n${DEVICE_SCRIPT}`
  const output = execFileSync(
    host ? 'ssh' : 'bash',
    host ? ['-o', 'BatchMode=yes', host, 'bash -s'] : ['-s'],
    {
      input: script,
      encoding: 'utf8',
      maxBuffer: 64 << 20,
      timeout: 1_500_000,
      stdio: ['pipe', 'pipe', 'inherit']
    }
  )
  const sections = new Map(
    output.split(/^@@/m).map((text): [string, string] => {
      const end = text.indexOf('\n')
      return [text.slice(0, end), text.slice(end + 1)]
    })
  )
  const section = (name: string): string => sections.get(name) ?? ''
  if (host)
    execFileSync(
      'rsync',
      ['-a', '-e', 'ssh -o BatchMode=yes', `${host}:${base}/test/`, `${out}/`],
      {
        stdio: 'inherit'
      }
    )
  else execFileSync('cp', ['-R', `${base}/test/.`, out])

  const failures: string[] = []
  if (!sections.has('done')) failures.push('the script on the Mac did not finish')
  if (section('refused').trim() !== '0') failures.push('the wrong APK was not refused')
  if (section('left').trim() !== '0') failures.push('an APK was left in the test folder')
  const video = /^SDL3 .*$/m.exec(section('started'))?.[0]
  if (!video) failures.push('the game did not start after the APK was dropped in')
  const parts = PARTS.map((name) => parseReplay(section(name)))
  failures.push(...checkReplay(parts[0], parts[1]))
  if (options.compare) failures.push(...replayDifferences(parts, options.compare, 'iOS'))
  const window = PARTS.map((name) => parseReplay(section(`${name}-window`)))
  // The window's ticks run in real time, so its frames are not compared, only its saves.
  const saves = window.map((part) =>
    part.filter((line) => line.kind === 'hash').map((line) => line.value)
  )
  if (!saves[0]?.at(-1) || saves[0].at(-1) === 'missing')
    failures.push('window: SAVE wrote no file')
  if (saves[0]?.at(-1) !== saves[1]?.at(0))
    failures.push('window: the second launch did not see the same save')
  if (!window[1]?.some((line) => line.name === '24-resaved'))
    failures.push('window: the reload did not finish')
  writeFileSync(join(out, 'test.json'), JSON.stringify({ video, parts, window, failures }, null, 1))
  if (failures.length) throw new Error(`iOS test:\n${failures.join('\n')}`)
  console.log(
    `PASS iOS simulator: ${String(video)}; ${String(parts.flat().length)} frames and saves` +
      (options.compare ? `, equal to ${options.compare}` : '') +
      '; new game, SAVE, relaunch and load through the window'
  )
}
