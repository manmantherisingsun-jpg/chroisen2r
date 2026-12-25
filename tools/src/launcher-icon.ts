import { deflateSync } from 'node:zlib'

// Neutral geometric launcher mark authored here; no original artwork or fonts.
export function launcherIcon(size: number): Buffer {
  const raw = Buffer.alloc((size * 4 + 1) * size)
  for (let y = 0; y < size; y++)
    for (let x = 0; x < size; x++) {
      const mark =
        (x > size * 0.24 && x < size * 0.36 && y > size * 0.23 && y < size * 0.77) ||
        (x > size * 0.36 &&
          x < size * 0.7 &&
          ((y > size * 0.23 && y < size * 0.35) || (y > size * 0.45 && y < size * 0.57))) ||
        (x > size * 0.61 && x < size * 0.73 && y > size * 0.3 && y < size * 0.5) ||
        (y > size * 0.54 &&
          y < size * 0.77 &&
          Math.abs(x / size - (0.46 + (y / size - 0.54))) < 0.07)
      const at = y * (size * 4 + 1) + 1 + x * 4
      raw.set(mark ? [232, 195, 119, 255] : [20, 30, 40, 255], at)
    }
  const crc = (bytes: Buffer): number => {
    let value = 0xffffffff
    for (const byte of bytes) {
      value ^= byte
      for (let i = 0; i < 8; i++) value = (value >>> 1) ^ (value & 1 ? 0xedb88320 : 0)
    }
    return (value ^ 0xffffffff) >>> 0
  }
  const chunk = (name: string, bytes: Buffer): Buffer => {
    const data = Buffer.concat([Buffer.from(name), bytes])
    const result = Buffer.alloc(bytes.length + 12)
    result.writeUInt32BE(bytes.length)
    data.copy(result, 4)
    result.writeUInt32BE(crc(data), result.length - 4)
    return result
  }
  const header = Buffer.alloc(13)
  header.writeUInt32BE(size)
  header.writeUInt32BE(size, 4)
  header[8] = 8
  header[9] = 6
  return Buffer.concat([
    Buffer.from([137, 80, 78, 71, 13, 10, 26, 10]),
    chunk('IHDR', header),
    chunk('IDAT', deflateSync(raw)),
    chunk('IEND', Buffer.alloc(0))
  ])
}
