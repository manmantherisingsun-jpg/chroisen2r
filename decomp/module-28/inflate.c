/*
 * zlib 1.2.3 as one translation unit.
 *
 * The files under zlib/ are zlib 1.2.3 (Copyright (C) 1995-2005 Jean-loup
 * Gailly and Mark Adler; see zlib/zlib.h and zlib/README for the
 * license). Altered files say so; zlib/CHANGES.md lists them.
 *
 * Original evidence for this configuration:
 * - one unit: lenfix/distfix, the inftrees tables, inflate's order[] and
 *   crc_table share one section-anchor block (anchors 128 bytes apart), and
 *   inflate addresses order[] through an anchor inside the inftrees tables;
 * - include order: that block is placed in the order fixedtables,
 *   inflate_table, inflate, crc32, which needs crc32.c after inflate.c and
 *   inftrees.c;
 * - NO_GZIP: inflate has no gzip header states and does not call crc32;
 * - NO_MEMCPY: zmemcpy is a separate function and is called by inflate;
 * - NOBYFOUR: crc32 is the 220-byte byte-at-a-time DO8/DO1 loop;
 * - NO_INFLATE_COPYRIGHT: .rodata ends with crc_table and the image has no
 *   "inflate 1.2.3 Copyright" string.
 */
#define NO_GZIP
#define NO_MEMCPY
#define NOBYFOUR
#define NO_INFLATE_COPYRIGHT

#include "zlib/zutil.c"
#include "zlib/adler32.c"
#include "zlib/inffast.c"
#include "zlib/inflate.c"
#include "zlib/inftrees.c"
/* adler32.c and crc32.c each define these private macros. */
#undef DO1
#undef DO8
#include "zlib/crc32.c"
#include "zlib/uncompr.c"
