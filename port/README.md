# port: the original code, running natively

this builds the C in `decomp/` as a normal program for your PC, and as an Android app in `android/`. it compiles the same files as the byte check, with `-DC2R_PORT=1` on top ([what that switches on](../decomp/README.md#port-only-parts)). everything here stands in for what the game had around it back then: the Android activity, the Java side and the old server.

[docs/building.md](../docs/building.md) lists what you need. run `pnpm decomp:setup` and `pnpm decomp:verify` first.

```sh
pnpm port:build                       # out/port/release/chroisen2-port (32-bit)
pnpm port:replay                      # new game, opening, save, fresh start, load, without a window
pnpm port:run                         # the launcher
pnpm port:build --arch x86_64         # 64-bit
pnpm port:replay --arch x86_64
```

## folders

- `host/`: the program around the game: APK reader, text, window, sound, input, settings and the stand-in for the old server
- `port/recovered/`: two small pieces rebuilt from the original: how it drew text, and where the touch buttons sit. no license, like `decomp/`
- `input/`: controller buttons
- `launcher/`: the start window that asks for your APK and checks it
- `app/`: the menus: mods, saves, controls and backups
- `mods/`: the mod loader and its hooks ([mods/README.md](mods/README.md))
- `lua/`: how the Lua in `third_party/` is compiled
- `android/`: the Android app ([android/README.md](android/README.md))
- `web/`: the web page around the same code
- `ios/`: the iOS app
- `shared/`: touch controls the web and iOS builds share
- `replays/`: scripted runs. `m1-new-game.txt` and `m1-reload.txt` are what `pnpm port:replay` plays

## options

with no options the program opens the launcher. the ones you'll want:

| option                                     | what it does                                                 |
| ------------------------------------------ | ------------------------------------------------------------ |
| `--apk FILE`                               | your 1.0.6 APK                                               |
| `--saves DIR`                              | where saves go                                               |
| `--window WxH`, `--fullscreen`             | window size                                                  |
| `--scale-mode letterbox\|integer\|stretch` | how the picture fills the window                             |
| `--volume M[,E]`                           | music and effects volume                                     |
| `--bindings FILE`                          | your own keys and buttons                                    |
| `--mod K=V`, `--no-mods`                   | turn a mod on or off for this run, or all of them off        |
| `--headless`, `--script FILE`              | play a script without a window, on a clock that never varies |
| `--testapi`                                | print the game state as JSON in script runs                  |

## how ARM code runs on a PC

most of the game is plain C that works the same anywhere. a few places relied on 32-bit ARM: a 64-bit argument laid out differently, and functions that return `char` or `short` while the caller reads the whole register. the build fixes these in the compiled objects, never in the source, and checks each fix against the debug info so an outdated one is reported.
