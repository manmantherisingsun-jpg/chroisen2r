# decomp

C source for every function of the original `libchroisen2native.so`, the game's native library from the 1.0.6 APK.

## no license here

this code was reconstructed from The Chronicles of Chroisen 2, which belongs to its owners. we claim no rights to it and can't grant you any. the MIT license of this repo doesn't cover this folder.

three parts aren't from the game and have their own licenses: `libgcc/` ([README](libgcc/README.md)), `module-28/zlib/` ([README](module-28/zlib/README), [changes](module-28/zlib/CHANGES.md)) and the `png_*` functions, which are what the game kept of libpng 1.2.24 ([license](../third_party/licenses/libpng-1.2.24-LICENSE.txt)).

## what's in it

- `module-NN/`: the code, grouped by the original object file it came from, in link order. a file is named after its first function.
- `include/`: shared declarations: structs, globals and prototypes.
- `data/`: starting values and storage of each original object.
- `libgcc/`: GCC's helper library (division, floating point, unwinding), which the original linked in last.
- `config.json`: how each file is compiled. a few are compiled more than once with different `-D` flags.
- `catalog.json`: the 1,432 functions of the original library: address, size, SHA-256 and names. it holds hashes, not code.
- `status.json`: the expected result of `pnpm decomp:verify`, per function.

`module-05/frame-go-entitys-asm.c` is not real source. it's a copy of the original's instructions for `FrameGoEntitys`, and it's what the byte check compiles. the C version next to it, `module-05/frame-go-entitys.c`, isn't byte-exact yet, and it's what the port compiles.

names starting with `WINE_` are the original's own. the developer was called Wine Mobile.

## port-only parts

the byte check compiles these files as they are. the port compiles the same files with `-DC2R_PORT=1`, and that turns on the `#ifdef C2R_PORT` parts. there are 715 of them, in 313 of the 764 source files:

- about 680 only swap declarations, includes and types. the original declared libc functions by hand and assumed 4-byte pointers, which doesn't build on a PC or for 64-bit.
- about 30 hand something to the port: a call to a `port_game_...` function and the few lines around it, in 18 files. that's how the mods get asked, and how the Chro shop, storage and saving work without the old server. `grep -rn port_ decomp` lists them.
- four change the code itself:
  - `InitEntityDatas` in `module-01/att-sound-play.c` and `LoadMapUI` in `module-14/load-map-ui.c` have a second body, because the original one only works with 4-byte pointers.
  - `module-05/decide-rel-pos.c` sets a camera position that the original reads without ever writing it.
  - `module-11/draw-chro-shop-item-descript.c` shows "Free" instead of a price in dollars for the six Chro packs.

so the bytes prove the code without `C2R_PORT`. what the flag adds is tested by playing, like the rest of the port.

| object | folder | starts at | functions | units |
| -----: | ------ | --------- | --------: | ----: |
| 0 | `module-00/` | 0x1244c | 55 | 1 |
| 1 | `module-01/` | 0x13920 | 181 | 109 |
| 2 | `module-02/` | 0x28f98 | 45 | 17 |
| 3 | `module-03/` | 0x2a6e8 | 42 | 19 |
| 4 | `module-04/` | 0x2cdd0 | 18 | 3 |
| 5 | `module-05/` | 0x305f4 | 113 | 39 |
| 6 | `module-06/` | 0x3daa8 | 9 | 2 |
| 7 | `module-07/` | 0x3f050 | 31 | 22 |
| 8 | `module-08/` | 0x44e98 | 24 | 10 |
| 9 | `module-09/` | 0x455be | 22 | 1 |
| 10 | `module-10/` | 0x47cc4 | 2 | 1 |
| 11 | `module-11/` | 0x482fc | 160 | 108 |
| 12 | `module-12/` | 0x57488 | 1 | 1 |
| 13 | `module-13/` | 0x57700 | 75 | 57 |
| 14 | `module-14/` | 0x6430c | 36 | 22 |
| 15 | `module-15/` | 0x68564 | 36 | 22 |
| 16 | `module-16/` | 0x6cb10 | 71 | 49 |
| 17 | `module-17/` | 0x78748 | 24 | 3 |
| 18 | `module-18/` | 0x7cf40 | 28 | 12 |
| 19 | `module-19/` | 0x7d7de | 54 | 29 |
| 20 | `module-20/` | 0x80bb4 | 13 | 7 |
| 21 | `module-21/` | 0x84f7c | 18 | 12 |
| 22 | `module-22/` | 0x86864 | 16 | 12 |
| 23 | `module-23/` | 0x889c0 | 14 | 1 |
| 24 | `module-24/` | 0x88e44 | 57 | 1 |
| 25 | `module-25/` | 0x8fde0 | 24 | 2 |
| 26 | `module-26/` | 0x90cd4 | 4 | 4 |
| 27 | `module-27/` | 0x9175c | 88 | 47 |
| 28 | `module-28/` | 0x96e64 | 15 | 4 |
| 29 | `module-29/` | 0x98474 | 57 | 2 |
| 30 | `libgcc/` | 0x98a2c | 71 | 18 |
| 31 | `libgcc/` | 0x9a60c | 27 | 3 |
| 32 | `libgcc/` | 0x9b1b8 | 1 | 1 |
