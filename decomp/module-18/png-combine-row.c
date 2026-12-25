#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/png.h"
#ifndef C2R_PORT
void *memcpy(void *dst, const void *src, unsigned n);
#endif



/* png_combine_row 0x7d500, 384 bytes */
void png_combine_row(PngState *png, unsigned char *row, int mask) {
    unsigned char *sp;
    unsigned char *dp;
    int m;
    int shift;
    unsigned i;
    unsigned row_width;
    int value;
    if (mask == 0xff) {
        unsigned char *src = png->row + 1;
        unsigned depth = png->rowInfo.pixelDepth;
        unsigned count = depth > 7 ? (depth >> 3) * png->width : (depth * png->width + 7) >> 3;
        memcpy(row, src, count);
        return;
    }
    switch (png->rowInfo.pixelDepth) {
    case 1:
        sp = png->row + 1;
        dp = row;
        m = 0x80;
        shift = 7;
        row_width = png->width;
        for (i = 0; i < row_width; i++) {
            if (m & mask) {
                value = (*sp >> shift) & 0x01;
                *dp &= (unsigned char)((0x7f7f >> (7 - shift)) & 0xff);
                *dp |= (unsigned char)(value << shift);
            }
            if (shift == 0) {
                shift = 7;
                sp++;
                dp++;
            } else
                shift--;
            if (m == 1)
                m = 0x80;
            else
                m >>= 1;
        }
        break;
    case 2:
        sp = png->row + 1;
        dp = row;
        m = 0x80;
        shift = 6;
        row_width = png->width;
        for (i = 0; i < row_width; i++) {
            if (m & mask) {
                value = (*sp >> shift) & 0x03;
                *dp &= (unsigned char)((0x3f3f >> (6 - shift)) & 0xff);
                *dp |= (unsigned char)(value << shift);
            }
            if (shift == 0) {
                shift = 6;
                sp++;
                dp++;
            } else
                shift -= 2;
            if (m == 1)
                m = 0x80;
            else
                m >>= 1;
        }
        break;
    case 4:
        sp = png->row + 1;
        dp = row;
        m = 0x80;
        shift = 4;
        row_width = png->width;
        for (i = 0; i < row_width; i++) {
            if (m & mask) {
                value = (*sp >> shift) & 0x0f;
                *dp &= (unsigned char)((0x0f0f >> (4 - shift)) & 0xff);
                *dp |= (unsigned char)(value << shift);
            }
            if (shift == 0) {
                shift = 4;
                sp++;
                dp++;
            } else
                shift -= 4;
            if (m == 1)
                m = 0x80;
            else
                m >>= 1;
        }
        break;
    default: {
        unsigned um = 0x80;
        int pixel_bytes = png->rowInfo.pixelDepth >> 3;
        sp = png->row + 1;
        dp = row;
        row_width = png->width;
        for (i = 0; i < row_width; i++) {
            if (um & (unsigned)mask) memcpy(dp, sp, (unsigned)pixel_bytes);
            sp += pixel_bytes;
            dp += pixel_bytes;
            if (um == 1)
                um = 0x80;
            else
                um >>= 1;
        }
        break;
    }
    }
}

#ifndef C2R_PORT
unsigned strlen(const char *text);
#endif
extern int GetGold(void);
