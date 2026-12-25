#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/frame-buffer.h"
#include "../include/geometry.h"

static inline int ClampNonNegative(int value)
{
    return value < 0 ? 0 : value;
}
static inline int ClampColor(int value)
{
    return value > 255 ? 255 : value;
}

extern int GetScreenSizeX(void), GetScreenSizeY(void);
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned);
#endif

/* FillOctagon 0x17d8c, 720 bytes: FillRectC with the four corners cut. The
   first and last rows are one pixel shorter at each end; the clip to the
   screen is redone whenever x and width change. */
void FillOctagon(int x, int y, int width, int height, int red, int green, int blue, Byte alpha)
{
    unsigned short row[2000], output[2000];
    int level = alpha >> 3;
    unsigned char inverse = 32 - level;
    x -= RelPos.values[0];
    y -= RelPos.values[1];
    red = ClampColor(red);
    green = ClampColor(green);
    blue = ClampColor(blue);
    if (x < 0) {
        width += x;
        x = 0;
    }
    if (y < 0) {
        height += y;
        y = 0;
    }
    x += 1;
    width -= 2;
    if (x > GetScreenSizeX()) {
        x = GetScreenSizeX();
    } else {
        x = ClampNonNegative(x);
    }
    if (y > GetScreenSizeY()) {
        y = GetScreenSizeY();
    } else {
        y = ClampNonNegative(y);
    }
    if (width > GetScreenSizeX() - x) {
        width = GetScreenSizeX() - x;
    } else {
        width = ClampNonNegative(width);
    }
    if (height > GetScreenSizeY() - y) {
        height = GetScreenSizeY() - y;
    } else {
        height = ClampNonNegative(height);
    }
    unsigned short *pixels = offScreenBuffer.buffer->pixels;
    red = (red >> 3) * level / 32;
    green = (green >> 3) * level / 32;
    unsigned short blueLevel = (blue >> 3) * level / 32;
    int i, j;
    for (j = y; j < y + height; j++) {
        if (j == y + 1) {
            x -= 1;
            width += 2;
            if (x > GetScreenSizeX()) {
                x = GetScreenSizeX();
            } else {
                x = ClampNonNegative(x);
            }
            if (y > GetScreenSizeY()) {
                y = GetScreenSizeY();
            } else {
                y = ClampNonNegative(y);
            }
            if (width > GetScreenSizeX() - x) {
                width = GetScreenSizeX() - x;
            } else {
                width = ClampNonNegative(width);
            }
            if (height > GetScreenSizeY() - y) {
                height = GetScreenSizeY() - y;
            } else {
                height = ClampNonNegative(height);
            }
        }
        if (j + 1 == y + height) {
            x += 1;
            width -= 2;
            if (x > GetScreenSizeX()) {
                x = GetScreenSizeX();
            } else {
                x = ClampNonNegative(x);
            }
            if (y > GetScreenSizeY()) {
                y = GetScreenSizeY();
            } else {
                y = ClampNonNegative(y);
            }
            if (width > GetScreenSizeX() - x) {
                width = GetScreenSizeX() - x;
            } else {
                width = ClampNonNegative(width);
            }
            if (height > GetScreenSizeY() - y) {
                height = GetScreenSizeY() - y;
            } else {
                height = ClampNonNegative(height);
            }
        }
        memcpy(row, pixels + j * GetScreenSizeX() + x, width * 2);
        for (i = x; i < x + width; i++) {
            unsigned short value = row[i - x];
            output[i - x] = ((((value >> 11) * inverse >> 5) + red) << 11)
                | (((value & 31) * inverse >> 5) + blueLevel)
                | (((((value >> 6) & 31) * inverse >> 5) + green) << 6);
        }
        memcpy(pixels + j * GetScreenSizeX() + x, output, width * 2);
    }
}
