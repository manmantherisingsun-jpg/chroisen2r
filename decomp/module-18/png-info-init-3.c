#ifdef C2R_PORT
#include <string.h>
#endif

/* png_info_init_3 calls png_create_struct, defined in another unit. */
#ifndef C2R_PORT
void *memset(void *dst, int value, unsigned size);
#endif
#include "../include/png.h"
extern void png_destroy_struct(void *png);
extern void *png_create_struct(int type);

/* png_info_init_3 0x7d088, 36 bytes */
void png_info_init_3(void **info_ptr, unsigned size) {
    void *info = *info_ptr;
    if (info == 0) return;
    if (size < sizeof(PngInfo)) {
        png_destroy_struct(info);
        info = png_create_struct(2);
        *info_ptr = info;
    }
    memset(info, 0, sizeof(PngInfo));
}
