/*
 * `pnpm mods:check` reads every built-in mod and reports packages that break the rules in
 * `docs/modding.md`:
 * a README, one implementation (Lua or C), no private includes, and an id the port knows.
 *
 * It compiles nothing and never opens a save folder.
 */
import { existsSync, readFileSync, readdirSync } from 'node:fs'
import { dirname, join, resolve } from 'node:path'
import { readModManifests } from './mod-manifests.js'

const api = 'mods/api/chroisen2r_mod.h'
const loader = 'port/mods/port-mods.c'

/** One line per broken rule; empty when every package is fine. */
export function checkPackages(root = '.'): string[] {
  const errors: string[] = []
  const known = readFileSync(join(root, loader), 'utf8')
  for (const mod of readModManifests(root)) {
    const folder = `mods/builtin/${mod.id}`
    const file = (name: string): string => join(root, folder, name)
    if (!existsSync(file('README.md'))) errors.push(`${folder}: missing README.md`)
    const lua = mod.fields.script
    const native = mod.fields.native_builtin
    if (lua && native) errors.push(`${folder}: pick one: script or native_builtin`)
    if (!lua && !native) errors.push(`${folder}: mod.txt names no script or native_builtin`)
    for (const name of [lua, native].filter(Boolean))
      if (!/^[A-Za-z0-9_-]+\.(lua|c)$/.test(name) || !existsSync(file(name)))
        errors.push(`${folder}: ${name} is missing`)
    if (existsSync(file('main.lua')) && !lua) errors.push(`${folder}: main.lua is not in mod.txt`)
    if (existsSync(file('mod.c')) && !native) errors.push(`${folder}: mod.c is not in mod.txt`)
    // The port only starts mods it lists by id: Lua in two lists, C in the entry table and one.
    const listed = known.split(`"${mod.id}"`).length - 1 + (known.includes(`X(${mod.id})`) ? 1 : 0)
    if (mod.fields.network !== 'required' && listed < 2)
      errors.push(`${folder}: add ${mod.id} to the lists in ${loader} (see docs/modding.md)`)
    for (const name of readdirSync(join(root, folder)).filter((n) => /\.[ch]$/.test(n)))
      for (const match of readFileSync(file(name), 'utf8').matchAll(
        /^\s*#\s*include\s*"([^"]+)"/gm
      )) {
        const target = resolve(root, folder, match[1])
        if (target !== resolve(root, api) && dirname(target) !== resolve(root, folder))
          errors.push(`${folder}/${name}: include only ${api} (found ${match[1]})`)
      }
  }
  return errors
}

if (process.argv[1] && resolve(process.argv[1]) === resolve(import.meta.filename)) {
  const errors = checkPackages()
  for (const error of errors) console.error(error)
  if (errors.length) process.exitCode = 1
  else console.log(`PASS: ${readModManifests().length} built-in mods follow the rules`)
}
