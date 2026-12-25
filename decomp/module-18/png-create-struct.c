#ifdef C2R_PORT
#include <string.h>
#endif

/* png_create_struct calls MC_knlAlloc, which is defined in another unit. */
#ifndef C2R_PORT
void *memset(void *dst, int value, unsigned size);
#endif
#include "../include/png.h"
extern void *MC_knlAlloc(unsigned size);

/* png_create_struct 0x7cf5a, 44 bytes */
void *png_create_struct(int type) {
    unsigned size;
    void *block;
    if (type == 2) size = sizeof(PngInfo);
    else if (type == 1) size = sizeof(PngState);
    else return 0;
    block = MC_knlAlloc(size);
    if (block == 0) return 0;
    memset(block, 0, size);
    return block;
}
