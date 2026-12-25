/** A parsed `mods/builtin/<id>/mod.txt`: its raw fields and declared settings. */
export interface ModManifest {
  id: string
  fields: Record<string, string>
  settings: ModSetting[]
}
/** One `setting` line from a mod manifest: its kind, default value and display metadata. */
export interface ModSetting {
  name: string
  kind: string
  value: string
  label: string
  description: string
  labels: string[]
  options: Record<string, string>
}

function stripComment(line: string): string {
  let quoted = false
  let escaped = false
  for (let i = 0; i < line.length; i++) {
    const character = line[i]
    if (!escaped && character === '"') quoted = !quoted
    if (!quoted && character === '#') return line.slice(0, i)
    escaped = !escaped && character === '\\'
  }
  return line
}

/** Parse supplied manifest text, validate it and order it without reading project files.
 * Generation additionally rejects unknown action bindings in the emitter.
 */
export function parseModManifestSources(
  entries: readonly { id: string; text: string }[]
): ModManifest[] {
  const ids = new Set<string>()
  const mods = entries
    .map(({ id, text }) => {
      if (ids.has(id)) throw new Error(`${id}: duplicate supplied id`)
      ids.add(id)
      const fields: Record<string, string> = {}
      const settings: ModSetting[] = []
      for (const rawLine of text.split('\n')) {
        const line = stripComment(rawLine).trim()
        if (!line.trim() || line.trimStart().startsWith('#')) continue
        const match = /^(\w+)\s*=\s*(.*?)\s*$/.exec(line)
        if (!match) throw new Error(`${id}: invalid manifest line ${line}`)
        if (match[1] !== 'setting') {
          if (fields[match[1]] !== undefined) throw new Error(`${id}: duplicate ${match[1]}`)
          fields[match[1]] = match[2]
          continue
        }
        const tokens = [...match[2].matchAll(/"([^"]*)"|(\S+)/g)].map((m) => m[1] ?? m[2])
        const [name, kind, value, label, ...rest] = tokens
        if (!name || !['toggle', 'choice', 'slider', 'action'].includes(kind) || !label)
          throw new Error(`${id}: invalid setting ${match[2]}`)
        const options: Record<string, string> = {}
        const prose: string[] = []
        for (const token of rest) {
          const option = /^(\w+)=(.*)$/.exec(token)
          if (option) options[option[1]] = option[2]
          else prose.push(token)
        }
        const choices = prose.find((text) => text.includes('|'))
        settings.push({
          name,
          kind,
          value,
          label,
          description: prose.find((text) => text !== choices) ?? '',
          labels: choices?.split('|') ?? [],
          options
        })
      }
      if (fields.id !== id || !/^[a-z][a-z0-9_]*$/.test(id)) throw new Error(`${id}: invalid id`)
      for (const key of ['name', 'description', 'version', 'author', 'adapter', 'default'])
        if (!fields[key]) throw new Error(`${id}: missing ${key}`)
      return { id, fields, settings }
    })
    .sort(
      (a, b) =>
        Number(a.fields.order ?? Number.MAX_SAFE_INTEGER) -
          Number(b.fields.order ?? Number.MAX_SAFE_INTEGER) || a.id.localeCompare(b.id)
    )
  validateManifests(mods)
  return mods
}

/** Resolve the existing numeric or named setting default used by validation and generation. */
export const defaultValue = (setting: ModSetting): number => {
  if (setting.kind === 'toggle') return setting.value === 'on' ? 1 : 0
  if (setting.kind === 'action') return 0
  const numeric = Number(setting.value)
  const value = Number.isNaN(numeric) ? setting.labels.indexOf(setting.value) : numeric
  if (value < 0 || !Number.isInteger(value)) throw new Error(`Invalid default: ${setting.name}`)
  return value
}

function validateManifests(mods: ModManifest[]): void {
  const fields = new Set([
    'id',
    'name',
    'description',
    'version',
    'author',
    'adapter',
    'default',
    'default_desktop',
    'default_android',
    'default_ios',
    'default_web',
    'order',
    'symbol',
    'script',
    'native_builtin',
    'requires',
    'network'
  ])
  const options = new Set(['min', 'max', 'step', 'unit', 'binding', 'legacy', 'symbol'])
  const symbols = new Set<string>()
  const keys = new Set<string>()
  for (const mod of mods) {
    if (mod.fields.network && mod.fields.network !== 'required')
      throw new Error(`${mod.id}: invalid network capability`)
    for (const key of Object.keys(mod.fields))
      if (!fields.has(key)) throw new Error(`${mod.id}: unknown field ${key}`)
    if (!['1', '2'].includes(mod.fields.adapter)) throw new Error(`${mod.id}: invalid adapter`)
    for (const key of Object.keys(mod.fields).filter(
      (key) => key === 'default' || key.startsWith('default_')
    ))
      if (!['on', 'off'].includes(mod.fields[key])) throw new Error(`${mod.id}: invalid ${key}`)
    if (
      mod.fields.order &&
      (!Number.isInteger(Number(mod.fields.order)) || Number(mod.fields.order) < 0)
    )
      throw new Error(`${mod.id}: invalid order`)
    if (mod.fields.native_builtin && mod.fields.native_builtin !== 'mod.c')
      throw new Error(`${mod.id}: native_builtin must be mod.c`)
    if (mod.fields.script && !/^[a-z][a-z0-9_]*\.lua$/.test(mod.fields.script))
      throw new Error(`${mod.id}: invalid script path`)
    const names = new Set<string>()
    for (const setting of mod.settings) {
      if (!/^[a-z][a-z0-9_]*$/.test(setting.name) || names.has(setting.name))
        throw new Error(`${mod.id}: invalid or duplicate setting ${setting.name}`)
      names.add(setting.name)
      for (const option of Object.keys(setting.options))
        if (!options.has(option)) throw new Error(`${mod.id}: unknown setting option ${option}`)
      if (setting.options.legacy && !/^[a-z][a-z0-9_]*$/.test(setting.options.legacy))
        throw new Error(`${mod.id}: invalid legacy key`)
      const key = setting.options.legacy ?? `${mod.id}.${setting.name}`
      if (keys.has(key)) throw new Error(`${mod.id}: duplicate profile key ${key}`)
      keys.add(key)
      if (setting.kind === 'toggle' && !['off', 'on'].includes(setting.value))
        throw new Error(`${mod.id}: invalid toggle default`)
      if (setting.kind === 'action' && setting.value !== '-')
        throw new Error(`${mod.id}: invalid action default`)
      const initial = defaultValue(setting)
      if (setting.kind === 'choice' && (!setting.labels.length || initial >= setting.labels.length))
        throw new Error(`${mod.id}: invalid choice default`)
      if (setting.kind === 'slider') {
        const [min, max, step] = ['min', 'max', 'step'].map((key) => Number(setting.options[key]))
        if (
          ![min, max, step].every(Number.isInteger) ||
          min < 0 ||
          max > 2147483647 ||
          min > max ||
          step < 1 ||
          initial < min ||
          initial > max ||
          (initial - min) % step !== 0
        )
          throw new Error(`${mod.id}: invalid slider range or default`)
      }
    }
    for (const symbol of [
      mod.fields.symbol,
      ...mod.settings.map((setting) => setting.options.symbol)
    ].filter(Boolean)) {
      if (!/^[A-Z][A-Z0-9_]*$/.test(symbol) || symbols.has(symbol))
        throw new Error(`${mod.id}: invalid or duplicate C symbol ${symbol}`)
      symbols.add(symbol)
    }
  }
  const byId = new Map(mods.map((mod) => [mod.id, mod]))
  const visited = new Set<string>()
  const visiting = new Set<string>()
  const visit = (id: string): void => {
    if (visited.has(id)) return
    if (visiting.has(id)) throw new Error(`${id}: dependency cycle`)
    const mod = byId.get(id)
    if (!mod) throw new Error(`${id}: unknown built-in dependency`)
    visiting.add(id)
    for (const required of (mod.fields.requires ?? '').split(/[\s,]+/).filter(Boolean))
      visit(required)
    visiting.delete(id)
    visited.add(id)
  }
  for (const mod of mods) visit(mod.id)
}
