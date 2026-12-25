/** Reads and checks every `mods/builtin/<id>/mod.txt`, and lists the mod sources a build links. */
import { readFileSync, readdirSync } from 'node:fs'
import { join } from 'node:path'

import { parseModManifestSources, type ModManifest } from './mod-manifest-schema.js'

export type { ModManifest, ModSetting } from './mod-manifest-schema.js'

/** Parse, validate and order every `mods/builtin/<id>/mod.txt`; throws on any invalid manifest. */
export function readModManifests(root = '.'): ModManifest[] {
  return parseModManifestSources(
    readdirSync(join(root, 'mods/builtin')).map((id) => ({
      id,
      // Preserve parse-error precedence over filesystem failures in later entries.
      get text() {
        return readFileSync(join(root, 'mods/builtin', id, 'mod.txt'), 'utf8')
      }
    }))
  )
}

/** Compiled source path for every built-in mod with a `native_builtin` entry point. */
export const nativeModSources = readModManifests().flatMap((mod) =>
  mod.fields.native_builtin ? [`mods/builtin/${mod.id}/${mod.fields.native_builtin}`] : []
)

/** Shared offline engine builds exclude optional network packages at the source boundary. */
export const offlineNativeModSources = readModManifests().flatMap((mod) =>
  mod.fields.network !== 'required' && mod.fields.native_builtin
    ? [`mods/builtin/${mod.id}/${mod.fields.native_builtin}`]
    : []
)
