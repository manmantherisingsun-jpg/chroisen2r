# changes to zlib 1.2.3

this folder is part of zlib 1.2.3, by Jean-loup Gailly and Mark Adler. it's **not** the original distribution: we changed the files below in 2026 so that it compiles to the bytes in the game's library. the license is in `zlib.h` and `README`.

| file                                   | change                                                                                     |
| -------------------------------------- | ------------------------------------------------------------------------------------------ |
| `crc32.c`                              | `get_crc_table` and `crc32` use the types from `zlib.h`                                    |
| `inffast.h`, `inflate.h`, `inftrees.h` | include guards, because one file includes all of them                                      |
| `inflate.c`                            | `fixedtables` and `updatewindow` are no longer `local`                                     |
| `inftrees.c`                           | the copyright string can be left out with `NO_INFLATE_COPYRIGHT`; the game doesn't have it |
| `zconf.h`                              | `uLong` is 32 bits in the port build (`C2R_PORT`)                                          |
| `zutil.c`                              | the error message table and `zError` are removed; the game doesn't have them               |

`adler32.c`, `crc32.h`, `inffast.c`, `inffixed.h`, `uncompr.c`, `zlib.h`, `zutil.h` and `README` are unchanged. `sys/` holds three small stand-in headers of ours, and the parts of zlib the game doesn't use are left out.
