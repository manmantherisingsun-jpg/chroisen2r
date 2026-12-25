/*
 * `pnpm docs:art` draws the pictures in docs/art/: the banner, the progress map and the diagram.
 *
 * Everything is drawn here from scratch. No picture, font or colour comes from the game. The
 * numbers come from decomp/status.json, so the pictures can't claim more than the byte check does.
 * The banner's sky has one star per function, in the order the functions have in the library.
 */
import { mkdirSync, readFileSync, writeFileSync } from 'node:fs'
import { join, resolve } from 'node:path'

const root = resolve(import.meta.dirname, '../..')
const outDir = join(root, 'docs/art')

type Kind = 'c' | 'assembly' | 'pending'
interface Fn {
  name: string
  size: number
  address: number
  folder: string
  kind: Kind
}
interface Status {
  bytesExact: { functions: number; catalogFunctions: number }
  codeRules: {
    matched: number
    originalAssemblyFunctions: string[]
    pending: { function: string }[]
  }
  functions: { name: string; address: string; status: string; size: number; source: string }[]
}

export function readFunctions(statusText: string): Fn[] {
  const status = JSON.parse(statusText) as Status
  const assembly = new Set(status.codeRules.originalAssemblyFunctions)
  const pending = new Set(status.codeRules.pending.map((row) => row.function))
  const functions = status.functions.map((row): Fn => {
    if (row.status !== 'exact') throw new Error(`${row.name} is ${row.status}, not exact`)
    return {
      name: row.name,
      size: row.size,
      address: Number(row.address),
      folder: row.source.split('/')[1],
      kind: assembly.has(row.name) ? 'assembly' : pending.has(row.name) ? 'pending' : 'c'
    }
  })
  const plain = functions.filter((fn) => fn.kind === 'c').length
  if (functions.length !== status.bytesExact.catalogFunctions || plain !== status.codeRules.matched)
    throw new Error('decomp/status.json does not add up')
  return functions.sort((a, b) => a.address - b.address)
}

const n = (value: number): string => value.toLocaleString('en-US')
const count = (functions: Fn[], kind: Kind): number =>
  functions.filter((fn) => fn.kind === kind).length

// ---------------------------------------------------------------------------------- pixels

/** A small canvas of colour names that turns into one SVG path per colour. */
class Pixels {
  private readonly cells: (string | undefined)[]
  constructor(
    readonly width: number,
    readonly height: number
  ) {
    this.cells = Array.from({ length: width * height })
  }
  set(x: number, y: number, colour: string): void {
    if (x >= 0 && y >= 0 && x < this.width && y < this.height)
      this.cells[y * this.width + x] = colour
  }
  get(x: number, y: number): string | undefined {
    return x >= 0 && x < this.width ? this.cells[y * this.width + x] : undefined
  }
  rect(x: number, y: number, w: number, h: number, colour: string): void {
    for (let row = y; row < y + h; row++)
      for (let column = x; column < x + w; column++) this.set(column, row, colour)
  }
  /** Draw rows of text where every character names a colour; '.' is empty. */
  sprite(x: number, y: number, rows: string[], colours: Record<string, string>, scale = 1): void {
    for (const [row, line] of rows.entries())
      for (const [column, key] of [...line].entries())
        if (key !== '.' && key !== ' ')
          this.rect(x + column * scale, y + row * scale, scale, scale, colours[key])
  }
  svg(): string {
    const paths = new Map<string, string>()
    for (let y = 0; y < this.height; y++)
      for (let x = 0; x < this.width; ) {
        const colour = this.get(x, y)
        let end = x + 1
        while (end < this.width && this.get(end, y) === colour) end++
        if (colour)
          paths.set(colour, `${paths.get(colour) ?? ''}M${x} ${y}h${end - x}v1h${x - end}z`)
        x = end
      }
    return [...paths].map(([colour, path]) => `<path fill="${colour}" d="${path}"/>`).join('\n')
  }
}

/** Steady pseudo-random numbers, so the picture is the same on every run. */
function noise(seed: number): () => number {
  let state = seed
  return () => {
    state = (Math.imul(state, 1664525) + 1013904223) >>> 0
    return ((state >>> 8) & 0xffff) / 0x10000
  }
}

// Our own letters: thick stems, thin joins, little feet.
const letters: Record<string, string[]> = {
  c: ['..####.', '.##..##', '##....#', '##.....', '##.....', '##....#', '.##..##', '..####.'],
  h: [
    '###.....',
    '.##.....',
    '.##.....',
    '.##.....',
    '.##.###.',
    '.###.##.',
    '.##..##.',
    '.##..##.',
    '.##..##.',
    '.##..##.',
    '.##..##.',
    '####.###'
  ],
  r: ['###.###', '.###.##', '.##....', '.##....', '.##....', '.##....', '.##....', '####...'],
  o: [
    '..####..',
    '.##..##.',
    '##....##',
    '##....##',
    '##....##',
    '##....##',
    '.##..##.',
    '..####..'
  ],
  i: [
    '.##.',
    '.##.',
    '....',
    '....',
    '###.',
    '.##.',
    '.##.',
    '.##.',
    '.##.',
    '.##.',
    '.##.',
    '####'
  ],
  s: ['.#####', '##...#', '##....', '#####.', '.#####', '....##', '#...##', '#####.'],
  e: ['..####.', '.##..##', '##...##', '#######', '##.....', '##....#', '.##..##', '..####.'],
  n: [
    '###.###.',
    '.###.##.',
    '.##..##.',
    '.##..##.',
    '.##..##.',
    '.##..##.',
    '.##..##.',
    '####.###'
  ],
  2: [
    '..#####.',
    '.##...##',
    '##....##',
    '......##',
    '.....##.',
    '....##..',
    '...##...',
    '..##....',
    '.##.....',
    '##.....#',
    '########',
    '########'
  ]
}
const wordRows = 12

function word(pixels: Pixels, text: string, left: number, top: number, scale: number): void {
  const draw = (dx: number, dy: number, colour: (glyph: string) => string): void => {
    let x = left
    for (const [index, glyph] of [...text].entries()) {
      const rows = letters[glyph]
      const y = top + (wordRows - rows.length) * scale
      const own = colour(index >= text.length - 2 ? 'tail' : 'name')
      pixels.sprite(x + dx, y + dy, rows, { '#': own }, scale)
      x += (rows[0].length + 1) * scale
    }
  }
  draw(scale / 2, scale / 2, () => '#0a0f22')
  draw(0, 0, (part) => (part === 'tail' ? '#ff9d5c' : '#fbf1dc'))
}

// ---------------------------------------------------------------------------------- banner

const sky = [
  '#0b1128',
  '#0e1531',
  '#121b3b',
  '#182346',
  '#212b50',
  '#2e3359',
  '#403b60',
  '#594464',
  '#784f64',
  '#9c5d60',
  '#c1705a',
  '#e08a58',
  '#f3a964'
]
const hero = [
  '....hhh.....',
  '...hhhhh....',
  '...hffff....',
  '...hffff...s',
  '....fff...s.',
  '...ccccc.s..',
  '..rccccca...',
  '..rrccccaa..',
  '.rrrbbbb....',
  '.rrrcccc....',
  '.rrrcccc....',
  'rrrrcccc....',
  'rrr.cc.cc...',
  'rr..ll.ll...',
  '....ll.ll...',
  '....ll.ll...',
  '...lll.lll..'
]
const heroColours = {
  h: '#2a1d2b',
  f: '#f0c39c',
  c: '#3d6f8f',
  a: '#f0c39c',
  b: '#d9a441',
  r: '#b8323f',
  l: '#241a2a',
  s: '#dff7f2'
}

interface Scene {
  width: number
  height: number
  wordLeft: number
  wordTop: number
  wordScale: number
  phoneLeft: number
  /** Height of the land above the bottom edge. */
  land: number
}

/** An old phone standing in the hills like a ruin, someone in front of it, and all the stars. */
function scene(functions: Fn[], view: Scene): string {
  const { width, height } = view
  const land = new Pixels(width, height)
  const horizon = height - view.land
  const ridge = (base: number, waves: [number, number, number][], colour: string): number[] =>
    Array.from({ length: width }, (_, x) => {
      const y = Math.round(
        base +
          waves.reduce((sum, [size, step, shift]) => sum + size * Math.sin(x / step + shift), 0)
      )
      land.rect(x, y, 1, height - y, colour)
      return y
    })
  ridge(
    horizon - 14,
    [
      [13, 71, 0.4],
      [6, 23, 1.2],
      [2, 7, 0]
    ],
    '#4a3a59'
  )
  ridge(
    horizon + 2,
    [
      [9, 53, 2.6],
      [4, 17, 0.3],
      [1, 5, 0]
    ],
    '#2f2b49'
  )
  const front = ridge(
    horizon + 24,
    [
      [5, 90, 1.9],
      [2, 31, 0]
    ],
    '#15182f'
  )

  // Pines on the front hill, thinner near the phone.
  const random = noise(2013)
  for (let x = 4; x < width; x += 5 + Math.floor(random() * 13)) {
    if (x > view.phoneLeft - 74 && x < view.phoneLeft + 84) continue
    const tall = 9 + Math.floor(random() * 15)
    for (let row = 0; row < tall; row++) {
      const half = Math.floor(((row % 5) + row / 2.2) / 2.2)
      land.rect(x - half, front[x] - tall + row + 2, half * 2 + 1, 1, '#15182f')
    }
  }

  // The phone: an old shape, three buttons under the screen, sunk a little into the ground.
  const phone = { x: view.phoneLeft, w: 62, h: 112 }
  const ground = front[phone.x + 30] + 6
  const top = ground - phone.h
  for (let row = 0; row < phone.h; row++) {
    const corner = row < 5 ? [5, 3, 2, 1, 1][row] : 0
    land.rect(phone.x + corner, top + row, phone.w - corner * 2, 1, '#0b0d1b')
  }
  land.rect(phone.x + 1, top + 6, 1, phone.h - 6, '#2a2d49')
  land.rect(phone.x + 25, top + 5, 12, 1, '#3b3f5e')
  const screen = { x: phone.x + 5, y: top + 11, w: phone.w - 10, h: 78 }
  land.rect(screen.x, screen.y, screen.w, screen.h, '#cdf5e6')
  land.rect(screen.x, screen.y, screen.w, 6, '#8fd9cb')
  // Lines of code on the screen: indent, then bars.
  const code: [number, string][][] = [
    [
      [0, '#1f6f78'],
      [10, ''],
      [2, '#c2454f'],
      [16, '']
    ],
    [
      [4, ''],
      [8, '#c2454f'],
      [2, ''],
      [14, '#1f6f78']
    ],
    [
      [8, ''],
      [18, '#2d3a63'],
      [2, ''],
      [6, '#d98032']
    ],
    [
      [8, ''],
      [10, '#1f6f78'],
      [2, ''],
      [18, '#2d3a63']
    ],
    [
      [4, ''],
      [8, '#c2454f']
    ],
    [
      [8, ''],
      [18, '#2d3a63'],
      [2, ''],
      [4, '#d98032']
    ],
    [
      [0, ''],
      [3, '#2d3a63']
    ],
    [],
    [
      [0, ''],
      [10, '#c2454f'],
      [2, ''],
      [22, '#1f6f78']
    ],
    [
      [4, ''],
      [14, '#2d3a63'],
      [2, ''],
      [12, '#d98032']
    ],
    [
      [4, ''],
      [10, '#c2454f'],
      [2, ''],
      [10, '#2d3a63']
    ]
  ]
  code[0] = [
    [0, ''],
    [10, '#c2454f'],
    [2, ''],
    [20, '#1f6f78']
  ]
  for (const [row, bars] of code.entries()) {
    let x = screen.x + 4
    for (const [length, colour] of bars) {
      if (colour) land.rect(x, screen.y + 11 + row * 6, length, 2, colour)
      x += length
    }
  }
  const buttons = screen.y + screen.h + 5
  land.rect(phone.x + 12, buttons, 6, 2, '#5f8f95')
  land.rect(phone.x + 28, buttons - 1, 6, 4, '#8fd9cb')
  land.rect(phone.x + 44, buttons, 6, 2, '#5f8f95')

  // Grass in front of the phone, lit by the screen.
  for (let x = phone.x - 64; x < phone.x + phone.w + 26; x++) {
    const y = front[x]
    const reach = x < phone.x ? (phone.x - x) / 64 : Math.max(0, (x - phone.x - phone.w) / 26)
    const blade = Math.floor(random() * 4 * (1 - reach))
    if (blade) land.rect(x, y + 3 - blade, 1, blade + 1, reach < 0.45 ? '#3f7a78' : '#2a4a5c')
    land.rect(x, y + 4, 1, height, '#15182f')
    if (random() > 0.55 + reach / 2) land.set(x, y + 6 + Math.floor(random() * 7), '#2a4a5c')
  }
  const heroX = phone.x - 40
  land.sprite(heroX, front[heroX + 6] - hero.length * 2 + 5, hero, heroColours, 2)

  const name = new Pixels(width, height)
  word(name, 'chroisen2r', view.wordLeft, view.wordTop, view.wordScale)

  // One star per function. Left to right is the order in the library; brighter means bigger.
  const stars = new Pixels(width, height)
  const free = (x: number, y: number, size: number): boolean => {
    for (let dy = -size - 1; dy <= size + 1; dy++)
      for (let dx = -size - 1; dx <= size + 1; dx++)
        if (land.get(x + dx, y + dy) || name.get(x + dx, y + dy) || stars.get(x + dx, y + dy))
          return false
    return x - size > 1 && y - size > 1 && x + size < width - 2 && y + size < height
  }
  const tint: Record<Kind, [string, string]> = {
    c: ['#e9ecf5', '#8d9ac4'],
    assembly: ['#7fe3d0', '#4fa9a6'],
    pending: ['#ffa765', '#ffa765']
  }
  let placed = 0
  const special: string[] = []
  // Big ones first, so they find room.
  const order = functions.map((fn, index) => ({ fn, index })).sort((a, b) => b.fn.size - a.fn.size)
  for (const { fn, index } of order) {
    const size = fn.kind === 'pending' || fn.size > 3000 ? 2 : fn.size > 900 ? 1 : 0
    const place = noise(fn.address * 7 + 11)
    let spot: [number, number] | undefined
    for (let attempt = 0; !spot; attempt++) {
      if (attempt > 4000) throw new Error(`No room in the sky for ${fn.name}`)
      const spread = 3 + attempt / 12
      const x = Math.round(
        3 + ((width - 6) * index) / functions.length + (place() - 0.5) * spread * 2
      )
      // Two thirds of the stars sit in a slanted band, like the Milky Way.
      const band = height * (0.62 - (0.5 * x) / width)
      const away = (place() + place() + place() - 1.5) * height * 0.42
      const y = Math.round(place() < 0.66 ? band + away : place() * horizon)
      if (free(x, y, size)) spot = [x, y]
    }
    const [x, y] = spot
    const [bright, dim] = tint[fn.kind]
    if (size === 0) stars.set(x, y, fn.size > 260 || fn.kind !== 'c' ? bright : dim)
    else {
      stars.rect(x - size, y, size * 2 + 1, 1, size === 2 ? bright : dim)
      stars.rect(x, y - size, 1, size * 2 + 1, size === 2 ? bright : dim)
      stars.set(x, y, bright)
      if (size === 2) special.push(`${x} ${y}`)
    }
    placed++
  }
  if (placed !== functions.length) throw new Error('A star is missing')

  const bands = sky
    .map((colour, index) => {
      // Narrow bands near the horizon, wide ones above.
      const at = (step: number): number =>
        Math.round((horizon + 6) * (1 - (1 - step / sky.length) ** 1.9))
      return `<rect y="${at(index)}" width="${width}" height="${height - at(index)}" fill="${colour}"/>`
    })
    .join('')
  const glow = { x: phone.x + phone.w / 2, y: screen.y + screen.h / 2 }
  return `${bands}
${stars.svg()}
<g class="twinkle" fill="#fff">${special.map((at, index) => `<path style="animation-delay:-${((index * 1.7) % 6).toFixed(1)}s" d="M${at}h1v1h-1z"/>`).join('')}</g>
<circle cx="${glow.x}" cy="${glow.y}" r="118" fill="url(#glow)"/>
${land.svg()}
${name.svg()}`
}

const sceneDefs = `<defs><radialGradient id="glow"><stop stop-color="#a9f0e0" stop-opacity=".42"/><stop offset=".45" stop-color="#7fcfca" stop-opacity=".14"/><stop offset="1" stop-color="#7fcfca" stop-opacity="0"/></radialGradient><clipPath id="edge"><rect width="640" height="200" rx="5"/></clipPath></defs>
<style>.twinkle path{animation:t 6s steps(6) infinite}@keyframes t{50%{opacity:.15}}@media(prefers-reduced-motion:reduce){.twinkle path{animation:none}}</style>`

export function banner(functions: Fn[]): string {
  const drawn = scene(functions, {
    width: 640,
    height: 200,
    wordLeft: 38,
    wordTop: 44,
    wordScale: 5,
    phoneLeft: 528,
    land: 58
  })
  return `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 640 200" width="1280" height="400" shape-rendering="crispEdges" role="img" aria-label="chroisen2r. A night sky with ${n(functions.length)} stars over hills, and a small traveller in front of an old phone that stands there like a ruin.">
${sceneDefs}
<g clip-path="url(#edge)">
${drawn}
</g>
</svg>
`
}

/** The picture GitHub shows when someone shares the link (1280x640; upload the PNG in Settings). */
export function socialPreview(functions: Fn[]): string {
  const drawn = scene(functions, {
    width: 640,
    height: 320,
    wordLeft: 38,
    wordTop: 66,
    wordScale: 5,
    phoneLeft: 528,
    land: 72
  })
  const line = (y: number, text: string): string =>
    `<text x="39" y="${y}" fill="#fbf1dc">${text}</text>`
  return `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 640 320" width="1280" height="640" shape-rendering="crispEdges">
${sceneDefs.replace(/<style>.*<\/style>/, '')}
${drawn}
<g font-family="'Noto Sans',sans-serif" font-size="17" font-weight="600" stroke="#101734" stroke-width="5" paint-order="stroke" stroke-linejoin="round">${line(160, 'an old Android RPG as readable C.')}${line(184, 'it rebuilds byte for byte, and it runs.')}</g>
</svg>
`
}

// ---------------------------------------------------------------------------------- progress

interface Box {
  x: number
  y: number
  w: number
  h: number
}

/** Squarified treemap: boxes with areas in proportion to `sizes`, kept close to square. */
export function treemap(sizes: number[], area: Box): Box[] {
  const total = sizes.reduce((a, b) => a + b, 0)
  const scale = (area.w * area.h) / total
  const order = sizes.map((size, index) => ({ size: size * scale, index }))
  order.sort((a, b) => b.size - a.size)
  const result: Box[] = Array.from({ length: sizes.length })
  let { x, y, w, h } = area
  const worst = (row: { size: number }[], side: number): number => {
    const sum = row.reduce((a, b) => a + b.size, 0)
    return Math.max(
      (side * side * row[0].size) / (sum * sum),
      (sum * sum) / (side * side * row[row.length - 1].size)
    )
  }
  for (let start = 0; start < order.length; ) {
    const side = Math.min(w, h)
    let end = start + 1
    while (
      end < order.length &&
      worst(order.slice(start, end + 1), side) <= worst(order.slice(start, end), side)
    )
      end++
    const row = order.slice(start, end)
    const thick = row.reduce((a, b) => a + b.size, 0) / side
    let along = 0
    for (const item of row) {
      const length = item.size / thick
      result[item.index] =
        w >= h ? { x, y: y + along, w: thick, h: length } : { x: x + along, y, w: length, h: thick }
      along += length
    }
    if (w >= h) {
      x += thick
      w -= thick
    } else {
      y += thick
      h -= thick
    }
    start = end
  }
  return result
}

interface Theme {
  page: string
  ink: string
  soft: string
  line: string
  panel: string
  kinds: Record<Kind, string>
}
const themes: Record<'light' | 'dark', Theme> = {
  light: {
    page: '#ffffff',
    ink: '#1f2328',
    soft: '#59636e',
    line: '#8c959f',
    panel: '#f6f8fa',
    kinds: { c: '#257de0', assembly: '#00b894', pending: '#f47230' }
  },
  dark: {
    page: '#0d1117',
    ink: '#f0f6fc',
    soft: '#9198a1',
    line: '#6e7681',
    panel: '#151b23',
    kinds: { c: '#338ced', assembly: '#00a888', pending: '#e76624' }
  }
}

export function progress(functions: Fn[], theme: Theme): string {
  const folders = [...new Set(functions.map((fn) => fn.folder))]
  const groups = folders.map((folder) => functions.filter((fn) => fn.folder === folder))
  const sum = (group: Fn[]): number => group.reduce((a, b) => a + b.size, 0)
  const boxes = treemap(groups.map(sum), { x: 0, y: 0, w: 1000, h: 440 })
  const paths: Record<Kind, string> = { c: '', assembly: '', pending: '' }
  const f = (value: number): string => String(Math.round(value * 10) / 10)
  let drawn = 0
  for (const [index, group] of groups.entries()) {
    const outer = boxes[index]
    const inner = { x: outer.x + 2, y: outer.y + 2, w: outer.w - 4, h: outer.h - 4 }
    for (const [cell, box] of treemap(
      group.map((fn) => fn.size),
      inner
    ).entries()) {
      // A hair of background between functions, less when the box itself is tiny.
      const gap = Math.min(1, box.w / 4, box.h / 4)
      paths[group[cell].kind] +=
        `M${f(box.x)} ${f(box.y)}h${f(box.w - gap)}v${f(box.h - gap)}h-${f(box.w - gap)}z`
      drawn++
    }
  }
  if (drawn !== functions.length) throw new Error('A function is missing from the map')
  const kinds = Object.keys(paths) as Kind[]
  return `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 1000 440" width="1000" height="440" role="img" aria-label="Map of all ${n(functions.length)} functions, sized by bytes. ${n(count(functions, 'c'))} are readable C, ${count(functions, 'assembly')} are GCC's own assembly and ${count(functions, 'pending')} still break one of our code rules.">
${kinds.map((kind) => `<path fill="${theme.kinds[kind]}" d="${paths[kind]}"/>`).join('\n')}
</svg>
`
}

// ---------------------------------------------------------------------------------- diagram

export function diagram(functions: Fn[], theme: Theme): string {
  // Blue outline: a folder in the repo. No outline: what comes out of it. Dashed: yours.
  const box = (
    [x, y, w, h]: [number, number, number, number],
    title: string,
    lines: string[],
    style: 'folder' | 'result' | 'yours'
  ): string => {
    const edge = {
      folder: ` stroke="${theme.kinds.c}" stroke-width="2"`,
      result: '',
      yours: ` stroke="${theme.line}" stroke-width="2" stroke-dasharray="7 5"`
    }[style]
    const middle = x + w / 2
    const first = y + (h - 26 - lines.length * 21) / 2 + 20
    const texts = lines.map(
      (line, index) => `<text x="${middle}" y="${first + 23 + index * 21}" class="s">${line}</text>`
    )
    return `<rect x="${x}" y="${y}" width="${w}" height="${h}" rx="8" fill="${theme.panel}"${edge}/>
<text x="${middle}" y="${first}" class="t${style === 'folder' ? ' m' : ''}">${title}</text>
${texts.join('\n')}`
  }
  const arrow = (path: string): string =>
    `<path d="${path}" fill="none" stroke="${theme.line}" stroke-width="2" marker-end="url(#a)"/>`
  const label = (x: number, y: number, text: string, anchor: 'start' | 'middle' | 'end'): string =>
    `<text x="${x}" y="${y}" class="s" style="text-anchor:${anchor}">${text}</text>`
  return `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 800 496" width="800" height="496" role="img" aria-label="How the pieces fit. decomp holds the game as C. Compiled with the original compiler it gives the same library as the one in your APK. The port runs the same C, reads art, sound and text from your APK, asks mods through hooks, and runs on PC, Android, the web and the iOS simulator.">
<defs><marker id="a" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="8" markerHeight="8" orient="auto-start-reverse"><path d="M0 0 10 5 0 10z" fill="${theme.line}"/></marker></defs>
<style>text{font-family:system-ui,-apple-system,"Segoe UI","Noto Sans",sans-serif;text-anchor:middle}.m{font-family:ui-monospace,Menlo,Consolas,monospace}.t{font-size:20px;font-weight:600;fill:${theme.ink}}.s{font-size:16px;fill:${theme.soft}}</style>
${box([250, 10, 330, 84], 'decomp/', [`the game as C, ${n(functions.length)} functions`], 'folder')}
${arrow('M300 96V138H160V178')}
${label(230, 129, 'compile', 'middle')}
${arrow('M480 96V178')}
${label(492, 143, 'compile', 'start')}
${box([10, 182, 300, 106], 'the same library', ['built with the same compiler,', 'identical to the last byte'], 'result')}
${box([360, 182, 240, 106], 'port/', ['window, sound, input,', 'launcher, menus'], 'folder')}
${box([670, 182, 120, 106], 'mods/', ['optional'], 'folder')}
${arrow('M668 235H605')}
${label(637, 224, 'hooks', 'middle')}
${arrow('M160 400V293')}
${label(172, 351, 'compare', 'start')}
${arrow('M340 400V346H420V293')}
${label(332, 336, 'art, sound', 'end')}
${arrow('M540 290V398')}
${label(552, 351, 'play', 'start')}
${box([10, 402, 380, 84], 'your own 1.0.6 APK', ['not in this repo'], 'yours')}
${box([450, 402, 340, 84], 'PC, Android, web', ['and the iOS simulator'], 'result')}
</svg>
`
}

export function pictures(statusText: string): Map<string, string> {
  const functions = readFunctions(statusText)
  return new Map([
    ['banner.svg', banner(functions)],
    ['progress-light.svg', progress(functions, themes.light)],
    ['progress-dark.svg', progress(functions, themes.dark)],
    ['how-it-fits-light.svg', diagram(functions, themes.light)],
    ['how-it-fits-dark.svg', diagram(functions, themes.dark)],
    ['social-preview.svg', socialPreview(functions)]
  ])
}

if (process.argv[1] === import.meta.filename) {
  mkdirSync(outDir, { recursive: true })
  for (const [name, text] of pictures(readFileSync(join(root, 'decomp/status.json'), 'utf8'))) {
    writeFileSync(join(outDir, name), text)
    console.log(`docs/art/${name} ${Math.ceil(text.length / 1024)} KB`)
  }
}
