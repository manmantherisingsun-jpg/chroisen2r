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

/* FillRectC 0x1805c, 480 bytes */
void FillRectC(int x, int y, int width, int height,
               int red, int green, int blue, int alpha)
{
    unsigned short row[2000], output[2000];
    alpha = ClampColor(alpha);
    alpha >>= 3;
    unsigned char inverse = 32 - alpha;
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
    unsigned bytes = width * 2;
    red = ((red >> 3) * alpha) >> 5;
    green = ((green >> 3) * alpha) >> 5;
    unsigned short blueLevel = ((blue >> 3) * alpha) >> 5;
    int i, j;
    for (j = y; j < y + height; j++) {
        memcpy(row, pixels + j * GetScreenSizeX() + x, bytes);
        for (i = x; i < x + width; i++) {
            unsigned short value = row[i - x];
            output[i - x] = ((((value >> 11) * inverse >> 5) + red) << 11)
                | (((value & 31) * inverse >> 5) + blueLevel)
                | (((((value >> 6) & 31) * inverse >> 5) + green) << 6);
        }
        memcpy(pixels + j * GetScreenSizeX() + x, output, bytes);
    }
}
