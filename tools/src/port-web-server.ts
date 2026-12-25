/* a local static server for dist/port-web (127.0.0.1 only), used by port-web.ts serve and test. */
import { readFile } from 'node:fs/promises'
import { createServer, type Server } from 'node:http'
import type { AddressInfo } from 'node:net'
import { extname, join, normalize } from 'node:path'

const TYPES: Record<string, string> = {
  '.html': 'text/html',
  '.css': 'text/css',
  '.mjs': 'text/javascript',
  '.wasm': 'application/wasm',
  '.webmanifest': 'application/manifest+json',
  '.png': 'image/png',
  '.txt': 'text/plain'
}

export async function serve(
  directory: string,
  port: number
): Promise<{ server: Server; url: string }> {
  const server = createServer((request, response) => {
    let path: string
    try {
      path = normalize(decodeURIComponent(new URL(request.url ?? '/', 'http://x').pathname))
    } catch {
      response.writeHead(400).end()
      return
    }
    const file = join(directory, path.endsWith('/') ? `${path}index.html` : path)
    readFile(file).then(
      (bytes) => {
        response.writeHead(200, {
          'Content-Type': TYPES[extname(file)] ?? 'application/octet-stream',
          'Cache-Control': 'no-cache'
        })
        response.end(bytes)
      },
      () => response.writeHead(404).end()
    )
  })
  await new Promise<void>((ready, fail) => {
    server.once('error', fail)
    server.listen(port, '127.0.0.1', ready)
  })
  return { server, url: `http://127.0.0.1:${String((server.address() as AddressInfo).port)}/` }
}
