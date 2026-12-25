#include "../include/png.h"
#include <stddef.h>

#ifndef C2R_PORT
_Static_assert(offsetof(PngState, width) == 0x7c, "PNG width offset");
_Static_assert(offsetof(PngState, pixelDepth) == 0xdd, "PNG pixel depth offset");
_Static_assert(offsetof(PngState, allocation) == 0xec, "PNG row allocation offset");
#endif
extern void *png_malloc(PngState *, unsigned);
extern void png_memset_check(PngState *, void *, int, unsigned);
#define PNG_ROWBYTES(pixelBits, width) \
    ((pixelBits) > 7 ? ((unsigned)(pixelBits) >> 3) * (width) \
                     : ((unsigned)((pixelBits) * (width) + 7) >> 3))
/* png_read_start_row 0x7d2f2, 130 bytes */
void png_read_start_row(PngState *png) {
    int size;
    int bits;
    unsigned char *allocation;
    png->stream.avail_in = 0;
    png->rowCount = png->height;
    png->inputWidth = png->width;
    png->inputRowBytes = png->rowbytes + 1;
    bits = png->pixelDepth;
    size = (png->width + 7) & ~7U;
    size = PNG_ROWBYTES(bits, size) + 1;
    allocation = png_malloc(png, (((bits + 7) >> 3) + 64) + size);
    png->allocation = allocation;
    png->row = allocation + 32;
    png->previousRow = png_malloc(png, png->rowbytes + 1);
    png_memset_check(png, png->previousRow, 0, png->rowbytes + 1);
    png->flags |= 64;
}
