# Chroisen2R in a browser

The same game code as the desktop and Android ports, compiled to WebAssembly with Emscripten (SDL3, WebGL). The
player chooses their own Chroisen 2 1.0.6 APK in the page. It stays in that browser. The page sends nothing
anywhere, and no game file is part of the build.

```sh
node --import tsx tools/src/port-web.ts build --jobs 4    # dist/port-web, static files
node --import tsx tools/src/port-web.ts serve             # http://127.0.0.1:4174
node --import tsx tools/src/port-web.ts replay [--compare out/port/replay-x64/replay.json]   # wasm engine in Node
node --import tsx tools/src/port-web.ts test [--touch|--webkit] [--quick]   # headless browser: import, new game, save, reload
```

The first build downloads a pinned Emscripten into `out/web-toolchain/`. It needs the matched objects in
`out/relink/units` (to choose one definition per function) and the NDK's `jni.h`, like the other ports. `test` needs
Playwright's Chromium, or another Chromium named in `C2R_CHROMIUM` (`--webkit`: Playwright's WebKit, or
`C2R_WEBKIT`), and the APK in `inputs/original/`.

## Hosting

Copy `dist/port-web` to any static web server. Use https (or localhost), because the browser features the page needs
are off on plain http. Serve `.wasm` as `application/wasm`. No special headers are needed.

## How it works

- `web-main.c`: entry point. The game's loop is ordinary blocking C, so its two waits hand control back to the
  browser through Asyncify. Only the eight functions that can be on the stack at that moment are instrumented.
- `app.mjs`, `store.mjs`: choose, check and keep the APK (IndexedDB), start the engine, one playing tab at a time.
- Saves are files in `/data/saves`, kept in IndexedDB after every write. The in-game Saves page downloads and reads
  save ZIPs. Clearing the site's data deletes the saves, so export them now and then.
- `tools/src/wasm-object.ts` does what objcopy does for the other ports. Wasm also checks each call's signature, so calls
  that pass fewer arguments than the function reads go through generated adapters (a missing argument is 0).

## Known gaps

- Needs a connection each time it opens (there is no offline worker).
- To leave a game for the start page, reload.
- Sound uses the older ScriptProcessor path of SDL 3.2, which browsers mark as deprecated.
- Tested in Chromium and in Playwright's WebKit (Safari's engine), not in Safari itself or Firefox.
