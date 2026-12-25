/* Altered from zlib 1.2.3 for this project, 2026: include guard added so that
   the single amalgamated unit can include this header more than once. */
#ifndef ZLIB_INFFAST_H
#define ZLIB_INFFAST_H
/* inffast.h -- header to use inffast.c
 * Copyright (C) 1995-2003 Mark Adler
 * For conditions of distribution and use, see copyright notice in zlib.h
 */

/* WARNING: this file should *not* be used by applications. It is
   part of the implementation of the compression library and is
   subject to change. Applications should only use zlib.h.
 */

void inflate_fast OF((z_streamp strm, unsigned start));
#endif
