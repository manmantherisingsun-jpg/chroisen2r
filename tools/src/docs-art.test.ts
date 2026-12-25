import assert from 'node:assert/strict'
import { readFileSync } from 'node:fs'
import { join, resolve } from 'node:path'
import { test } from 'node:test'
import { pictures, readFunctions, treemap } from './docs-art.js'

const root = resolve(import.meta.dirname, '../..')
const read = (path: string): string => readFileSync(join(root, path), 'utf8')

await test('the pictures match decomp/status.json (if not, run pnpm docs:art)', () => {
  for (const [name, text] of pictures(read('decomp/status.json')))
    assert.ok(read(`docs/art/${name}`) === text, `docs/art/${name} is out of date`)
})

await test('the numbers in the README match decomp/status.json', () => {
  const functions = readFunctions(read('decomp/status.json'))
  const readme = read('README.md')
  for (const [square, kind] of [
    ['🟦', 'c'],
    ['🟩', 'assembly'],
    ['🟧', 'pending']
  ]) {
    const count = functions.filter((fn) => fn.kind === kind).length.toLocaleString('en-US')
    assert.match(readme, new RegExp(`\\| ${square}\\s*\\|\\s*${count} \\|`, 'u'))
  }
  assert.ok(readme.includes(`that sky has ${functions.length.toLocaleString('en-US')} stars`))
})

await test('the map gives every function its share and stays inside the frame', () => {
  const sizes = [600, 300, 60, 30, 9, 1]
  const boxes = treemap(sizes, { x: 0, y: 0, w: 100, h: 50 })
  for (const [index, box] of boxes.entries()) {
    assert.ok(Math.abs(box.w * box.h - sizes[index] * 5) < 1e-6)
    assert.ok(box.x >= 0 && box.y >= 0 && box.x + box.w <= 100.001 && box.y + box.h <= 50.001)
  }
})
