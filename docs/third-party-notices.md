# third-party code

the [MIT license](../LICENSE) doesn't cover anything on this page. each part keeps its own license.

## in this repo

| what                                                                                            | where                                                               | license                                                                                         | text                                                                           |
| ----------------------------------------------------------------------------------------------- | ------------------------------------------------------------------- | ----------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------ |
| Lua 5.4.8                                                                                       | `third_party/lua/`                                                  | MIT, Lua.org, PUC-Rio                                                                           | `third_party/lua/LICENSE`                                                      |
| libgcc from GCC 4.8.3                                                                           | `decomp/libgcc/`                                                    | GPL 3 or later with the GCC Runtime Library Exception 3.1; parts of two files LGPL 2.1 or later | [decomp/libgcc/README.md](../decomp/libgcc/README.md)                          |
| zlib 1.2.3                                                                                      | `decomp/module-28/zlib/`                                            | zlib, Jean-loup Gailly and Mark Adler                                                           | `decomp/module-28/zlib/zlib.h`, [changes](../decomp/module-28/zlib/CHANGES.md) |
| libpng 1.2.24: the game's library has a cut-down copy, rebuilt here as C (32 `png_*` functions) | `png_*` in `decomp/module-18/`, `module-16/` and four other folders | libpng license, Glenn Randers-Pehrson and the libpng authors                                    | `third_party/licenses/libpng-1.2.24-LICENSE.txt`                               |
| microui                                                                                         | `port/launcher/third_party/microui/`                                | MIT, rxi                                                                                        | `port/launcher/third_party/microui/LICENSE`                                    |
| Phosphor Icons 2.1.1 (also drawn into `port/launcher/icons.png`)                                | `port/launcher/third_party/phosphor/`                               | MIT, Phosphor Icons                                                                             | `port/launcher/third_party/phosphor/LICENSE`                                   |
| Noto Sans Regular and Bold 2.015                                                                | `port/launcher/fonts/`                                              | SIL Open Font License 1.1                                                                       | `port/launcher/fonts/OFL.txt`                                                  |
| Cinzel Decorative Regular                                                                       | `port/launcher/fonts/`                                              | SIL Open Font License 1.1                                                                       | `port/launcher/fonts/OFL.txt`                                                  |

the other launcher pictures were made for this project: `port/launcher/regalia.svg` and `port/launcher/veil.svg` are drawings (the PNG files are rendered from them), and `port/launcher/chroisen2r.png` is the project's own mark with its name set in Cinzel Decorative. none of them comes from the game.

## linked by the build, not in this repo

| what                                  | used by           | license                                             | text in `third_party/licenses/` |
| ------------------------------------- | ----------------- | --------------------------------------------------- | ------------------------------- |
| SDL3, FreeType, zlib from your system | the PC build      | zlib; FreeType License or GPL 2; zlib               | your distribution's copies      |
| SDL2 2.32.10                          | the Android build | zlib, with HIDAPI and yuv2rgb under their own terms | `SDL2-2.32.10-*`                |
| FreeType 2.13.3                       | the Android build | FreeType License or GPL 2; contains zlib 1.3        | `FreeType-2.13.3-*`             |
| GNU libiconv 1.18                     | the Android build | LGPL 2.1 or later                                   | `libiconv-1.18-LICENSE.txt`     |
| Android NDK 27.2.12479018 runtime     | the Android build | Apache 2.0 with LLVM exception and others           | `NDK-27.2.12479018-NOTICE.txt`  |
| Emscripten 4.0.15 runtime | the web build | MIT or University of Illinois/NCSA, parts under their own terms | `Emscripten-4.0.15-*` |
| SDL3, FreeType, zlib from Emscripten | the web build | zlib; FreeType License; zlib | copied next to the built page, in `licenses/` |
| SDL 3.4.22, FreeType 2.13.3 | the iOS build | zlib; FreeType License | inside the archives the build downloads |

if you hand out a program you built, include the texts for what's inside it.

## not covered by anything here

The Chronicles of Chroisen 2, its name, art, sound, text and code belong to their owners. `decomp/` was reconstructed from that game, and a short text or number table in it can be the original's, because the bytes can't match without them. no license is granted for it. see [decomp/README.md](../decomp/README.md).
