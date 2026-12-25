# libgcc

GCC's runtime helper library. the compiler added it to the original game library, so the byte check needs it too. it isn't ours and it isn't the game's: it belongs to the Free Software Foundation.

- version: **GCC 4.8.3**, `libgcc/` (`gcc/BASE-VER` in that release says 4.8.3). the original used the copy built into Android NDK r10.
- license: **GPL version 3 or later** ([COPYING3](COPYING3)) with the **GCC Runtime Library Exception 3.1** ([COPYING.RUNTIME](COPYING.RUNTIME)).
- `muldi3.c` and `udivdi3.c` also contain macros from `longlong.h`, which is **LGPL 2.1 or later** with extra linking permission ([COPYING.LIB](COPYING.LIB)).

every file keeps its upstream notice. these files can't be relicensed as MIT.

## what we changed (2026)

| files                   | from upstream                          | change                                                                                                  |
| ----------------------- | -------------------------------------- | ------------------------------------------------------------------------------------------------------- |
| `muldi3.c`, `udivdi3.c` | `libgcc2.c`, `libgcc2.h`, `longlong.h` | excerpts: only the functions, types and macros needed here                                              |
| `gnu-ldivmod-helper.c`  | `config/arm/bpabi.c`                   | none, only a comment on top                                                                             |
| `gnu-unwind-execute.c`  | `config/arm/pr-support.c`              | small `C2R_PORT` blocks for the port build                                                              |
| `unwind-get-cfa.c`      | `config/arm/unwind-arm.c`              | `unwind-arm-common.inc` pasted in, two build headers dropped, small `C2R_PORT` blocks                   |
| `aeabi-idiv0.c`         | `config/arm/lib1funcs.S`               | run through the preprocessor and wrapped in a C `asm` statement, plus the unwind lines of Android's GCC |
| all other files         | `config/arm/*.S`                       | run through the preprocessor and wrapped in a C `asm` statement; the instructions are upstream's        |

the full original source is GCC 4.8.3 from <https://ftp.gnu.org/gnu/gcc/gcc-4.8.3/>.
