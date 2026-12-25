#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/png.h"

typedef unsigned short pixel;
extern PngState *png_ptr;
extern int length;
extern void *MC_knlAlloc(unsigned);
extern void MC_knlFree(void *);
extern int uncompress(void *, unsigned *, const void *, unsigned);
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned);
#endif

/* Make_PLTE 0x90cd4, 184 bytes */
void Make_PLTE(int packed_size, void *output, pixel *count, int palettes, int selected)
{
    unsigned char *data = png_ptr->cursor;
    if (*data == 1) {
        unsigned result_size;
        unsigned char *decoded = MC_knlAlloc(palettes * 510);
        png_ptr->cursor += 1;
        uncompress(decoded, &result_size, png_ptr->cursor, packed_size);
        *count = ((int)result_size - 1) / palettes / 2;
        memcpy(output, decoded + *count * 2 * selected, *count * 2);
        MC_knlFree(decoded);
    } else {
        png_ptr->cursor = data + 1;
        *count = (length - 1) / palettes / 2;
        memcpy(output, png_ptr->cursor + *count * 2 * selected, *count * 2);
    }
    png_ptr->cursor += packed_size - 1;
}
