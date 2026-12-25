/** Which APK entries hold the game's art, sound and data, and the path rules for them. */
import assert from 'node:assert/strict'

/** Map one APK entry name to the assets/linux destination path(s) it should occupy. */
export function originalAssetDestinations(entry: string): string[] {
  const sound = /^res\/raw\/sound(\d{3})\.wav$/.exec(entry)
  if (sound) {
    assert.ok(Number(sound[1]) < 256, `Unsupported sound ID: ${entry}`)
    return [`assets/linux/sound/${sound[1]}.wav`]
  }
  assert.ok(
    /^assets\/(?:[A-Za-z0-9_.-]+\/)*[A-Za-z0-9_.-]+$/.test(entry),
    `Invalid asset entry: ${entry}`
  )
  assert.ok(
    entry.split('/').every((part) => part !== '.' && part !== '..'),
    `Invalid asset path: ${entry}`
  )
  const relative = entry.slice('assets/'.length)
  const targets = [`assets/linux/${relative}`]
  const image = /^image\/([^/]+)$/.exec(relative)
  // Native image loaders expect named archives at the prefix root, sprites under image/.
  if (image && !/^\d+\.dat$/.test(image[1])) targets.push(`assets/linux/${image[1]}`)
  return targets
}

/** The APK entries the native hosts read: every file under assets/ plus res/raw/soundNNN.wav.
 * Every importer (tools/src/apk-import.ts) uses this one definition of the asset set. */
export function isOriginalAssetEntry(entry: string): boolean {
  return (
    (entry.startsWith('assets/') && !entry.endsWith('/')) ||
    /^res\/raw\/sound\d{3}\.wav$/.test(entry)
  )
}

