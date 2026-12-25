# how the byte check works

the game's logic lives in one native library, `libchroisen2native.so`, built with the Android NDK's GCC 4.8. `decomp/` has C source for all 1,432 functions in it. if we compile that source with the same compiler and get the same bytes, the source does what the original does.

## setup

`pnpm decomp:setup --apk FILE` copies the library out of your APK into `lib/` and checks its SHA-256 against `decomp/catalog.json`. it also gets two Google NDK archives into `out/downloads/`, or uses copies already there:

| archive                                  | used for                                                                       | SHA-256                                                            |
| ---------------------------------------- | ------------------------------------------------------------------------------ | ------------------------------------------------------------------ |
| `android-ndk32-r10-linux-x86_64.tar.bz2` | GCC 4.8 for ARM, the gold linker, objcopy and `libgcc.a`                       | `9d0b4aab6e3f34158a3698226ab7d6c8df4aa8c9cc5242da9b733ac1f988090e` |
| `android-ndk-r10e-linux-x86_64.bin`      | start files, stub libraries, headers, and the strip that gives the same layout | `102d6723f67ff1384330d12c45854315d6452d6510286f4e5891e00a5a8f1d5a` |

only the needed parts are unpacked, into `vendor/`. every tool is checked by SHA-256 again before it's used.

## the three steps

`pnpm decomp:verify` runs these in order:

1. **`pnpm decomp:score`** compiles every unit with the flags in `decomp/config.json` and compares each function with its slice of the original. it only counts as exact when the size, the ARM/Thumb mode and the SHA-256 are the same after resolving relocations. calls and data references have to point to the one place the original points to. anything it can't prove stays `near` or `unsupported`. results go to `out/decomp/status.json` and `out/decomp/scoreboard.md`.
2. **`pnpm decomp:relink`** links all units and data the way the original was linked, strips the result, and compares every section. the report is `out/relink/comparison.md`.
3. **`pnpm decomp:check`** reads both results. all 1,432 functions have to be exact, and the finished file has to be byte-identical to the original (681,236 bytes).

the first run takes a few minutes. later runs reuse unchanged objects from `out/decomp/cache/`.

## bytes and code rules

two numbers matter, and they aren't the same:

- **1,432 of 1,432** functions produce the original bytes.
- **1,368** of those also pass the code rules: no offset casts, no fake code, no assembly.

of the other 64, 58 are libgcc's own assembly, which was never C. the last 6 still break a rule; `codeRules` in `decomp/status.json` names them.

`FrameGoEntitys` is one of those 6, and the biggest exception. its matching unit, `decomp/module-05/frame-go-entitys-asm.c`, is a copy of the original's instructions written as assembly. so for that function the check proves nothing about our C. the C version is `decomp/module-05/frame-go-entitys.c`; it's close but not byte-exact, and it's what the port runs.

## what the check doesn't cover

the port builds the same files with `-DC2R_PORT=1`. that switches on the `#ifdef C2R_PORT` parts: host declarations, 64-bit layouts, and the calls into the port for mods, the offline Chro shop and saving. the byte check never sets the flag, so it says nothing about those parts. [decomp/README.md](../decomp/README.md#port-only-parts) counts them.

## what's not C from the game

- `decomp/libgcc/` is GCC 4.8.3's helper library, which the original linked in. see [its README](../decomp/libgcc/README.md).
- `decomp/module-28/zlib/` is zlib 1.2.3. see [its changes](../decomp/module-28/zlib/CHANGES.md).
