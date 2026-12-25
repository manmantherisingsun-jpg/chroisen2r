#ifdef C2R_PORT
#include <string.h>
#endif

/* Original object 24 in retail address order: all 57 functions, ColorChange0..19 first.
   The blitters take the ColorChange addresses through the GOT. */
#include "../include/image.h"
#include "../include/primitive.h"
#include "../include/frame-buffer.h"
#include "../include/wine-drawing.h"

/* ColorChange0..19..0x88f42. Aliasing and statement
   order are significant: stores may change a later component load. */
/* ColorChange0 0x88e44, 2 bytes */
void ColorChange0(int *r, int *g, int *b) {}
/* ColorChange1 0x88e46, 10 bytes */
void ColorChange1(int *r, int *g, int *b) { int v = *r; *r = *g; *g = v; }
/* ColorChange2 0x88e50, 10 bytes */
void ColorChange2(int *r, int *g, int *b) { int v = *r; *r = *b; *b = v; }
/* ColorChange3 0x88e5a, 10 bytes */
void ColorChange3(int *r, int *g, int *b) { int v = *b; *b = *g; *g = v; }
/* ColorChange4 0x88e64, 18 bytes */
void ColorChange4(int *r, int *g, int *b) { int first = *b; int v = *r; *r = first; *b = v; *b = *g; *g = v; }
/* ColorChange5 0x88e76, 18 bytes */
void ColorChange5(int *r, int *g, int *b) { int first = *g; int v = *r; *r = first; *g = v; int last = *b; *b = v; *g = last; }
/* ColorChange6 0x88e88, 16 bytes */
void ColorChange6(int *r, int *g, int *b) { int v = (*r + *g) >> 1; *r = v; *g = v; }
/* ColorChange7 0x88e98, 16 bytes */
void ColorChange7(int *r, int *g, int *b) { int v = (*g + *b) >> 1; *g = v; *b = v; }
/* ColorChange8 0x88ea8, 16 bytes */
void ColorChange8(int *r, int *g, int *b) { int v = (*r + *b) >> 1; *r = v; *b = v; }
/* ColorChange9 0x88eb8, 6 bytes */
void ColorChange9(int *r, int *g, int *b) { *r = *b; }
/* ColorChange10 0x88ebe, 6 bytes */
void ColorChange10(int *r, int *g, int *b) { *r = *g; }
/* ColorChange11 0x88ec4, 6 bytes */
void ColorChange11(int *r, int *g, int *b) { *g = *r; }
/* ColorChange12 0x88eca, 6 bytes */
void ColorChange12(int *r, int *g, int *b) { *g = *b; }
/* ColorChange13 0x88ed0, 6 bytes */
void ColorChange13(int *r, int *g, int *b) { *b = *r; }
/* ColorChange14 0x88ed6, 6 bytes */
void ColorChange14(int *r, int *g, int *b) { *b = *g; }
/* ColorChange15 0x88edc, 10 bytes */
void ColorChange15(int *r, int *g, int *b) { *g = *r; *b = *r; }
/* ColorChange16 0x88ee6, 10 bytes */
void ColorChange16(int *r, int *g, int *b) { *r = *g; *b = *g; }
/* ColorChange17 0x88ef0, 10 bytes */
void ColorChange17(int *r, int *g, int *b) { *r = *b; *g = *b; }
/* ColorChange18 0x88efa, 30 bytes: all three channels become the largest. */
void ColorChange18(int *r, int *g, int *b) {
    int red = *r;
    int green = *g;
    int blue = *b;
    int v = green >= blue ? green : blue;
    v = v >= red ? v : red;
    *r = v; *g = v; *b = *r;
}
/* ColorChange19 0x88f18, 42 bytes */
void ColorChange19(int *r, int *g, int *b) {
    if (*r > *b) { int v = *r ^ *b; *b ^= v; *r = *b ^ v; }
    else if (*g > *b) { int v = *g ^ *b; *b ^= v; *g = *b ^ v; }
}

#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned);
#endif

void WINE_DrawImageFastest(Image24 *image, int x, int y, int flip, ScreenImage *screen)
{
    unsigned short *dest = screen->pixels;
    int screenWidth = screen->width;
    int screenHeight = screen->height;
    unsigned short *source = image->pixels;
    int imageWidth = image->width;
    int imageHeight = image->height;
    int width, height, startX, startY, row, col;
    unsigned short *d, *s;

    if (source == 0 || x >= screenWidth || y >= screenHeight)
        return;
    if (x + imageWidth < 0 || y + imageHeight < 0)
        return;
    width = imageWidth;
    height = imageHeight;
    if (x + imageWidth > screenWidth)
        width = screenWidth - x;
    if (y + imageHeight > screenHeight)
        height = screenHeight - y;
    startX = 0;
    if (x < 0) {
        width += x;
        startX = -x;
        x = 0;
    }
    startY = 0;
    if (y < 0) {
        height += y;
        startY = -y;
        y = 0;
    }
    for (row = startY + height - 1; row >= startY; row--) {
        if (flip == 1) {
            s = source + (row + 1) * imageWidth - startX - width;
            d = dest + (row + y - startY) * screenWidth + x + width - 1;
            for (col = width - 1; col >= 0; col -= 3) {
                d[0] = s[0];
                if (col == 0)
                    break;
                d[-1] = s[1];
                if (col == 1)
                    break;
                d[-2] = s[2];
                s += 3;
                d -= 3;
            }
        } else {
            memcpy(dest + (row + y - startY) * screenWidth + x, source + row * imageWidth + startX, width * 2);
        }
    }
}
static void OutlineStepBack(unsigned short **p)
{
    (*p)--;
}

/* Draw the outline of an image: every screen pixel whose source pixel is the
   key colour but touches a non-key pixel (left, right, above or below) gets
   color, and the screen pixels just outside the drawn rectangle get color
   where the source edge pixel is not key. flip 1 draws the image mirrored.
   Retail quirks kept: the top and bottom outline rows read source row 0 and
   the last drawn row without srcY, and the unmirrored top/bottom rows start
   at x - srcX; the unmirrored above/below tests use srcY + row instead of the
   screen row. */
void WINE_DrawImageOuter(Image24 *image, int x, int y, int width, int height, int srcX, int srcY,
                         char flip, unsigned key, unsigned color, ScreenImage *screen)
{
    unsigned short *dest = screen->pixels;
    int screenWidth = screen->width;
    unsigned short *source = image->pixels;
    unsigned short *d;
    int screenHeight = screen->height;
    int imageWidth = image->width;
    int imageHeight = image->height;
    int offset;
    int screenRow;
    int row;
    int col;
    unsigned short *p;
    unsigned short *q;
    unsigned short *s;
    unsigned short *below;
    unsigned short *above;

    if (x >= screenWidth || y >= screenHeight || x + width < 0 || y + height < 0)
        return;
    if (x + width > screenWidth)
        width = screenWidth - x;
    if (y + height > screenHeight)
        height = screenHeight - y;
    if (width + srcX > imageWidth)
        width = imageWidth - srcX;
    if (height + srcY > imageHeight)
        height = imageHeight - srcY;
    if (x < 0) {
        width += x;
        srcX -= x;
        x = 0;
    }
    if (y < 0) {
        srcY -= y;
        height += y;
        y = 0;
    }
    offset = srcY * imageWidth;
    if (flip == 1) {
        for (row = srcY; row < srcY + height; row++) {
            q = source + row * imageWidth + imageWidth - 1 - srcX;
            below = 0;
            if (row + 1 < srcY + height)
                below = source + (row + 1) * imageWidth + (imageWidth - 1 - srcX);
            above = 0;
            if (row > srcY)
                above = source + (row - 1) * imageWidth + imageWidth - 1 - srcX;
            screenRow = y - srcY;
            for (col = 0; col < width; col++) {
                if (*q == key
                    && ((col != 0 && q[1] != key) || (col != width - 1 && q[-1] != key)
                        || (above != 0 && *above != key) || (below != 0 && *below != key)))
                    dest[(screenRow + row) * screenWidth + (x + col)] = color;
                OutlineStepBack(&q);
                if (below != 0)
                    below--;
                if (above != 0)
                    above--;
            }
        }
        if (y != 0) {
            d = dest + (screenWidth * (y - 1) + x);
            s = source + imageWidth - 1 - srcX;
            for (col = 0; col < width; col++) {
                if (s[-col] != key)
                    d[col] = color;
            }
        }
        if (height + y < screenHeight) {
            d = dest + (screenWidth * (height + y) + x);
            for (col = 0; col < width; col++) {
                if (*(source + imageWidth * (height - 1 + srcY) + imageWidth - 1 - srcX - col) != key)
                    d[col] = color;
            }
        }
        if (x != 0) {
            d = dest + y * screenWidth + x - 1;
            for (row = 0; row < height; row++) {
                if (*(source + offset + row * imageWidth + (imageWidth - srcX) - 1) != key)
                    *d = color;
                d += screenWidth;
            }
        }
        if (x + width < screenWidth) {
            d = dest + (x + width + y * screenWidth);
            s = source + offset;
            for (row = 0; row < height; row++) {
                if (*s != key)
                    *d = color;
                d += screenWidth;
                s += imageWidth;
            }
        }
    } else {
        for (row = srcY; row < srcY + height; row++) {
            unsigned short *dRow = dest + (y - srcY + row) * screenWidth + x;
            p = source + row * imageWidth + srcX;
            below = 0;
            if (row + 1 + srcY < screenHeight && row + 1 < srcY + height)
                below = source + (row + 1) * imageWidth + srcX;
            if (row - 1 + srcY < 0)
                above = 0;
            else
                above = source + (row - 1) * imageWidth + srcX;
            for (col = 0; col < width; col++) {
                if (*p == key
                    && ((col != 0 && p[-1] != key) || (col != width - 1 && p[1] != key)
                        || (above != 0 && *above != key) || (below != 0 && *below != key)))
                    dRow[col] = color;
                p++;
                if (below != 0)
                    below++;
                if (above != 0)
                    above++;
            }
        }
        if (y != 0) {
            d = dest + (x - srcX + screenWidth * (y - 1));
            for (col = 0; col < width; col++) {
                if (source[col] != key)
                    *d = color;
                d++;
            }
        }
        if (height + y < screenHeight) {
            d = dest + (x - srcX + screenWidth * (height + y));
            for (col = 0; col < width; col++) {
                if (source[imageWidth * (srcY + height - 1) + col] != key)
                    d[col] = color;
            }
        }
        if (x != 0) {
            d = dest + y * screenWidth + (x - 1);
            s = source + offset;
            for (row = 0; row < height; row++) {
                if (*s != key)
                    *d = color;
                d += screenWidth;
                s += imageWidth;
            }
        }
        if (x + width < screenWidth) {
            d = dest + y * screenWidth + x + width;
            s = source + offset + width + srcX - 1;
            for (row = 0; row < height; row++) {
                if (*s != key)
                    *d = color;
                d += screenWidth;
                s += imageWidth;
            }
        }
    }
}

/* Blit a width x height part of image (from srcX, srcY) to screen at x, y,
   skipping pixels equal to key. Both arms write each row right to left;
   flip == 1 mirrors the part horizontally. */
void WINE_DrawImageFaster(Image24 *image, int x, int y, int width, int height, int srcX, int srcY,
                          int flip, unsigned key, ScreenImage *screen)
{
    unsigned short *source = image->pixels;
    int imageWidth = image->width;
    int imageHeight = image->height;
    int screenWidth = screen->width;
    int screenHeight = screen->height;
    unsigned short *dest = screen->pixels;
    unsigned char rest;
    int row, col, i;
    unsigned short *d, *s;

    if (x >= screenWidth || y >= screenHeight)
        return;
    if (x + width < 0 || y + height < 0)
        return;
    if (x + width > screenWidth)
        width = screenWidth - x;
    if (y + height > screenHeight)
        height = screenHeight - y;
    if (width + srcX > imageWidth)
        width = imageWidth - srcX;
    if (height + srcY > imageHeight)
        height = imageHeight - srcY;
    if (x < 0) {
        width += x;
        srcX -= x;
        x = 0;
    }
    if (y < 0) {
        height += y;
        srcY -= y;
        y = 0;
    }
    rest = width % 4;
    if (flip == 1) {
        for (row = height + srcY - 1; row >= srcY; row--) {
            d = dest + (row + y - srcY) * screenWidth + x + width - 1;
            s = source + (row + 1) * imageWidth - srcX - width;
            for (col = width - 1; col > 2; col -= 4) {
                if (s[0] != key)
                    d[0] = s[0];
                if (s[1] != key)
                    d[-1] = s[1];
                if (s[2] != key)
                    d[-2] = s[2];
                if (s[3] != key)
                    d[-3] = s[3];
                d -= 4;
                s += 4;
            }
            for (i = 0; i < rest; i++) {
                if (s[i] != key)
                    d[-i] = s[i];
            }
        }
    } else {
        for (row = height + srcY - 1; row >= srcY; row--) {
            d = dest + (row + y - srcY) * screenWidth + x + width - 1;
            s = source + row * imageWidth + (srcX + width - 1);
            for (col = width - 1; col > 2; col -= 4) {
                if (s[0] != key)
                    d[0] = s[0];
                if (s[-1] != key)
                    d[-1] = s[-1];
                if (s[-2] != key)
                    d[-2] = s[-2];
                if (s[-3] != key)
                    d[-3] = s[-3];
                d -= 4;
                s -= 4;
            }
            for (i = 0; i < rest; i++) {
                if (s[-i] != key)
                    d[-i] = s[-i];
            }
        }
    }
}
extern int GetScreenSizeX(void);
extern int GetScreenSizeY(void);

/* Blit a 32-bit buffer (0xAABBGGRR, imageWidth words per row) in one of eight
   orientations to the screen, skipping 0 and 0xffff00ff. The pixel alpha is
   scaled by alpha / 256 and quantised to 1/32 steps; full alpha stores the
   converted RGB565 value, otherwise it is blended with the screen pixel.
   width is limited to the buffer row. */
void WINE_DrawImageFaster_Buf4(unsigned *source, int x, int y, int width, int height, int srcX, int srcY,
                               int flip, int imageWidth, int alpha, ScreenImage *screen)
{
    unsigned short *dest = screen->pixels;
    int screenWidth = GetScreenSizeX();
    int screenHeight = GetScreenSizeY();
    int mode, row, swap, step, level, mixed;
    unsigned pixel;
    unsigned short color;
    unsigned short *d;
    int col;
    unsigned *s;

    if (source == 0 || x >= screenWidth || y >= screenHeight)
        return;
    if (imageWidth < width)
        width = imageWidth;
    if (x + width < 0 || y + height < 0)
        return;
    if (flip % 2 == 1) {
        swap = width;
        width = height;
        height = swap;
    }
    mode = flip % 8;
    if (x + width >= screenWidth) {
        switch (flip) {
        case 2:
        case 4:
            srcX += width + (x - screenWidth);
            break;
        case 1:
        case 5:
            srcY += width + (x - screenWidth);
            break;
        }
        width = screenWidth - x;
    }
    if (y + height >= screenHeight) {
        switch (flip) {
        case 3:
        case 5:
            srcX += height + (y - screenHeight);
            break;
        case 2:
        case 6:
            srcY += height + (y - screenHeight);
            break;
        }
        height = screenHeight - y;
    }
    if (x < 0) {
        width += x;
        switch (flip) {
        case 0:
        case 6:
            srcX -= x;
            break;
        case 3:
        case 7:
            srcY -= x;
            break;
        }
        x = 0;
    }
    if (y < 0) {
        height += y;
        switch (flip) {
        case 0:
        case 4:
            srcY -= y;
            break;
        case 1:
        case 7:
            srcX -= y;
            break;
        }
        y = 0;
    }
    if (width <= 0 || height <= 0)
        return;
    s = 0;
    for (row = 0; row < height; row++) {
        d = dest + (y + row) * screenWidth + x - 1;
        step = 0;
        switch (mode) {
        case 0:
            s = source + (srcY + row) * imageWidth + srcX - 1;
            step = 1;
            break;
        case 1:
            s = source + (srcY + width) * imageWidth + (srcX + row);
            step = -imageWidth;
            break;
        case 2:
            s = source + (srcY + height - 1 - row) * imageWidth + srcX + width;
            step = -1;
            break;
        case 3:
            s = source + (srcY - 1) * imageWidth + (srcX + height - 1 - row);
            step = imageWidth;
            break;
        case 4:
            s = source + (srcY + row) * imageWidth + srcX + width;
            step = -1;
            break;
        case 5:
            s = source + (srcY + width) * imageWidth + (srcX + height - 1 - row);
            step = -imageWidth;
            break;
        case 6:
            s = source + (srcY + height - 1 - row) * imageWidth + srcX - 1;
            step = 1;
            break;
        case 7:
            s = source + (srcY - 1) * imageWidth + (srcX + row);
            step = imageWidth;
            break;
        }
        for (col = 0; col < width; col++) {
            d++;
            s += step;
            pixel = *s;
            if (pixel != 0xffff00ff && pixel != 0) {
                level = alpha * (pixel >> 24);
                if (level >> 8 != 0) {
                    color = (pixel & 0xff0000) >> 19;
                    color |= ((pixel & 0xff) >> 3) << 11 | ((pixel & 0xff00) >> 10) << 5;
                    if (color != 0xf81f) {
                        level >>= 11;
                        if (level == 32) {
                            *d = color;
                        } else {
                            mixed = ((*d | *d << 16) & 0x07e0f81f) * (unsigned short)(32 - level)
                                + ((color | color << 16) & 0x07e0f81f) * level;
                            mixed >>= 5;
                            *d = (mixed & 0xf81f) | ((mixed & 0x07e00000) >> 16);
                        }
                    }
                }
            }
        }
    }
}

/* Oriented RGB565 blit with brightness, opacity and a transparent key. */
void WINE_DrawImageTest(unsigned short *source, int x, int y, int width, int height,
                        int srcX, int srcY, int imageWidth, unsigned imageHeight,
                        int flip, unsigned alpha, int level, unsigned key,
                        ScreenImage *screen)
{
    unsigned short *dest = screen->pixels;
    int screenWidth = screen->width;
    int screenHeight = screen->height;
    int mode, swap, step, red, green, blue;
    unsigned short *s, *d;
    int col, row;
    unsigned old;
    unsigned short inverse;

    if (source == 0 || x >= screenWidth || y >= screenHeight)
        return;
    if (x + width < 0 || y + height < 0)
        return;
    if (flip % 2 == 1) {
        swap = width;
        width = height;
        height = swap;
    }
    if (x + width >= screenWidth) {
        switch (flip) {
        case 2:
        case 4:
            srcX += width + (x - screenWidth);
            break;
        case 1:
        case 5:
            srcY += width + (x - screenWidth);
            break;
        }
        width = screenWidth - x;
    }
    if (y + height >= screenHeight) {
        switch (flip) {
        case 3:
        case 5:
            srcX += height + (y - screenHeight);
            break;
        case 2:
        case 6:
            srcY += height + (y - screenHeight);
            break;
        }
        height = screenHeight - y;
    }
    if (x < 0) {
        width += x;
        switch (flip) {
        case 0:
        case 6:
            srcX -= x;
            break;
        case 3:
        case 7:
            srcY -= x;
            break;
        }
        x = 0;
    }
    if (y < 0) {
        height += y;
        switch (flip) {
        case 0:
        case 4:
            srcY -= y;
            break;
        case 1:
        case 7:
            srcX -= y;
            break;
        }
        y = 0;
    }
    if (width <= 0 || height <= 0)
        return;
    mode = flip % 8;
    s = 0;
    for (row = 0; row < height; row++) {
        d = dest + (y + row) * screenWidth + x - 1;
        step = 0;
        switch (mode) {
        case 0:
            s = source + (srcY + row) * imageWidth + srcX - 1;
            step = 1;
            break;
        case 1:
            s = source + (srcY + width) * imageWidth + srcX + row;
            step = -imageWidth;
            break;
        case 2:
            s = source + (srcY + height - 1 - row) * imageWidth + srcX + width;
            step = -1;
            break;
        case 3:
            s = source + (srcY - 1) * imageWidth + (srcX + height - 1 - row);
            step = imageWidth;
            break;
        case 4:
            s = source + (srcY + row) * imageWidth + srcX + width;
            step = -1;
            break;
        case 5:
            s = source + (srcY + width) * imageWidth + (srcX + height - 1 - row);
            step = -imageWidth;
            break;
        case 6:
            s = source + (srcY + height - 1 - row) * imageWidth + srcX - 1;
            step = 1;
            break;
        case 7:
            s = source + (srcY - 1) * imageWidth + srcX + row;
            step = imageWidth;
            break;
        }
        for (col = 0; col < width; col++) {
            d++;
            s += step;
            if (*s != 0) {
                red = *s >> 11;
                green = (*s & 0x7e0u) >> 5;
                blue = *s & 31;
                if (level != 32) {
                    red = level * red >> 5;
                    if (red > 31) red = 31;
                    green = level * green >> 5;
                    if (green > 63) green = 63;
                    blue = level * blue >> 5;
                    if (blue > 31) blue = 31;
                }
                if (alpha == 255) {
                    *d = blue | red << 11 | green << 5;
                } else {
                    old = *d;
                    inverse = 256 - alpha;
                    *d = (((red << 11) * alpha + (old >> 11 << 11) * inverse) >> 19 << 11)
                        | (((green << 5) * alpha + (old & 0x7e0) * inverse) >> 8 & 0x7e0)
                        | ((blue * alpha + (old & 31) * inverse) >> 8 & 0x1f);
                }
            }
        }
    }
}
/* A run header packs the skip flag in bit 7 and the run length in bits 0..6. */
#define ADVANCE_RUN() \
    do { \
        if (remaining == 0) { \
            unsigned char header = *source++; \
            remaining = header & 0x7f; \
            skip = header >> 7; \
        } \
        remaining--; \
    } while (0)

/* Darken the non-skipped pixels in the RLE shadow, optionally mirrored.
   Halving: retail shifts the spread value once, then splits it with 0xf81f
   and 0x07e00000 >> 16 (movs 252; lsl #19; ands; asr #16). */
void WINE_DrawAlphaOBJ(Image24 *image, int x, int y, int flip, ScreenImage *screen)
{
    unsigned char *source = (unsigned char *)image->pixels;
    int imageWidth = image->width;
    int imageHeight = image->height;
    int screenWidth = screen->width;
    int screenHeight = screen->height;
    unsigned short *screenPixels = screen->pixels;
    int width, height, startX, startY, row, col;
    unsigned char remaining;
    unsigned skip;
    int spread;
    unsigned short *d;

    if (source == 0 || x >= screenWidth || y >= screenHeight)
        return;
    if (imageWidth + x < 0 || y + imageHeight < 0)
        return;
    width = imageWidth;
    height = imageHeight;
    if (imageWidth + x > screenWidth)
        width = screenWidth - x;
    if (y + imageHeight > screenHeight)
        height = screenHeight - y;
    startX = 0;
    if (x < 0) {
        width += x;
        startX = -x;
        x = 0;
    }
    startY = 0;
    if (y < 0) {
        height += y;
        startY = -y;
        y = 0;
    }
    if (flip) {
        remaining = 0;
        for (row = 0; row < startY; row++) {
            for (col = 0; col < imageWidth; col++) {
                ADVANCE_RUN();
            }
        }
        for (row = startY; row < height + startY; row++) {
            d = screenPixels + (y + row - startY) * screenWidth + x + width - 1;
            for (col = imageWidth; col > width + startX; col--) {
                ADVANCE_RUN();
            }
            for (col = width + startX; col > startX; col--) {
                ADVANCE_RUN();
                if (skip == 0) {
                    spread = ((*d | *d << 16) & 0x07e0f81f) >> 1;
                    *d = (spread & 0xf81f) | ((spread & 0x07e00000) >> 16);
                }
                d--;
            }
            for (col = startX; col > 0; col--) {
                ADVANCE_RUN();
            }
        }
    } else {
        remaining = 0;
        for (row = 0; row < startY; row++) {
            for (col = 0; col < imageWidth; col++) {
                ADVANCE_RUN();
            }
        }
        for (row = startY; row < height + startY; row++) {
            d = screenPixels + (y + row - startY) * screenWidth + x;
            for (col = 0; col < startX; col++) {
                ADVANCE_RUN();
            }
            for (col = startX; col < width + startX; col++) {
                ADVANCE_RUN();
                if (skip == 0) {
                    spread = ((*d | *d << 16) & 0x07e0f81f) >> 1;
                    *d = (spread & 0xf81f) | ((spread & 0x07e00000) >> 16);
                }
                d++;
            }
            for (col = width + startX; col < imageWidth; col++) {
                ADVANCE_RUN();
            }
        }
    }
}

/* Blit a 16-bit image in one of eight orientations (odd modes are rotated by
   90 degrees, so width and height swap), skipping 0 and key and screen pixels
   equal to key. Each source pixel is split into 5/5/5 channels (the green low
   bit is dropped), scaled by level / 32, passed through ColorChange<effect % 20>
   and mixed with the screen pixel through the 32x32 channel table. */
void WINE_DrawImageEffect(Image24 *image, int x, int y, int width, int height, int srcX, int srcY,
                          int flip, void *tableData, int level, int effect, unsigned key,
                          ScreenImage *screen)
{
    unsigned char (*table)[32] = tableData;
    unsigned short *dest = screen->pixels;
    int screenWidth = screen->width;
    int screenHeight = screen->height;
    unsigned short *source = image->pixels;
    int imageWidth = image->width;
    void (*change)(int *, int *, int *);
    int mode, row, swap, step, red, green, blue;
    unsigned short *s, *d;
    int col;
    unsigned old;

    if (source == 0 || x >= screenWidth || y >= screenHeight)
        return;
    if (x + width < 0 || y + height < 0)
        return;
    if (flip % 2 == 1) {
        swap = width;
        width = height;
        height = swap;
    }
    if (x + width >= screenWidth) {
        switch (flip) {
        case 2:
        case 4:
            srcX += width + (x - screenWidth);
            break;
        case 1:
        case 5:
            srcY += width + (x - screenWidth);
            break;
        }
        width = screenWidth - x;
    }
    if (y + height >= screenHeight) {
        switch (flip) {
        case 3:
        case 5:
            srcX += height + (y - screenHeight);
            break;
        case 2:
        case 6:
            srcY += height + (y - screenHeight);
            break;
        }
        height = screenHeight - y;
    }
    if (x < 0) {
        width += x;
        switch (flip) {
        case 0:
        case 6:
            srcX -= x;
            break;
        case 3:
        case 7:
            srcY -= x;
            break;
        }
        x = 0;
    }
    if (y < 0) {
        height += y;
        switch (flip) {
        case 0:
        case 4:
            srcY -= y;
            break;
        case 1:
        case 7:
            srcX -= y;
            break;
        }
        y = 0;
    }
    if (width <= 0 || height <= 0)
        return;
    mode = flip % 8;
    switch (effect % 20) {
    default:
        change = ColorChange0;
        break;
    case 1:
        change = ColorChange1;
        break;
    case 2:
        change = ColorChange2;
        break;
    case 3:
        change = ColorChange3;
        break;
    case 4:
        change = ColorChange4;
        break;
    case 5:
        change = ColorChange5;
        break;
    case 6:
        change = ColorChange6;
        break;
    case 7:
        change = ColorChange7;
        break;
    case 8:
        change = ColorChange8;
        break;
    case 9:
        change = ColorChange9;
        break;
    case 10:
        change = ColorChange10;
        break;
    case 11:
        change = ColorChange11;
        break;
    case 12:
        change = ColorChange12;
        break;
    case 13:
        change = ColorChange13;
        break;
    case 14:
        change = ColorChange14;
        break;
    case 15:
        change = ColorChange15;
        break;
    case 16:
        change = ColorChange16;
        break;
    case 17:
        change = ColorChange17;
        break;
    case 18:
        change = ColorChange18;
        break;
    case 19:
        change = ColorChange19;
        break;
    }
    if (level > 32)
        level = 32;
    red = 1;
    green = 1;
    blue = 1;
    s = 0;
    for (row = 0; row < height; row++) {
        d = dest + (y + row) * screenWidth + x - 1;
        step = 0;
        switch (mode) {
        case 0:
            s = source + (srcY + row) * imageWidth + srcX - 1;
            step = 1;
            break;
        case 1:
            s = source + (srcY + width) * imageWidth + srcX + row;
            step = -imageWidth;
            break;
        case 2:
            s = source + (srcY + height - 1 - row) * imageWidth + srcX + width;
            step = -1;
            break;
        case 3:
            s = source + (srcY - 1) * imageWidth + (srcX + height - 1 - row);
            step = imageWidth;
            break;
        case 4:
            s = source + (srcY + row) * imageWidth + srcX + width;
            step = -1;
            break;
        case 5:
            s = source + (srcY + width) * imageWidth + (srcX + height - 1 - row);
            step = -imageWidth;
            break;
        case 6:
            s = source + (srcY + height - 1 - row) * imageWidth + srcX - 1;
            step = 1;
            break;
        case 7:
            s = source + (srcY - 1) * imageWidth + srcX + row;
            step = imageWidth;
            break;
        }
        for (col = 0; col < width; col++) {
            d++;
            s += step;
            if (*s != 0 && *s != key && *d != key) {
                red = *s >> 11;
                green = (*s & 0x7c0u) >> 6;
                blue = *s & 31;
                if (level != 32) {
                    red = level * red >> 5;
                    green = level * green >> 5;
                    blue = level * blue >> 5;
                }
                change(&red, &green, &blue);
                old = *d;
                *d = table[old >> 11][red] << 11 | table[(old & 0x7c0) >> 6][green] << 6 | table[old & 31][blue];
            }
        }
    }
}

/* Blit a 16-bit image in one of eight orientations (odd modes are rotated by
   90 degrees, so width and height swap), skipping 0 and key, and mix it into
   the screen through a 1024-entry channel table: the scaled source spread
   (level / 32) plus 32 times the screen spread indexes table per channel.
   unk_11 and unk_14 are not read; unk_13 shifts the destination columns. */
void WINE_DrawImageEffect_refrection(Image24 *image, int x, int y, int width, int height, int srcX,
                                     int srcY, int flip, unsigned char *table, int level, int unk_11,
                                     unsigned key, int unk_13, int unk_14, ScreenImage *screen)
{
    unsigned short *dest = screen->pixels;
    int screenWidth = screen->width;
    int screenHeight = screen->height;
    unsigned short *source = image->pixels;
    int imageWidth = image->width;
    int mode, row, swap, step;
    unsigned pixel, mixed, back;
    unsigned red, green, blue;
    unsigned short *s, *d;
    int col;

    if (source == 0 || x >= screenWidth || y >= screenHeight)
        return;
    if (x + width < 0 || y + height < 0)
        return;
    if (flip % 2 == 1) {
        swap = width;
        width = height;
        height = swap;
    }
    if (x + width >= screenWidth) {
        switch (flip) {
        case 2:
        case 4:
            srcX += width + (x - screenWidth);
            break;
        case 1:
        case 5:
            srcY += width + (x - screenWidth);
            break;
        }
        width = screenWidth - x;
    }
    if (y + height >= screenHeight) {
        switch (flip) {
        case 3:
        case 5:
            srcX += height + (y - screenHeight);
            break;
        case 2:
        case 6:
            srcY += height + (y - screenHeight);
            break;
        }
        height = screenHeight - y;
    }
    if (x < 0) {
        width += x;
        switch (flip) {
        case 0:
        case 6:
            srcX -= x;
            break;
        case 3:
        case 7:
            srcY -= x;
            break;
        }
        x = 0;
    }
    if (y < 0) {
        height += y;
        switch (flip) {
        case 0:
        case 4:
            srcY -= y;
            break;
        case 1:
        case 7:
            srcX -= y;
            break;
        }
        y = 0;
    }
    if (width <= 0 || height <= 0)
        return;
    if (level > 32)
        level = 32;
    mode = flip % 8;
    s = 0;
    for (row = 0; row < height; row++) {
        d = dest + (y + row) * screenWidth + x + unk_13 - 1;
        step = 0;
        switch (mode) {
        case 0:
            s = source + (srcY + row) * imageWidth + srcX - 1;
            step = 1;
            break;
        case 1:
            s = source + (srcY + width) * imageWidth + srcX + row;
            step = -imageWidth;
            break;
        case 2:
            s = source + (srcY + height - 1 - row) * imageWidth + srcX + width;
            step = -1;
            break;
        case 3:
            s = source + (srcY - 1) * imageWidth + (srcX + height - 1 - row);
            step = imageWidth;
            break;
        case 4:
            s = source + (srcY + row) * imageWidth + srcX + width;
            step = -1;
            break;
        case 5:
            s = source + (srcY + width) * imageWidth + (srcX + height - 1 - row);
            step = -imageWidth;
            break;
        case 6:
            s = source + (srcY + height - 1 - row) * imageWidth + srcX - 1;
            step = 1;
            break;
        case 7:
            s = source + (srcY - 1) * imageWidth + srcX + row;
            step = imageWidth;
            break;
        }
        for (col = 0; col < width; col++) {
            d++;
            s += step;
            pixel = *s;
            if (pixel != 0 && pixel != key) {
                mixed = (pixel | pixel << 16) & 0x07e0f81f;
                back = (*d | *d << 16) & 0x07e0f81f;
                if (level != 32)
                    mixed = (level * mixed >> 5) & 0x07e0f81f;
                mixed += back * 32;
                green = table[mixed >> 22];
                blue = table[mixed & 0x3ff];
                red = table[(mixed & 0x1fffff) >> 11];
                *d = green << 6 | blue | red << 11;
            }
        }
    }
}
/* A 32x32 blend table: entry [screen channel][image channel] is the mixed
   5-bit channel. Retail indexes it through a pointer to the whole table
   (row * 32 + channel, then + table). */

/* WINE_DrawImageEffect for one frame of a palettised strip: palette colours
   0 and key are skipped. */
void WINE_DrawImageEffect_indexed(IndexedImage *image, int frame, int x, int y, int width, int height,
                                  int srcX, int srcY, int flip, void *tableData, int level,
                                  int effect, unsigned key, ScreenImage *screen)
{
    BlendTable *table = tableData;
    unsigned short *dest = screen->pixels;
    int screenWidth = screen->width;
    int screenHeight = screen->height;
    unsigned char *source = image->frames[frame];
    short imageWidth = image->widths[frame];
    unsigned short *palette = image->palette;
    void (*change)(int *, int *, int *);
    int mode, row, swap, step, red, green, blue;
    unsigned char *s;
    unsigned short *d;
    int col;
    unsigned old;

    if (source == 0 || x >= screenWidth || y >= screenHeight)
        return;
    if (x + width < 0 || y + height < 0)
        return;
    if (flip % 2 == 1) {
        swap = width;
        width = height;
        height = swap;
    }
    if (x + width >= screenWidth) {
        switch (flip) {
        case 2:
        case 4:
            srcX += width + (x - screenWidth);
            break;
        case 1:
        case 5:
            srcY += width + (x - screenWidth);
            break;
        }
        width = screenWidth - x;
    }
    if (y + height >= screenHeight) {
        switch (flip) {
        case 3:
        case 5:
            srcX += height + (y - screenHeight);
            break;
        case 2:
        case 6:
            srcY += height + (y - screenHeight);
            break;
        }
        height = screenHeight - y;
    }
    if (x < 0) {
        width += x;
        switch (flip) {
        case 0:
        case 6:
            srcX -= x;
            break;
        case 3:
        case 7:
            srcY -= x;
            break;
        }
        x = 0;
    }
    if (y < 0) {
        height += y;
        switch (flip) {
        case 0:
        case 4:
            srcY -= y;
            break;
        case 1:
        case 7:
            srcX -= y;
            break;
        }
        y = 0;
    }
    if (width <= 0 || height <= 0)
        return;
    mode = flip % 8;
    switch (effect % 20) {
    default:
        change = ColorChange0;
        break;
    case 1:
        change = ColorChange1;
        break;
    case 2:
        change = ColorChange2;
        break;
    case 3:
        change = ColorChange3;
        break;
    case 4:
        change = ColorChange4;
        break;
    case 5:
        change = ColorChange5;
        break;
    case 6:
        change = ColorChange6;
        break;
    case 7:
        change = ColorChange7;
        break;
    case 8:
        change = ColorChange8;
        break;
    case 9:
        change = ColorChange9;
        break;
    case 10:
        change = ColorChange10;
        break;
    case 11:
        change = ColorChange11;
        break;
    case 12:
        change = ColorChange12;
        break;
    case 13:
        change = ColorChange13;
        break;
    case 14:
        change = ColorChange14;
        break;
    case 15:
        change = ColorChange15;
        break;
    case 16:
        change = ColorChange16;
        break;
    case 17:
        change = ColorChange17;
        break;
    case 18:
        change = ColorChange18;
        break;
    case 19:
        change = ColorChange19;
        break;
    }
    if (level > 32)
        level = 32;
    red = 1;
    green = 1;
    blue = 1;
    s = 0;
    for (row = 0; row < height; row++) {
        d = dest + (y + row) * screenWidth + x - 1;
        step = 0;
        switch (mode) {
        case 0:
            s = source + (srcY + row) * imageWidth + srcX - 1;
            step = 1;
            break;
        case 1:
            s = source + (srcY + width) * imageWidth + (srcX + row);
            step = -imageWidth;
            break;
        case 2:
            s = source + (srcY + height - 1 - row) * imageWidth + srcX + width;
            step = -1;
            break;
        case 3:
            s = source + (srcY - 1) * imageWidth + (srcX + height - 1 - row);
            step = imageWidth;
            break;
        case 4:
            s = source + (srcY + row) * imageWidth + srcX + width;
            step = -1;
            break;
        case 5:
            s = source + (srcY + width) * imageWidth + (srcX + height - 1 - row);
            step = -imageWidth;
            break;
        case 6:
            s = source + (srcY + height - 1 - row) * imageWidth + srcX - 1;
            step = 1;
            break;
        case 7:
            s = source + (srcY - 1) * imageWidth + (srcX + row);
            step = imageWidth;
            break;
        }
        for (col = 0; col < width; col++) {
            d++;
            s += step;
            if (palette[*s] != 0 && palette[*s] != key) {
                red = palette[*s] >> 11;
                green = (palette[*s] & 0x7e0u) >> 6;
                blue = palette[*s] & 31;
                if (level != 32) {
                    red = level * red >> 5;
                    green = level * green >> 5;
                    blue = level * blue >> 5;
                }
                change(&red, &green, &blue);
                old = *d;
                *d = (*table)[old >> 11][red] << 11 | (*table)[(old & 0x7e0) >> 6][green] << 6 | (*table)[old & 31][blue];
            }
        }
    }
}

/* Blit a 16-bit image at twice its size in one of eight orientations (odd
   modes are rotated by 90 degrees, so width and height swap). Each source pixel
   becomes a 2x2 block clipped to the screen; pixels equal to key, and 0 when
   skipZero is set (0 always, in the second row of a block), are skipped. The
   channels are scaled by level / 32, passed through ColorChange<effect % 20> and
   mixed with the screen pixel through the 32x32 channel table (screen
   channel * 32 + source channel).

   Both scanlines of a block repeat the same pair of bounds tests. The second
   scanline's lower test can never be true once the first scanline passed. */
void WINE_DrawImageEffectScale(Image24 *image, int x, int y, int flip, int skipZero,
                               unsigned char *table, int level, int effect, unsigned key,
                               ScreenImage *screen)
{
    unsigned short *dest = screen->pixels;
    int screenWidth = screen->width;
    int screenHeight = screen->height;
    unsigned short *source = image->pixels;
    int imageWidth = image->width;
    int height = image->height;
    void (*change)(int *, int *, int *);
    int mode, row, col, step, width, red, green, blue;
    unsigned short *s, *d;
    unsigned short pixel, old, value;

    if (source == 0 || x >= screenWidth || y >= screenHeight)
        return;
    if (x + imageWidth < 0 || y + height < 0)
        return;
    if (flip % 2 == 1) {
        width = height;
        height = imageWidth;
    } else {
        width = imageWidth;
    }
    if (width <= 0 || height <= 0)
        return;
    mode = flip % 8;
    switch (effect % 20) {
    default:
        change = ColorChange0;
        break;
    case 1:
        change = ColorChange1;
        break;
    case 2:
        change = ColorChange2;
        break;
    case 3:
        change = ColorChange3;
        break;
    case 4:
        change = ColorChange4;
        break;
    case 5:
        change = ColorChange5;
        break;
    case 6:
        change = ColorChange6;
        break;
    case 7:
        change = ColorChange7;
        break;
    case 8:
        change = ColorChange8;
        break;
    case 9:
        change = ColorChange9;
        break;
    case 10:
        change = ColorChange10;
        break;
    case 11:
        change = ColorChange11;
        break;
    case 12:
        change = ColorChange12;
        break;
    case 13:
        change = ColorChange13;
        break;
    case 14:
        change = ColorChange14;
        break;
    case 15:
        change = ColorChange15;
        break;
    case 16:
        change = ColorChange16;
        break;
    case 17:
        change = ColorChange17;
        break;
    case 18:
        change = ColorChange18;
        break;
    case 19:
        change = ColorChange19;
        break;
    }
    if (level > 32)
        level = 32;
    red = 1;
    green = 1;
    blue = 1;
    s = 0;
    for (row = 0; row < height; row++) {
        if (y + row * 2 < 0)
            continue;
        if (y + row * 2 >= screenHeight)
            continue;
        step = 0;
        switch (mode) {
        case 0:
            s = source + row * imageWidth - 1;
            step = 1;
            break;
        case 1:
            s = source + width * imageWidth + row;
            step = -imageWidth;
            break;
        case 2:
            s = source + (height - 1 - row) * imageWidth + width;
            step = -1;
            break;
        case 3:
            s = source - imageWidth + (height - 1 - row);
            step = imageWidth;
            break;
        case 4:
            s = source + row * imageWidth + width;
            step = -1;
            break;
        case 5:
            s = source + width * imageWidth + (height - 1 - row);
            step = -imageWidth;
            break;
        case 6:
            s = source + (height - 1 - row) * imageWidth - 1;
            step = 1;
            break;
        case 7:
            s = source - imageWidth + row;
            step = imageWidth;
            break;
        }
        d = dest + (x + (y + row * 2) * screenWidth - 1);
        for (col = 0; col < width; col++) {
            d++;
            s += step;
            if (x + col * 2 < 0) {
                d++;
            } else if (x + col * 2 < screenWidth) {
                pixel = *s;
                if (skipZero == 0 && pixel == key) {
                    d++;
                } else if (skipZero != 0 && (pixel == 0 || pixel == key)) {
                    d++;
                } else {
                    red = pixel >> 11;
                    green = (*s & 0x7e0u) >> 6;
                    blue = *s & 31;
                    if (level != 32) {
                        red = level * red >> 5;
                        green = level * green >> 5;
                        blue = level * blue >> 5;
                    }
                    change(&red, &green, &blue);
                    old = *d;
                    value = table[(old >> 11) * 32 + red] << 11 | table[((old & 0x7e0u) >> 6) * 32 + green] << 6
                            | table[(old & 31) * 32 + blue];
                    *d = value;
                    if (x + col * 2 + 1 < screenWidth) {
                        d++;
                        *d = value;
                    }
                }
            }
        }
        if (y + row * 2 + 1 < 0)
            continue;
        if (y + row * 2 + 1 >= screenHeight)
            continue;
        d = dest + (x + (y + row * 2 + 1) * screenWidth - 1);
        switch (mode) {
        case 0:
            s = source + row * imageWidth - 1;
            step = 1;
            break;
        case 1:
            s = source + width * imageWidth + row;
            step = -imageWidth;
            break;
        case 2:
            s = source + (height - 1 - row) * imageWidth + width;
            step = -1;
            break;
        case 3:
            s = source - imageWidth + (height - 1 - row);
            step = imageWidth;
            break;
        case 4:
            s = source + row * imageWidth + width;
            step = -1;
            break;
        case 5:
            s = source + width * imageWidth + (height - 1 - row);
            step = -imageWidth;
            break;
        case 6:
            s = source + (height - 1 - row) * imageWidth - 1;
            step = 1;
            break;
        case 7:
            s = source - imageWidth + row;
            step = imageWidth;
            break;
        }
        for (col = 0; col < width; col++) {
            d++;
            s += step;
            if (x + col * 2 < 0) {
                d++;
            } else if (x + col * 2 < screenWidth) {
                pixel = *s;
                if (pixel == 0 || pixel == key) {
                    d++;
                } else {
                    red = pixel >> 11;
                    green = (*s & 0x7e0u) >> 6;
                    blue = *s & 31;
                    if (level != 32) {
                        red = level * red >> 5;
                        green = level * green >> 5;
                        blue = level * blue >> 5;
                    }
                    change(&red, &green, &blue);
                    old = *d;
                    value = table[(old >> 11) * 32 + red] << 11 | table[((old & 0x7e0u) >> 6) * 32 + green] << 6
                            | table[(old & 31) * 32 + blue];
                    *d = value;
                    if (x + col * 2 + 1 < screenWidth) {
                        d++;
                        *d = value;
                    }
                }
            }
        }
    }
}
static inline int ClampChannel(int value)
{
    return value > 31 ? 31 : value;
}

/* Blit a 16-bit image in one of eight orientations (odd modes are rotated by
   90 degrees, so width and height swap), skipping key. Each source pixel is
   split into 5-bit channels (green keeps its top five bits), each scaled by its
   own level / 32 and clamped to 31, passed through ColorChange<effect % 20>,
   then written opaque (alpha 255) or blended with the screen pixel. */
void WINE_DrawImageColor(Image24 *image, int x, int y, int width, int height, int srcX, int srcY,
                         int flip, unsigned alpha, int redLevel, int greenLevel, int blueLevel,
                         int effect, unsigned key, ScreenImage *screen)
{
    unsigned short *dest = screen->pixels;
    int screenWidth = screen->width;
    int screenHeight = screen->height;
    unsigned short *source = image->pixels;
    int imageWidth = image->width;
    void (*change)(int *, int *, int *);
    int mode, swap, step, red, green, blue;
    unsigned short *s, *d;
    int col, row;
    unsigned old;
    unsigned char inverse;

    if (source == 0 || x > screenWidth || y > screenHeight)
        return;
    if (x + width < 0 || y + height < 0)
        return;
    if (flip % 2 == 1) {
        swap = width;
        width = height;
        height = swap;
    }
    if (x + width >= screenWidth) {
        switch (flip) {
        case 2:
        case 4:
            srcX += width + (x - screenWidth);
            break;
        case 1:
        case 5:
            srcY += width + (x - screenWidth);
            break;
        }
        width = screenWidth - x;
    }
    if (y + height >= screenHeight) {
        switch (flip) {
        case 3:
        case 5:
            srcX += height + (y - screenHeight);
            break;
        case 2:
        case 6:
            srcY += height + (y - screenHeight);
            break;
        }
        height = screenHeight - y;
    }
    if (x < 0) {
        width += x;
        switch (flip) {
        case 0:
        case 6:
            srcX -= x;
            break;
        case 3:
        case 7:
            srcY -= x;
            break;
        }
        x = 0;
    }
    if (y < 0) {
        height += y;
        switch (flip) {
        case 0:
        case 4:
            srcY -= y;
            break;
        case 1:
        case 7:
            srcX -= y;
            break;
        }
        y = 0;
    }
    if (width <= 0 || height <= 0)
        return;
    mode = flip % 8;
    switch (effect % 20) {
    default:
        change = ColorChange0;
        break;
    case 1:
        change = ColorChange1;
        break;
    case 2:
        change = ColorChange2;
        break;
    case 3:
        change = ColorChange3;
        break;
    case 4:
        change = ColorChange4;
        break;
    case 5:
        change = ColorChange5;
        break;
    case 6:
        change = ColorChange6;
        break;
    case 7:
        change = ColorChange7;
        break;
    case 8:
        change = ColorChange8;
        break;
    case 9:
        change = ColorChange9;
        break;
    case 10:
        change = ColorChange10;
        break;
    case 11:
        change = ColorChange11;
        break;
    case 12:
        change = ColorChange12;
        break;
    case 13:
        change = ColorChange13;
        break;
    case 14:
        change = ColorChange14;
        break;
    case 15:
        change = ColorChange15;
        break;
    case 16:
        change = ColorChange16;
        break;
    case 17:
        change = ColorChange17;
        break;
    case 18:
        change = ColorChange18;
        break;
    case 19:
        change = ColorChange19;
        break;
    }
    red = 1;
    green = 1;
    blue = 1;
    s = 0;
    for (row = 0; row < height; row++) {
        d = dest + (y + row) * screenWidth + x - 1;
        step = 0;
        switch (mode) {
        case 0:
            s = source + (srcY + row) * imageWidth + srcX - 1;
            step = 1;
            break;
        case 1:
            s = source + (srcY + width) * imageWidth + srcX + row;
            step = -imageWidth;
            break;
        case 2:
            s = source + (srcY + height - 1 - row) * imageWidth + srcX + width;
            step = -1;
            break;
        case 3:
            s = source + (srcY - 1) * imageWidth + (srcX + height - 1 - row);
            step = imageWidth;
            break;
        case 4:
            s = source + (srcY + row) * imageWidth + srcX + width;
            step = -1;
            break;
        case 5:
            s = source + (srcY + width) * imageWidth + (srcX + height - 1 - row);
            step = -imageWidth;
            break;
        case 6:
            s = source + (srcY + height - 1 - row) * imageWidth + srcX - 1;
            step = 1;
            break;
        case 7:
            s = source + (srcY - 1) * imageWidth + srcX + row;
            step = imageWidth;
            break;
        }
        for (col = 0; col < width; col++) {
            d++;
            s += step;
            if (*s != key) {
                red = *s >> 11;
                green = (*s & 0x7e0u) >> 6;
                blue = *s & 31;
                if (redLevel != 32) {
                    red = ClampChannel(redLevel * red >> 5);
                }
                if (greenLevel != 32) {
                    green = ClampChannel(greenLevel * green >> 5);
                }
                if (blueLevel != 32) {
                    blue = ClampChannel(blueLevel * blue >> 5);
                }
                change(&red, &green, &blue);
                if (alpha == 255) {
                    *d = blue | red << 11 | green << 6;
                } else {
                    old = *d;
                    inverse = 255 - alpha;
                    *d = (((red << 11) * alpha + (old >> 11 << 11) * inverse) >> 19 << 11)
                        | (((green << 6) * alpha + (old & 0x7e0) * inverse) >> 8 & 0x7e0)
                        | ((blue * alpha + (old & 31) * inverse) >> 8 & 0x1f);
                }
            }
        }
    }
}

/* WINE_DrawImageColor for one frame of a palettised strip.
   Blit in one of eight orientations (odd modes are rotated by
   90 degrees, so width and height swap), skipping key. Each source pixel is
   split into 5-bit channels (green keeps its top five bits), each scaled by its
   own level / 32 and clamped to 31, passed through ColorChange<effect % 20>,
   then written opaque (alpha 255) or blended with the screen pixel. */
void WINE_DrawImageColor_indexed(IndexedImage *image, int frame, int x, int y, int width, int height, int srcX, int srcY,
                         int flip, unsigned alpha, int redLevel, int greenLevel, int blueLevel,
                         int effect, unsigned key, ScreenImage *screen)
{
    unsigned short *dest = screen->pixels;
    int screenWidth = screen->width;
    int screenHeight = screen->height;
    unsigned char *source = image->frames[frame];
    unsigned short imageWidth = image->widths[frame];
    void (*change)(int *, int *, int *);
    int mode, swap, step, red, green, blue;
    unsigned short *d;
    int col, row;
    unsigned char *s;
    unsigned old;
    unsigned char inverse;

    if (image->frames == 0 || x > screenWidth || y > screenHeight)
        return;
    if (x + width < 0 || y + height < 0)
        return;
    if (flip % 2 == 1) {
        swap = width;
        width = height;
        height = swap;
    }
    if (x + width >= screenWidth) {
        switch (flip) {
        case 2:
        case 4:
            srcX += width + (x - screenWidth);
            break;
        case 1:
        case 5:
            srcY += width + (x - screenWidth);
            break;
        }
        width = screenWidth - x;
    }
    if (y + height >= screenHeight) {
        switch (flip) {
        case 3:
        case 5:
            srcX += height + (y - screenHeight);
            break;
        case 2:
        case 6:
            srcY += height + (y - screenHeight);
            break;
        }
        height = screenHeight - y;
    }
    if (x < 0) {
        width += x;
        switch (flip) {
        case 0:
        case 6:
            srcX -= x;
            break;
        case 3:
        case 7:
            srcY -= x;
            break;
        }
        x = 0;
    }
    if (y < 0) {
        height += y;
        switch (flip) {
        case 0:
        case 4:
            srcY -= y;
            break;
        case 1:
        case 7:
            srcX -= y;
            break;
        }
        y = 0;
    }
    if (width <= 0 || height <= 0)
        return;
    mode = flip % 8;
    switch (effect % 20) {
    default:
        change = ColorChange0;
        break;
    case 1:
        change = ColorChange1;
        break;
    case 2:
        change = ColorChange2;
        break;
    case 3:
        change = ColorChange3;
        break;
    case 4:
        change = ColorChange4;
        break;
    case 5:
        change = ColorChange5;
        break;
    case 6:
        change = ColorChange6;
        break;
    case 7:
        change = ColorChange7;
        break;
    case 8:
        change = ColorChange8;
        break;
    case 9:
        change = ColorChange9;
        break;
    case 10:
        change = ColorChange10;
        break;
    case 11:
        change = ColorChange11;
        break;
    case 12:
        change = ColorChange12;
        break;
    case 13:
        change = ColorChange13;
        break;
    case 14:
        change = ColorChange14;
        break;
    case 15:
        change = ColorChange15;
        break;
    case 16:
        change = ColorChange16;
        break;
    case 17:
        change = ColorChange17;
        break;
    case 18:
        change = ColorChange18;
        break;
    case 19:
        change = ColorChange19;
        break;
    }
    red = 1;
    green = 1;
    blue = 1;
    s = 0;
    for (row = 0; row < height; row++) {
        d = dest + (y + row) * screenWidth + x - 1;
        step = 0;
        switch (mode) {
        case 0:
            s = source + (srcY + row) * imageWidth + srcX - 1;
            step = 1;
            break;
        case 1:
            s = source + (srcY + width) * imageWidth + (srcX + row);
            step = -imageWidth;
            break;
        case 2:
            s = source + (srcY + height - 1 - row) * imageWidth + srcX + width;
            step = -1;
            break;
        case 3:
            s = source + (srcY - 1) * imageWidth + (srcX + height - 1 - row);
            step = imageWidth;
            break;
        case 4:
            s = source + (srcY + row) * imageWidth + srcX + width;
            step = -1;
            break;
        case 5:
            s = source + (srcY + width) * imageWidth + (srcX + height - 1 - row);
            step = -imageWidth;
            break;
        case 6:
            s = source + (srcY + height - 1 - row) * imageWidth + srcX - 1;
            step = 1;
            break;
        case 7:
            s = source + (srcY - 1) * imageWidth + (srcX + row);
            step = imageWidth;
            break;
        }
        for (col = 0; col < width; col++) {
            d++;
            s += step;
            if (image->palette[*s] != key) {
                red = image->palette[*s] >> 11;
                green = (image->palette[*s] & 0x7e0u) >> 6;
                blue = image->palette[*s] & 31;
                if (redLevel != 32) {
                    red = ClampChannel(redLevel * red >> 5);
                }
                if (greenLevel != 32) {
                    green = ClampChannel(greenLevel * green >> 5);
                }
                if (blueLevel != 32) {
                    blue = ClampChannel(blueLevel * blue >> 5);
                }
                change(&red, &green, &blue);
                if (alpha == 255) {
                    *d = blue | red << 11 | green << 6;
                } else {
                    old = *d;
                    inverse = 255 - alpha;
                    *d = (((red << 11) * alpha + (old >> 11 << 11) * inverse) >> 19 << 11)
                        | (((green << 6) * alpha + (old & 0x7e0) * inverse) >> 8 & 0x7e0)
                        | ((blue * alpha + (old & 31) * inverse) >> 8 & 0x1f);
                }
            }
        }
    }
}

/* Oriented RGB565 blit with brightness, opacity and a transparent key. */
void WINE_DrawImage(Image24 *image, int x, int y, int width, int height, int srcX, int srcY,
                         int flip, unsigned alpha, int level, unsigned key, ScreenImage *screen)
{
    unsigned short *source = image->pixels;
    int imageWidth = image->width;
    unsigned short *dest = screen->pixels;
    int screenWidth = screen->width;
    int screenHeight = screen->height;
    int mode, swap, step, red, green, blue;
    unsigned short *s, *d;
    int col, row;
    unsigned old;
    unsigned short inverse;

    if (source == 0 || x >= screenWidth || y >= screenHeight)
        return;
    if (x + width < 0 || y + height < 0)
        return;
    if (flip % 2 == 1) {
        swap = width;
        width = height;
        height = swap;
    }
    if (x + width >= screenWidth) {
        switch (flip) {
        case 2:
        case 4:
            srcX += width + (x - screenWidth);
            break;
        case 1:
        case 5:
            srcY += width + (x - screenWidth);
            break;
        }
        width = screenWidth - x;
    }
    if (y + height >= screenHeight) {
        switch (flip) {
        case 3:
        case 5:
            srcX += height + (y - screenHeight);
            break;
        case 2:
        case 6:
            srcY += height + (y - screenHeight);
            break;
        }
        height = screenHeight - y;
    }
    if (x < 0) {
        width += x;
        switch (flip) {
        case 0:
        case 6:
            srcX -= x;
            break;
        case 3:
        case 7:
            srcY -= x;
            break;
        }
        x = 0;
    }
    if (y < 0) {
        height += y;
        switch (flip) {
        case 0:
        case 4:
            srcY -= y;
            break;
        case 1:
        case 7:
            srcX -= y;
            break;
        }
        y = 0;
    }
    if (width <= 0 || height <= 0)
        return;
    mode = flip % 8;
    s = 0;
    for (row = 0; row < height; row++) {
        d = dest + (y + row) * screenWidth + x - 1;
        step = 0;
        switch (mode) {
        case 0:
            s = source + (srcY + row) * imageWidth + srcX - 1;
            step = 1;
            break;
        case 1:
            s = source + (srcY + width) * imageWidth + srcX + row;
            step = -imageWidth;
            break;
        case 2:
            s = source + (srcY + height - 1 - row) * imageWidth + srcX + width;
            step = -1;
            break;
        case 3:
            s = source + (srcY - 1) * imageWidth + (srcX + height - 1 - row);
            step = imageWidth;
            break;
        case 4:
            s = source + (srcY + row) * imageWidth + srcX + width;
            step = -1;
            break;
        case 5:
            s = source + (srcY + width) * imageWidth + (srcX + height - 1 - row);
            step = -imageWidth;
            break;
        case 6:
            s = source + (srcY + height - 1 - row) * imageWidth + srcX - 1;
            step = 1;
            break;
        case 7:
            s = source + (srcY - 1) * imageWidth + srcX + row;
            step = imageWidth;
            break;
        }
        for (col = 0; col < width; col++) {
            d++;
            s += step;
            if (*s != key) {
                red = *s >> 11;
                green = (*s & 0x7e0u) >> 5;
                blue = *s & 31;
                if (level != 32) {
                    red = level * red >> 5;
                    if (red > 31) red = 31;
                    green = level * green >> 5;
                    if (green > 63) green = 63;
                    blue = level * blue >> 5;
                    if (blue > 31) blue = 31;
                }
                if (alpha == 255) {
                    *d = blue | red << 11 | green << 5;
                } else {
                    old = *d;
                    inverse = 256 - alpha;
                    *d = (((red << 11) * alpha + (old >> 11 << 11) * inverse) >> 19 << 11)
                        | (((green << 5) * alpha + (old & 0x7e0) * inverse) >> 8 & 0x7e0)
                        | ((blue * alpha + (old & 31) * inverse) >> 8 & 0x1f);
                }
            }
        }
    }
}
/* Their extent[] and walk[] initializers are one constant pair, so the block is defined once. */
#include "../include/primitive.h"
extern int WINE_DIV_I_(int, int);

/* Blit a width x height block of a 16-bit image, starting at (srcX, srcY), in
   one of eight orientations, turning each pixel grey: level 16 is full grey,
   0 leaves the colour, values between mix the two (n / 16). Pixels equal to key
   keep the screen pixel. Each screen row is copied out, mixed and copied back.
   extent[] maps the block size to its size on screen; walk[] gives the source
   column and row of each screen pixel from the far corner (width - 1,
   height - 1), the screen column and the screen row. */
void WINE_DrawImageGray(unsigned short *source, int imageWidth, int unk_3, int x, int y, int width,
                        int height, unsigned short srcX, unsigned short srcY, Byte transform,
                        Byte level, unsigned key, int screenWidth, int screenHeight,
                        unsigned short *dest)
{
    int extent[8][4] = {
        { 1, 0, 0, 1 }, { 0, 1, -1, 0 }, { -1, 0, 0, -1 }, { 0, -1, 1, 0 },
        { -1, 0, 0, 1 }, { 0, -1, -1, 0 }, { 1, 0, 0, -1 }, { 0, 1, 1, 0 },
    };
    int walk[8][6] = {
        { 0, 1, 0, 0, 0, 1 }, { 0, 0, 1, 1, -1, 0 }, { 1, -1, 0, 1, 0, -1 }, { 1, 0, -1, 0, 1, 0 },
        { 1, -1, 0, 0, 0, 1 }, { 1, 0, -1, 1, -1, 0 }, { 0, 1, 0, 1, 0, -1 }, { 0, 0, 1, 0, 1, 0 },
    };
    unsigned short before[800], after[800];
    short drawWidth, drawHeight;
    int row, col;

    if (source == 0)
        return;
    if (x < 0) {
        switch (transform) {
        case 0:
        case 6:
            srcX -= x;
            width += x;
            break;
        case 1:
        case 5:
            height += x;
            break;
        case 2:
        case 4:
            width += x;
            break;
        case 3:
        case 7:
            srcY -= x;
            height += x;
            break;
        }
        if (width < 0 || height < 0)
            return;
        x = 0;
    } else if (x >= screenWidth) {
        return;
    }
    if (y < 0) {
        switch (transform) {
        case 0:
        case 4:
            srcY -= y;
            height += y;
            break;
        case 1:
        case 7:
            srcX -= y;
            width += y;
            break;
        case 2:
        case 6:
            height += y;
            break;
        case 3:
        case 5:
            width += y;
            break;
        }
        if (width < 0 || height < 0)
            return;
        y = 0;
    } else if (y == screenHeight) {
        return;
    }
    drawWidth = width * extent[transform][0] + height * extent[transform][1];
    drawHeight = width * extent[transform][2] + height * extent[transform][3];
    if (drawWidth < 0)
        drawWidth = -drawWidth;
    if (drawHeight < 0)
        drawHeight = -drawHeight;
    if (x + drawWidth <= 0 || y + drawHeight <= 0)
        return;
    if (x + drawWidth > screenWidth)
        drawWidth = screenWidth - x;
    if (y + drawHeight > screenHeight)
        drawHeight = screenHeight - y;
    for (row = 0; row < drawHeight; row++) {
        memcpy(before, dest + (y + row) * screenWidth + x, drawWidth * 2);
        for (col = 0; col < drawWidth; col++) {
            unsigned short pixel = source[srcX + (srcY + (height - 1) * walk[transform][3] + col * walk[transform][4]
                                                  + row * walk[transform][5]) * imageWidth
                                          + (width - 1) * walk[transform][0] + col * walk[transform][1]
                                          + row * walk[transform][2]];

            if (pixel == key) {
                after[col] = before[col];
            } else {
                Byte red = pixel >> 11;
                Byte green = (pixel & 0x7ff) >> 6;
                Byte blue = pixel & 31;
                /* retail sums the red field straight from the pixel */
                int gray = ((pixel >> 11) + green + blue + 1) / 3;

                if (level == 16) {
                    red = gray;
                    green = gray;
                    blue = gray;
                } else if (level != 0) {
                    Byte inverse = 16 - level;

                    red = (level * gray + inverse * red) >> 4;
                    green = (level * gray + inverse * green) >> 4;
                    blue = (level * gray + inverse * blue) >> 4;
                }
                after[col] = red << 11 | green << 6 | blue;
            }
        }
        memcpy(dest + (y + row) * screenWidth + x, after, drawWidth * 2);
    }
}

/* Blit a width x height block of a 16-bit image, starting at (srcX, srcY), in
   one of eight orientations (extent[] and walk[] as in WINE_DrawImageGray),
   fading rows from fadeStart to fadeEnd towards the screen: fade (0..31) is
   the screen weight; rows past fadeEnd, or fully faded, are left alone. Mode
   color % 19 == 0 scales the channels by red/green/blue (n / 32, clamped to 31),
   mode 1 routes them crosswise without clamping; both mix with the screen pixel
   through the 32x32 table. Other modes leave the row unchanged. Pixels equal
   to key keep the screen pixel. */
void WINE_DrawImageFade(unsigned short *source, int imageWidth, int unk_3, int x, int y, int width,
                        int height, unsigned short srcX, unsigned short srcY, Byte transform,
                        Byte *table, Byte red, Byte green, Byte blue, int fadeStart, int fadeEnd,
                        Byte color, unsigned key, int screenWidth, int screenHeight,
                        unsigned short *dest)
{
    int extent[8][4] = {
        { 1, 0, 0, 1 }, { 0, 1, -1, 0 }, { -1, 0, 0, -1 }, { 0, -1, 1, 0 },
        { -1, 0, 0, 1 }, { 0, -1, -1, 0 }, { 1, 0, 0, -1 }, { 0, 1, 1, 0 },
    };
    int walk[8][6] = {
        { 0, 1, 0, 0, 0, 1 }, { 0, 0, 1, 1, -1, 0 }, { 1, -1, 0, 1, 0, -1 }, { 1, 0, -1, 0, 1, 0 },
        { 1, -1, 0, 0, 0, 1 }, { 1, 0, -1, 1, -1, 0 }, { 0, 1, 0, 1, 0, -1 }, { 0, 0, 1, 0, 1, 0 },
    };
    unsigned short before[800], after[800];
    short drawWidth, drawHeight;
    int row, col;
    Byte fade;

    if (source == 0)
        return;
    if (x < 0) {
        switch (transform) {
        case 0:
        case 6:
            srcX -= x;
            width += x;
            break;
        case 1:
        case 5:
            height += x;
            break;
        case 2:
        case 4:
            width += x;
            break;
        case 3:
        case 7:
            srcY -= x;
            height += x;
            break;
        }
        if (width < 0 || height < 0)
            return;
        x = 0;
    } else if (x >= screenWidth) {
        return;
    }
    if (y < 0) {
        switch (transform) {
        case 0:
        case 4:
            srcY -= y;
            height += y;
            break;
        case 1:
        case 7:
            srcX -= y;
            width += y;
            break;
        case 2:
        case 6:
            height += y;
            break;
        case 3:
        case 5:
            width += y;
            break;
        }
        if (width < 0 || height < 0)
            return;
        y = 0;
    } else if (y == screenHeight) {
        return;
    }
    drawWidth = width * extent[transform][0] + height * extent[transform][1];
    drawHeight = width * extent[transform][2] + height * extent[transform][3];
    if (drawWidth < 0)
        drawWidth = -drawWidth;
    if (drawHeight < 0)
        drawHeight = -drawHeight;
    if (x + drawWidth <= 0 || y + drawHeight <= 0)
        return;
    if (x + drawWidth > screenWidth)
        drawWidth = screenWidth - x;
    if (y + drawHeight > screenHeight)
        drawHeight = screenHeight - y;
    for (row = 0; row < drawHeight; row++) {
        if (fadeStart > y + row) {
            fade = 0;
        } else if (fadeEnd > y + row) {
            fade = WINE_DIV_I_(y + row - fadeStart, fadeEnd - fadeStart) * 31;
        } else {
            continue;
        }
        if (fade == 31)
            continue;
        memcpy(before, dest + (y + row) * screenWidth + x, drawWidth * 2);
        for (col = 0; col < drawWidth; col++) {
            unsigned pixel = source[srcX + (srcY + (height - 1) * walk[transform][3] + col * walk[transform][4]
                                                  + row * walk[transform][5]) * imageWidth
                                          + (width - 1) * walk[transform][0] + col * walk[transform][1]
                                          + row * walk[transform][2]];

            if (pixel == key) {
                after[col] = before[col];
            } else {
                unsigned inverse = (Byte)(31 - fade);
                unsigned old = before[col];
                unsigned short mixed = ((pixel & 0x7e0) * inverse + (old & 0x7e0) * fade) >> 5 & 0x7e0;
                mixed |= ((pixel >> 11 << 11) * inverse + (old >> 11 << 11) * fade) >> 16 << 11;
                mixed |= ((pixel & 31) * inverse + (old & 31) * fade) >> 5 & 31;

                switch (color % 19) {
                case 0:
                    after[col] = table[ClampChannel(red * (mixed >> 11) >> 5) * 32 + (old >> 11)] << 11
                                 | table[ClampChannel(blue * (mixed & 31) >> 5) * 32 + (old & 31)]
                                 | table[ClampChannel(green * (mixed >> 6 & 31) >> 5) * 32 + (old >> 6 & 31)] << 6;
                    break;
                case 1:
                    after[col] = table[(green * (mixed >> 11) >> 5) * 32 + (old >> 6 & 31)] << 6
                                 | table[(blue * (mixed & 31) >> 5) * 32 + (old & 31)]
                                 | table[(red * (mixed >> 6 & 31) >> 5) * 32 + (old >> 11)] << 11;
                    break;
                }
            }
        }
        memcpy(dest + (y + row) * screenWidth + x, after, drawWidth * 2);
    }
}

/* Blit a width x height 16-bit image to the screen at (x, y), skipping key.
   Each source channel is scaled by red/green/blue (n / 32) and mixed with the
   screen pixel through the 32x32 channel table; color % 19 picks how the
   source channels are routed (modes 0..3, the rest leave the row unchanged).
   Each screen row is copied out, mixed and copied back. The bounds test
   compares y + width (not height) with screenHeight, as retail does. */
void WINE_DrawImagePTC(unsigned short *source, int width, int height, int x, int y, Byte *table,
                       Byte red, Byte green, Byte blue, Byte color, unsigned key, int stride,
                       int screenHeight, unsigned short *destination)
{
    unsigned short before[800], after[800];
    int w = (short)width;

    if (x > 0 && y > 0 && x + w < stride && y + w < screenHeight) {
        int row, column;

        for (row = 0; row < (short)height; row++) {
            memcpy(before, destination + x + (y + row) * stride, width * 2);
            for (column = 0; column < w; column++) {
                unsigned short pixel = source[row * width + column];
                unsigned short old;

                if (pixel == key) {
                    after[column] = before[column];
                    continue;
                }
                switch (color % 19) {
                case 0:
                    old = before[column];
                    after[column] = table[((red * (pixel >> 11)) >> 5) * 32 + (old >> 11)] << 11
                                    | table[((blue * (pixel & 31)) >> 5) * 32 + (old & 31)]
                                    | table[((green * (pixel >> 6 & 31)) >> 5) * 32 + (old >> 6 & 31)] << 6;
                    break;
                case 1:
                    old = before[column];
                    after[column] = table[((red * (pixel >> 11)) >> 5) * 32 + (old >> 6 & 31)] << 6
                                    | table[((blue * (pixel & 31)) >> 5) * 32 + (old & 31)]
                                    | table[((green * (pixel >> 6 & 31)) >> 5) * 32 + (old >> 11)] << 11;
                    break;
                case 2:
                    old = before[column];
                    after[column] = table[((red * (pixel & 31)) >> 5) * 32 + (old >> 11)] << 11
                                    | table[((blue * (pixel >> 11)) >> 5) * 32 + (old & 31)]
                                    | table[((green * (pixel >> 6 & 31)) >> 5) * 32 + (old >> 6 & 31)] << 6;
                    break;
                case 3:
                    old = before[column];
                    after[column] = table[((red * (pixel >> 11)) >> 5) * 32 + (old >> 11)] << 11
                                    | table[((green * (pixel & 31)) >> 5) * 32 + (old >> 6 & 31)] << 6
                                    | table[((blue * (pixel >> 6 & 31)) >> 5) * 32 + (old & 31)];
                    break;
                }
            }
            memcpy(destination + x + (y + row) * stride, after, w * 2);
        }
    }
}

/* WINE_DrawImageFastestScale 0x8c850: draws image scaled by scale / 1000 with
   nearest-neighbour sampling. */
void WINE_DrawImageFastestScale(Image24 *image, int x, int y, int unused, int scale, ScreenImage *screen)
{
    unsigned short *dest = screen->pixels;
    unsigned short imageWidth = image->width;
    unsigned short imageHeight = image->height;
    unsigned short *source = image->pixels;
    unsigned short screenWidth = screen->width;
    unsigned short screenHeight = screen->height;
    int width, height, row, col, sourceX, sourceY;
    double ratio;

    if (source == 0 || x >= screenWidth || y >= screenHeight)
        return;
    width = imageWidth * scale / 1000;
    if (width + x < 0)
        return;
    height = imageHeight * scale / 1000;
    if (y + height < 0)
        return;
    if (width + x > screenWidth)
        width = screenWidth - x;
    if (y + height > screenHeight)
        height = screenHeight - y;
    if (x < 0) {
        width += x;
        x = 0;
    }
    if (y < 0) {
        height += y;
        y = 0;
    }
    ratio = scale / 1000.0;
    for (row = 0; row < height; row++) {
        sourceY = row / ratio;
        if (sourceY == imageHeight - 1)
            sourceY = imageHeight - 2;
        for (col = 0; col < width; col++) {
            sourceX = col / ratio;
            if (sourceX == imageWidth - 1)
                sourceX = imageWidth - 2;
            dest[(y + row) * screenWidth + x + col] = source[sourceY * imageWidth + sourceX];
        }
    }
}

/* WINE_DrawImageFasterScale2x: draws the width x height part of image at
   twice its size (scale 2000 / 1000), skipping pixels equal to key. */
void WINE_DrawImageFasterScale2x(Image24 *image, int x, int y, int width, int height, int unk_6, int unk_7,
                                 unsigned key, ScreenImage *screen)
{
    unsigned short *dest = screen->pixels;
    int screenWidth = screen->width;
    int screenHeight = screen->height;
    unsigned short *source = image->pixels;
    unsigned short imageWidth = image->width;
    short imageHeight = image->height;
    int drawWidth, drawHeight, row, col, sourceX, sourceY;
    unsigned short rows, pixel;
    int scale = 2000; /* fixed 2x: WINE_DrawImageFastestScale's scale / 1000 */

    if (source == 0 || x >= screenWidth || y >= screenHeight)
        return;
    drawWidth = width * scale / 1000;
    if (drawWidth + x < 0)
        return;
    drawHeight = height * scale / 1000;
    if (y + drawHeight < 0)
        return;
    if (drawWidth + x > screenWidth)
        drawWidth = screenWidth - x;
    if (y + drawHeight > screenHeight)
        drawHeight = screenHeight - y;
    if (x < 0) {
        drawWidth += x;
        x = 0;
    }
    if (y < 0) {
        drawHeight += y;
        y = 0;
    }
    for (row = 0; row < drawHeight; row++) {
        sourceY = row * 0.5;
        rows = height < imageHeight ? height : imageHeight;
        if (sourceY == rows - 1)
            sourceY = rows - 2;
        for (col = 0; col < drawWidth; col++) {
            sourceX = col * 0.5;
            if (sourceX == imageWidth - 1)
                sourceX = imageWidth - 2;
            pixel = source[sourceY * imageWidth + sourceX];
            if (pixel != key)
                dest[(y + row) * screenWidth + x + col] = pixel;
        }
    }
}

/* WINE_DrawImageColor_indexed drawn at twice the size: each source pixel
   becomes two screen pixels on every other row (the second one meant to be
   averaged with the next source pixel), then a second pass fills the rows in
   between with the average of the rows above and below. Width and height are
   the source size; alpha is not used. */
void WINE_DrawImageColor_indexedScale2x(IndexedImage *image, int frame, int x, int y, int width, int height, int srcX, int srcY,
                         int flip, unsigned alpha, int redLevel, int greenLevel, int blueLevel,
                         int effect, unsigned key, ScreenImage *screen)
{
    unsigned short *dest = screen->pixels;
    int screenWidth = screen->width;
    int screenHeight = screen->height;
    unsigned char *source = image->frames[frame];
    unsigned short imageWidth = image->widths[frame];
    void (*change)(int *, int *, int *);
    int mode, swap, step, red, green, blue;
    unsigned short *d;
    int col, row;
    unsigned char *s;
    int nextRed, nextGreen, nextBlue;
    unsigned short *middle, *up, *down;
    int sum;

    if (image->frames == 0 || x > screenWidth || y > screenHeight)
        return;
    if (x + width < 0 || y + height < 0)
        return;
    if (flip % 2 == 1) {
        swap = width;
        width = height;
        height = swap;
    }
    if (x + width >= screenWidth) {
        switch (flip) {
        case 2:
        case 4:
            srcX += width + (x - screenWidth);
            break;
        case 1:
        case 5:
            srcY += width + (x - screenWidth);
            break;
        }
        width = screenWidth - x;
    }
    if (y + height >= screenHeight) {
        switch (flip) {
        case 3:
        case 5:
            srcX += height + (y - screenHeight);
            break;
        case 2:
        case 6:
            srcY += height + (y - screenHeight);
            break;
        }
        height = screenHeight - y;
    }
    if (x < 0) {
        width += x;
        switch (flip) {
        case 0:
        case 6:
            srcX -= x;
            break;
        case 3:
        case 7:
            srcY -= x;
            break;
        }
        x = 0;
    }
    if (y < 0) {
        height += y;
        switch (flip) {
        case 0:
        case 4:
            srcY -= y;
            break;
        case 1:
        case 7:
            srcX -= y;
            break;
        }
        y = 0;
    }
    if (width <= 0 || height <= 0)
        return;
    mode = flip % 8;
    switch (effect % 20) {
    default:
        change = ColorChange0;
        break;
    case 1:
        change = ColorChange1;
        break;
    case 2:
        change = ColorChange2;
        break;
    case 3:
        change = ColorChange3;
        break;
    case 4:
        change = ColorChange4;
        break;
    case 5:
        change = ColorChange5;
        break;
    case 6:
        change = ColorChange6;
        break;
    case 7:
        change = ColorChange7;
        break;
    case 8:
        change = ColorChange8;
        break;
    case 9:
        change = ColorChange9;
        break;
    case 10:
        change = ColorChange10;
        break;
    case 11:
        change = ColorChange11;
        break;
    case 12:
        change = ColorChange12;
        break;
    case 13:
        change = ColorChange13;
        break;
    case 14:
        change = ColorChange14;
        break;
    case 15:
        change = ColorChange15;
        break;
    case 16:
        change = ColorChange16;
        break;
    case 17:
        change = ColorChange17;
        break;
    case 18:
        change = ColorChange18;
        break;
    case 19:
        change = ColorChange19;
        break;
    }
    red = 1;
    green = 1;
    blue = 1;
    s = 0;
    for (row = 0; row < height - 1; row++) {
        d = dest + (y + row * 2) * screenWidth + x;
        step = 0;
        switch (mode) {
        case 0:
            s = source + (srcY + row) * imageWidth + srcX - 1;
            step = 1;
            break;
        case 1:
            s = source + (srcY + width) * imageWidth + (srcX + row);
            step = -imageWidth;
            break;
        case 2:
            s = source + (srcY + height - 1 - row) * imageWidth + srcX + width;
            step = -1;
            break;
        case 3:
            s = source + (srcY - 1) * imageWidth + (srcX + height - 1 - row);
            step = imageWidth;
            break;
        case 4:
            s = source + (srcY + row) * imageWidth + srcX + width;
            step = -1;
            break;
        case 5:
            s = source + (srcY + width) * imageWidth + (srcX + height - 1 - row);
            step = -imageWidth;
            break;
        case 6:
            s = source + (srcY + height - 1 - row) * imageWidth + srcX - 1;
            step = 1;
            break;
        case 7:
            s = source + (srcY - 1) * imageWidth + (srcX + row);
            step = imageWidth;
            break;
        }
        for (col = 0; col < width - 1; col++) {
            s += step;
            if (image->palette[*s] != key && image->palette[s[step]] != key) {
                red = image->palette[*s] >> 11;
                green = (image->palette[*s] & 0x7e0u) >> 6;
                blue = image->palette[*s] & 31;
                /* meant to be the next source pixel (s[step]), but retail reads *s again */
                nextRed = image->palette[*s] >> 11;
                nextGreen = (image->palette[*s] & 0x7e0u) >> 6;
                nextBlue = image->palette[*s] & 31;
                if (redLevel != 32) {
                    red = ClampChannel(redLevel * red >> 5);
                    nextRed = ClampChannel(nextRed * redLevel >> 5);
                }
                if (greenLevel != 32) {
                    green = ClampChannel(greenLevel * green >> 5);
                    nextGreen = ClampChannel(greenLevel * nextGreen >> 5);
                }
                if (blueLevel != 32) {
                    blue = ClampChannel(blueLevel * blue >> 5);
                    nextBlue = ClampChannel(blueLevel * nextBlue >> 5);
                }
                change(&red, &green, &blue);
                d[0] = red << 11 | green << 6 | blue;
                d[1] = (nextGreen + green) >> 1 << 6 | (nextRed + red) >> 1 << 11 | (nextBlue + blue) >> 1;
            }
            d += 2;
        }
    }
    for (row = 0; row < height - 1; row++) {
        middle = dest + (y + row * 2 + 1) * screenWidth + x;
        up = dest + (y + row * 2) * screenWidth + x;
        down = dest + (y + row * 2 + 2) * screenWidth + x;
        /* two screen pixels per source pixel, each pointer advanced once per
           pixel (the += 2 form swaps the middle/up spill slots) */
        for (col = 0; col < width - 1; col++) {
            sum = ((*up | *up << 16) & 0x07e0f81f) + ((*down | *down << 16) & 0x07e0f81f);
            sum >>= 1;
            *middle = (sum & 0xf81f) | ((sum & 0x07e00000) >> 16);
            up++;
            down++;
            middle++;
            sum = ((*up | *up << 16) & 0x07e0f81f) + ((*down | *down << 16) & 0x07e0f81f);
            sum >>= 1;
            *middle = (sum & 0xf81f) | ((sum & 0x07e00000) >> 16);
            up++;
            down++;
            middle++;
        }
    }
}

/* WINE_DrawImageEffect_indexed drawn at twice the size (see
   WINE_DrawImageColor_indexedScale2x): palette colours 0 and key are skipped
   (the next source pixel too), the channels are scaled by level / 32 (at most
   32), passed through ColorChange<effect % 20> and remapped against the screen
   pixel through the 32x32 table; both screen pixels get the result. Retail
   quirks kept: the destination row starts one pixel left of x, and mode 0
   starts at srcX instead of srcX - 1. */
void WINE_DrawImageEffect_indexedScale2x(IndexedImage *image, int frame, int x, int y, int width, int height,
                                         int srcX, int srcY, int flip, unsigned char *table, int level,
                                         int effect, unsigned key, ScreenImage *screen)
{
    unsigned short *dest = screen->pixels;
    int screenWidth = screen->width;
    int screenHeight = screen->height;
    unsigned char *source = image->frames[frame];
    short imageWidth = image->widths[frame];
    unsigned short *palette = image->palette;
    void (*change)(int *, int *, int *);
    int mode, swap, step, red, green, blue;
    unsigned short *d;
    int col, row;
    unsigned char *s;
    unsigned old;
    unsigned short color;
    unsigned short *middle, *up, *down;
    int sum;

    if (source == 0 || x >= screenWidth || y >= screenHeight)
        return;
    if (x + width < 0 || y + height < 0)
        return;
    if (flip % 2 == 1) {
        swap = width;
        width = height;
        height = swap;
    }
    if (x + width >= screenWidth) {
        switch (flip) {
        case 2:
        case 4:
            srcX += width + (x - screenWidth);
            break;
        case 1:
        case 5:
            srcY += width + (x - screenWidth);
            break;
        }
        width = screenWidth - x;
    }
    if (y + height >= screenHeight) {
        switch (flip) {
        case 3:
        case 5:
            srcX += height + (y - screenHeight);
            break;
        case 2:
        case 6:
            srcY += height + (y - screenHeight);
            break;
        }
        height = screenHeight - y;
    }
    if (x < 0) {
        width += x;
        switch (flip) {
        case 0:
        case 6:
            srcX -= x;
            break;
        case 3:
        case 7:
            srcY -= x;
            break;
        }
        x = 0;
    }
    if (y < 0) {
        height += y;
        switch (flip) {
        case 0:
        case 4:
            srcY -= y;
            break;
        case 1:
        case 7:
            srcX -= y;
            break;
        }
        y = 0;
    }
    if (width <= 0 || height <= 0)
        return;
    mode = flip % 8;
    switch (effect % 20) {
    default:
        change = ColorChange0;
        break;
    case 1:
        change = ColorChange1;
        break;
    case 2:
        change = ColorChange2;
        break;
    case 3:
        change = ColorChange3;
        break;
    case 4:
        change = ColorChange4;
        break;
    case 5:
        change = ColorChange5;
        break;
    case 6:
        change = ColorChange6;
        break;
    case 7:
        change = ColorChange7;
        break;
    case 8:
        change = ColorChange8;
        break;
    case 9:
        change = ColorChange9;
        break;
    case 10:
        change = ColorChange10;
        break;
    case 11:
        change = ColorChange11;
        break;
    case 12:
        change = ColorChange12;
        break;
    case 13:
        change = ColorChange13;
        break;
    case 14:
        change = ColorChange14;
        break;
    case 15:
        change = ColorChange15;
        break;
    case 16:
        change = ColorChange16;
        break;
    case 17:
        change = ColorChange17;
        break;
    case 18:
        change = ColorChange18;
        break;
    case 19:
        change = ColorChange19;
        break;
    }
    if (level > 32)
        level = 32;
    red = 1;
    green = 1;
    blue = 1;
    s = 0;
    for (row = 0; row < height - 1; row++) {
        d = dest + (y + row * 2) * screenWidth + x - 1;
        step = 0;
        switch (mode) {
        case 0:
            s = source + (srcY + row) * imageWidth + srcX;
            step = 1;
            break;
        case 1:
            s = source + (srcY + width) * imageWidth + (srcX + row);
            step = -imageWidth;
            break;
        case 2:
            s = source + (srcY + height - 1 - row) * imageWidth + srcX + width;
            step = -1;
            break;
        case 3:
            s = source + (srcY - 1) * imageWidth + (srcX + height - 1 - row);
            step = imageWidth;
            break;
        case 4:
            s = source + (srcY + row) * imageWidth + srcX + width;
            step = -1;
            break;
        case 5:
            s = source + (srcY + width) * imageWidth + (srcX + height - 1 - row);
            step = -imageWidth;
            break;
        case 6:
            s = source + (srcY + height - 1 - row) * imageWidth + srcX - 1;
            step = 1;
            break;
        case 7:
            s = source + (srcY - 1) * imageWidth + (srcX + row);
            step = imageWidth;
            break;
        }
        for (col = 0; col < width - 1; col++) {
            s += step;
            if (palette[*s] != 0 && palette[*s] != key && palette[s[step]] != 0 && palette[s[step]] != key) {
                red = palette[*s] >> 11;
                green = (palette[*s] & 0x7e0u) >> 6;
                blue = palette[*s] & 31;
                if (level != 32) {
                    red = level * red >> 5;
                    green = level * green >> 5;
                    blue = level * blue >> 5;
                }
                change(&red, &green, &blue);
                old = *d;
                color = table[((old & 0xf800) >> 11) * 32 + red] << 11 | table[((old & 0x7e0) >> 6) * 32 + green] << 6 | table[(old & 31) * 32 + blue];
                d[0] = color;
                d[1] = color;
            }
            d += 2;
        }
    }
    for (row = 0; row < height - 1; row++) {
        middle = dest + (y + row * 2 + 1) * screenWidth + x;
        up = dest + (y + row * 2) * screenWidth + x;
        down = dest + (y + row * 2 + 2) * screenWidth + x;
        /* two screen pixels per source pixel, each pointer advanced once per
           pixel (the += 2 form swaps the middle/up spill slots) */
        for (col = 0; col < width - 1; col++) {
            sum = ((*up | *up << 16) & 0x07e0f81f) + ((*down | *down << 16) & 0x07e0f81f);
            sum >>= 1;
            *middle = (sum & 0xf81f) | ((sum & 0x07e00000) >> 16);
            up++;
            down++;
            middle++;
            sum = ((*up | *up << 16) & 0x07e0f81f) + ((*down | *down << 16) & 0x07e0f81f);
            sum >>= 1;
            *middle = (sum & 0xf81f) | ((sum & 0x07e00000) >> 16);
            up++;
            down++;
            middle++;
        }
    }
}

/* WINE_DrawImage24 with an effect: each palette colour is split into 5-bit
   channels (green keeps its top five bits), scaled by level / 32 and clamped,
   remapped against the screen pixel through the 32x32 channel table, then
   blended with the screen pixel by the alpha plane (8-bit alpha). */
void WINE_DrawImage24Effect(Image24 *image, int x, int y, int width, int height, int srcX, int srcY,
                            int flip, int level, unsigned char *table, ScreenImage *screen)
{
    unsigned char *source = (unsigned char *)image->pixels;
    unsigned short *palette = image->palette;
    int imageWidth = image->unsignedWidth;
    int imageHeight = image->unsignedHeight;
    int screenWidth = screen->width;
    int screenHeight = screen->height;
    unsigned short *dest = screen->pixels;
    int mode, row, col, swap, step, alpha, red, green, blue;
    unsigned inverse;
    unsigned color;
    unsigned short old, oldRed, oldGreen, oldBlue;
    unsigned char *s, *a;
    unsigned short *d;

    if (source == 0 || x >= screenWidth || y >= screenHeight)
        return;
    if (x + width < 0 || y + height < 0)
        return;
    if (flip % 2 == 1) {
        swap = width;
        width = height;
        height = swap;
    }
    if (x + width >= screenWidth) {
        switch (flip) {
        case 2:
        case 4:
            srcX += width + (x - screenWidth);
            break;
        case 1:
        case 5:
            srcY += width + (x - screenWidth);
            break;
        }
        width = screenWidth - x;
    }
    if (y + height >= screenHeight) {
        switch (flip) {
        case 3:
        case 5:
            srcX += height + (y - screenHeight);
            break;
        case 2:
        case 6:
            srcY += height + (y - screenHeight);
            break;
        }
        height = screenHeight - y;
    }
    if (x < 0) {
        width += x;
        switch (flip) {
        case 0:
        case 6:
            srcX -= x;
            break;
        case 3:
        case 7:
            srcY -= x;
            break;
        }
        x = 0;
    }
    if (y < 0) {
        height += y;
        switch (flip) {
        case 0:
        case 4:
            srcY -= y;
            break;
        case 1:
        case 7:
            srcX -= y;
            break;
        }
        y = 0;
    }
    if (width <= 0 || height <= 0)
        return;
    mode = flip % 8;
    s = 0;
    for (row = 0; row < height; row++) {
        d = dest + (y + row) * screenWidth + x - 1;
        step = 0;
        switch (mode) {
        case 0:
            s = source + (srcY + row) * imageWidth + srcX - 1;
            step = 1;
            break;
        case 1:
            s = source + (srcX + row) + (srcY + width) * imageWidth;
            step = -imageWidth;
            break;
        case 2:
            s = source + (srcY + height - 1 - row) * imageWidth + srcX + width;
            step = -1;
            break;
        case 3:
            s = source + (srcY - 1) * imageWidth + (srcX + height - 1 - row);
            step = imageWidth;
            break;
        case 4:
            s = source + (srcY + row) * imageWidth + srcX + width;
            step = -1;
            break;
        case 5:
            s = source + (srcY + width) * imageWidth + (srcX + height - 1 - row);
            step = -imageWidth;
            break;
        case 6:
            s = source + (srcY + height - 1 - row) * imageWidth + srcX - 1;
            step = 1;
            break;
        case 7:
            s = source + (srcX + row) + (srcY - 1) * imageWidth;
            step = imageWidth;
            break;
        }
        a = s + (imageWidth * imageHeight * 2 >> 1);
        for (col = 0; col < width; col++) {
            s += step;
            d++;
            a += step;
            alpha = *a;
            if (alpha != 0) {
                color = palette[*s];
                red = color >> 11;
                green = (color & 0x7e0) >> 6;
                blue = color & 31;
                if (level != 32) {
                    red = level * red >> 5;
                    if (red > 31)
                        red = 31;
                    green = level * green >> 5;
                    if (green > 31)
                        green = 31;
                    blue = level * blue >> 5;
                    if (blue > 31)
                        blue = 31;
                }
                old = *d;
                oldRed = old & 0xf800;
                inverse = 255 - alpha;
                oldGreen = old & 0x7e0;
                oldBlue = old & 31;
                *d = (((table[red + ((oldRed >> 11) << 5)] << 11) * alpha + oldRed * inverse) >> 19 << 11)
                    | (((table[green + ((oldGreen >> 6) << 5)] << 6) * alpha + oldGreen * inverse) >> 8 & 0x7e0)
                    | ((table[blue + (oldBlue << 5)] * alpha + oldBlue * inverse) >> 8 & 0x1f);
            }
        }
    }
}

void WINE_DrawImage24Fastest(Image24 *image, int x, int y, ScreenImage *screen)
{
    unsigned char *source = (unsigned char *)image->pixels;
    unsigned short *palette = image->palette;
    unsigned short imageWidth = image->width;
    unsigned short imageHeight = image->height;
    int screenWidth = screen->width;
    short screenHeight = screen->height;
    unsigned short *pixels = screen->pixels;
    unsigned short width, height;
    int startX, startY, row, col, alphaOffset, alpha, blend;
    unsigned short *d;
    unsigned char *s, *a;
    unsigned short color;

    if (source == 0 || x >= screenWidth || y >= screenHeight)
        return;
    if (x + imageWidth < 0 || y + imageHeight < 0)
        return;
    width = imageWidth;
    if (x + imageWidth >= screenWidth)
        width = screenWidth - x;
    height = imageHeight;
    if (y + imageHeight >= screenHeight)
        height = screenHeight - y;
    alphaOffset = imageWidth * imageHeight * 2 >> 1;
    startX = 0;
    if (x < 0) {
        width += x;
        startX = -x;
        x = 0;
    }
    startY = 0;
    if (y < 0) {
        height += y;
        startY = -y;
        y = 0;
    }
    if (width == 0 || height == 0)
        return;
    for (row = 0; row < height; row++) {
        d = pixels + (y + row) * screenWidth + x - 1;
        s = source + (startY + row) * imageWidth + startX - 1;
        a = s + alphaOffset;
        for (col = 0; col < width; col++) {
            s++;
            d++;
            a++;
            alpha = *a;
            if (alpha != 0) {
                alpha >>= 3;
                color = palette[*s];
                blend = ((*d | *d << 16) & 0x07e0f81f) * (32 - alpha)
                      + alpha * ((color | color << 16) & 0x07e0f81f);
                blend >>= 5;
                *d = (blend & 0xf81f) | ((blend & 0x07e00000) >> 16);
            }
        }
    }
}

/* Blit a palettised image with an alpha plane (one index byte per pixel,
   followed by one alpha byte per pixel) in one of eight orientations.
   Odd modes are rotated by 90 degrees, so width and height swap. key is the
   family's transparent colour argument; this blitter uses the alpha plane. */
void WINE_DrawImage24(Image24 *image, int x, int y, int width, int height, int srcX, int srcY, int flip,
                      unsigned key, ScreenImage *screen)
{
    unsigned char *source = (unsigned char *)image->pixels;
    unsigned short *palette = image->palette;
    unsigned short imageWidth = image->width;
    unsigned short imageHeight = image->height;
    int screenWidth = screen->width;
    int screenHeight = screen->height;
    unsigned short *dest = screen->pixels;
    int mode, row, col, swap, step, alpha, blend;
    unsigned short color;
    unsigned char *s, *a;
    unsigned short *d;

    if (source == 0 || x >= screenWidth || y >= screenHeight)
        return;
    if (x + width < 0 || y + height < 0)
        return;
    if (flip % 2 == 1) {
        swap = width;
        width = height;
        height = swap;
    }
    if (x + width >= screenWidth) {
        switch (flip) {
        case 2:
        case 4:
            srcX += width + (x - screenWidth);
            break;
        case 1:
        case 5:
            srcY += width + (x - screenWidth);
            break;
        }
        width = screenWidth - x;
    }
    if (y + height >= screenHeight) {
        switch (flip) {
        case 3:
        case 5:
            srcX += height + (y - screenHeight);
            break;
        case 2:
        case 6:
            srcY += height + (y - screenHeight);
            break;
        }
        height = screenHeight - y;
    }
    if (x < 0) {
        width += x;
        switch (flip) {
        case 0:
        case 6:
            srcX -= x;
            break;
        case 3:
        case 7:
            srcY -= x;
            break;
        }
        x = 0;
    }
    if (y < 0) {
        height += y;
        switch (flip) {
        case 0:
        case 4:
            srcY -= y;
            break;
        case 1:
        case 7:
            srcX -= y;
            break;
        }
        y = 0;
    }
    if (width <= 0 || height <= 0)
        return;
    mode = flip % 8;
    s = 0;
    for (row = 0; row < height; row++) {
        d = dest + (y + row) * screenWidth + x - 1;
        step = 0;
        switch (mode) {
        case 0:
            s = source + (srcY + row) * imageWidth + srcX - 1;
            step = 1;
            break;
        case 1:
            s = source + (srcX + row) + (srcY + width) * imageWidth;
            step = -imageWidth;
            break;
        case 2:
            s = source + (srcY + height - 1 - row) * imageWidth + srcX + width;
            step = -1;
            break;
        case 3:
            s = source + (srcY - 1) * imageWidth + (srcX + height - 1 - row);
            step = imageWidth;
            break;
        case 4:
            s = source + (srcY + row) * imageWidth + srcX + width;
            step = -1;
            break;
        case 5:
            s = source + (srcY + width) * imageWidth + (srcX + height - 1 - row);
            step = -imageWidth;
            break;
        case 6:
            s = source + (srcY + height - 1 - row) * imageWidth + srcX - 1;
            step = 1;
            break;
        case 7:
            s = source + (srcX + row) + (srcY - 1) * imageWidth;
            step = imageWidth;
            break;
        }
        a = s + (imageWidth * imageHeight * 2 >> 1);
        for (col = 0; col < width; col++) {
            a += step;
            d++;
            s += step;
            alpha = *a;
            if (alpha != 0) {
                alpha >>= 3;
                color = palette[*s];
                blend = ((*d | *d << 16) & 0x07e0f81f) * (32 - alpha) + alpha * ((color | color << 16) & 0x07e0f81f);
                blend >>= 5;
                *d = (blend & 0xf81f) | ((blend & 0x07e00000) >> 16);
            }
        }
    }
}

/* Oriented RGB565 blit with brightness, opacity and a transparent key. */
void WINE_DrawImage8Mask24(Image24 *image, Image24 *mask, int x, int y,
                         int width, int height, int srcX, int srcY,
                         unsigned char flip, unsigned key, ScreenImage *screen)
{
    unsigned short *source = image->pixels;
    unsigned short imageWidth = image->width;
    unsigned short imageHeight = image->height;
    unsigned char *maskSource = (unsigned char *)mask->pixels;
    int screenWidth = screen->width;
    int screenHeight = screen->height;
    unsigned short *dest = screen->pixels;
    unsigned char mode;
    int row;
    int blend;
    unsigned short *s;
    int step;
    int alpha;
    unsigned short *d;
    int swap;
    unsigned char *a;
    int col;
    int spread;

    if (source == 0 || x >= screenWidth || y >= screenHeight)
        return;
    if (x + width < 0 || y + height < 0)
        return;
    if (flip % 2 == 1) {
        swap = width;
        width = height;
        height = swap;
    }
    if (x + width >= screenWidth) {
        switch (flip) {
        case 2:
        case 4:
            srcX += width + (x - screenWidth);
            break;
        case 1:
        case 5:
            srcY += width + (x - screenWidth);
            break;
        }
        width = screenWidth - x;
    }
    if (y + height >= screenHeight) {
        switch (flip) {
        case 3:
        case 5:
            srcX += height + (y - screenHeight);
            break;
        case 2:
        case 6:
            srcY += height + (y - screenHeight);
            break;
        }
        height = screenHeight - y;
    }
    if (x < 0) {
        width += x;
        switch (flip) {
        case 0:
        case 6:
            srcX -= x;
            break;
        case 3:
        case 7:
            srcY -= x;
            break;
        }
        x = 0;
    }
    if (y < 0) {
        height += y;
        switch (flip) {
        case 0:
        case 4:
            srcY -= y;
            break;
        case 1:
        case 7:
            srcX -= y;
            break;
        }
        y = 0;
    }
    if (width <= 0 || height <= 0)
        return;
    maskSource += imageHeight * imageWidth;
    mode = flip % 8;
    for (row = 0; row < height; row++) {
        d = dest + (y + row) * screenWidth + x - 1;
        step = 0;
        switch (mode) {
        case 0:
            s = source + (srcY + row) * imageWidth + srcX - 1;
            a = maskSource + (srcY + row) * imageWidth + srcX - 1;
            step = 1;
            break;
        case 1:
            s = source + (srcX + row) + (srcY + width) * imageWidth;
            a = maskSource + (srcX + row) + (srcY + width) * imageWidth;
            step = -imageWidth;
            break;
        case 2:
            s = source + (height + srcY - 1 - row) * imageWidth + srcX + width;
            a = maskSource + (height + srcY - 1 - row) * imageWidth + srcX + width;
            step = -1;
            break;
        case 3:
            s = source + (srcY - 1) * imageWidth + (srcX + height - 1 - row);
            a = maskSource + (srcY - 1) * imageWidth + (srcX + height - 1 - row);
            step = imageWidth;
            break;
        case 4:
            s = source + (srcY + row) * imageWidth + srcX + width;
            a = maskSource + (srcY + row) * imageWidth + srcX + width;
            step = -1;
            break;
        case 5:
            s = source + (srcY + width) * imageWidth + (srcX + height - 1 - row);
            a = maskSource + (srcY + width) * imageWidth + (srcX + height - 1 - row);
            step = -imageWidth;
            break;
        case 6:
            s = source + (height + srcY - 1 - row) * imageWidth + srcX - 1;
            a = maskSource + (height + srcY - 1 - row) * imageWidth + srcX - 1;
            step = 1;
            break;
        case 7:
            s = source + (srcX + row) + (srcY - 1) * imageWidth;
            a = maskSource + (srcX + row) + (srcY - 1) * imageWidth;
            step = imageWidth;
            break;
        }
        for (col = 0; col < width; col++) {
            d++;
            s += step;
            a += step;
            if (*a != 0 && *s != 0xf81f) {
                alpha = *a * 32 / 256;
                spread = (*s | *s << 16) & 0x07e0f81f;
                blend = (*d | *d << 16) & 0x07e0f81f;
                blend = blend * (32 - alpha) + spread * alpha;
                blend >>= 5;
                *d = (blend & 0xf81f) | ((blend & 0x07e00000) >> 16);
            }
        }
    }
}

/* Blend a palettised image with an alpha plane (one index byte per pixel,
   followed by one alpha byte per pixel) in one of eight orientations, using
   the alpha byte's top five bits as the weight. Odd modes are rotated by 90
   degrees, so width and height swap. key is unused here. */
void WINE_DrawImage24test(Image24 *image, int x, int y, int width, int height, int srcX, int srcY, unsigned char flip,
                      unsigned key, ScreenImage *screen)
{
    unsigned char *source = (unsigned char *)image->pixels;
    unsigned short *palette = image->palette;
    unsigned short imageWidth = image->width;
    int imageHeight = image->unsignedHeight;
    int screenWidth = screen->width;
    int screenHeight = screen->height;
    unsigned short *dest = screen->pixels;
    int mode, row, col, swap, step, alpha;
    unsigned old, blend;
    unsigned short color;
    unsigned char *s, *a;
    unsigned short *d;

    if (source == 0 || x >= screenWidth || y >= screenHeight)
        return;
    if (x + width < 0 || y + height < 0)
        return;
    if (flip & 1) {
        swap = width;
        width = height;
        height = swap;
    }
    if (x + width >= screenWidth) {
        switch (flip) {
        case 2:
        case 4:
            srcX += width + (x - screenWidth);
            break;
        case 1:
        case 5:
            srcY += width + (x - screenWidth);
            break;
        }
        width = screenWidth - x;
    }
    if (y + height >= screenHeight) {
        switch (flip) {
        case 3:
        case 5:
            srcX += height + (y - screenHeight);
            break;
        case 2:
        case 6:
            srcY += height + (y - screenHeight);
            break;
        }
        height = screenHeight - y;
    }
    if (x < 0) {
        width += x;
        switch (flip) {
        case 0:
        case 6:
            srcX -= x;
            break;
        case 3:
        case 7:
            srcY -= x;
            break;
        }
        x = 0;
    }
    if (y < 0) {
        height += y;
        switch (flip) {
        case 0:
        case 4:
            srcY -= y;
            break;
        case 1:
        case 7:
            srcX -= y;
            break;
        }
        y = 0;
    }
    if (width <= 0 || height <= 0)
        return;
    mode = flip % 8;
    for (row = 0; row < height; row++) {
        d = dest + (y + row) * screenWidth + x - 1;
        switch (mode) {
        case 0:
            s = source + (srcY + row) * imageWidth + srcX - 1;
            step = 1;
            break;
        case 1:
            s = source + (srcX + row) + (srcY + width) * imageWidth;
            step = -imageWidth;
            break;
        case 2:
            s = source + (srcY + height - 1 - row) * imageWidth + srcX + width;
            step = -1;
            break;
        case 3:
            s = source + (srcY - 1) * imageWidth + (srcX + height - 1 - row);
            step = imageWidth;
            break;
        case 4:
            s = source + (srcY + row) * imageWidth + srcX + width;
            step = -1;
            break;
        case 5:
            s = source + (srcY + width) * imageWidth + (srcX + height - 1 - row);
            step = -imageWidth;
            break;
        case 6:
            s = source + (srcY + height - 1 - row) * imageWidth + srcX - 1;
            step = 1;
            break;
        case 7:
            s = source + (srcX + row) + (srcY - 1) * imageWidth;
            step = imageWidth;
            break;
        }
        a = s + (imageWidth * imageHeight * 2 >> 1);
        for (col = 0; col < width; col++) {
            d++;
            s += step;
            a += step;
            alpha = *a >> 3;
            if (alpha) {
                color = palette[*s];
                blend = (color << 16) | color;
                old = *d;
                old = ((old << 16) | old) & 0x07e0f81f;
                blend &= 0x07e0f81f;
                blend -= old;
                blend *= alpha;
                blend = ((blend >> 5) + old) & 0x07e0f81f;
                *d = blend | blend >> 16;
            }
        }
    }
}
static inline int ClampGreen(int value)
{
    return value > 63 ? 63 : value;
}

void WINE_DrawImage24alpha(Image24 *image, int x, int y, int width, int height, int srcX, int srcY,
                           int flip, int level, int alpha, ScreenImage *screen)
{
    unsigned char *source = (unsigned char *)image->pixels;
    unsigned short *palette = image->palette;
    unsigned short imageWidth = image->width;
    unsigned short imageHeight = image->height;
    int screenWidth = screen->width;
    int screenHeight = screen->height;
    unsigned short *dest = screen->pixels;
    int mode, row, step, opacity, red, green, blue;
    unsigned old;
    unsigned short color;
    unsigned char *s, *a, *sourceRow;
    unsigned short *d;
    int col, swap;

    if (alpha > 254)
        alpha = 256;
    if (source == 0 || x >= screenWidth || y >= screenHeight)
        return;
    if (x + width < 0 || y + height < 0)
        return;
    if (flip % 2 == 1) {
        swap = width;
        width = height;
        height = swap;
    }
    if (x + width >= screenWidth) {
        switch (flip) {
        case 2:
        case 4:
            srcX += width + (x - screenWidth);
            break;
        case 1:
        case 5:
            srcY += width + (x - screenWidth);
            break;
        }
        width = screenWidth - x;
    }
    if (y + height >= screenHeight) {
        switch (flip) {
        case 3:
        case 5:
            srcX += height + (y - screenHeight);
            break;
        case 2:
        case 6:
            srcY += height + (y - screenHeight);
            break;
        }
        height = screenHeight - y;
    }
    if (x < 0) {
        width += x;
        switch (flip) {
        case 0:
        case 6:
            srcX -= x;
            break;
        case 3:
        case 7:
            srcY -= x;
            break;
        }
        x = 0;
    }
    if (y < 0) {
        height += y;
        switch (flip) {
        case 0:
        case 4:
            srcY -= y;
            break;
        case 1:
        case 7:
            srcX -= y;
            break;
        }
        y = 0;
    }
    if (width <= 0 || height <= 0)
        return;
    mode = flip % 8;
    s = 0;
    for (row = 0; row < height; row++) {
        d = dest + (y + row) * screenWidth + x - 1;
        step = 0;
        sourceRow = source + (srcY + row) * imageWidth;
        switch (mode) {
        case 0:
            s = sourceRow + srcX - 1;
            step = 1;
            break;
        case 1:
            s = source + (srcX + row) + (srcY + width) * imageWidth;
            step = -imageWidth;
            break;
        case 2:
            s = source + (srcY + height - 1 - row) * imageWidth + srcX + width;
            step = -1;
            break;
        case 3:
            s = source + (srcY - 1) * imageWidth + (srcX + height - 1 - row);
            step = imageWidth;
            break;
        case 4:
            s = sourceRow + srcX + width;
            step = -1;
            break;
        case 5:
            s = source + (srcY + width) * imageWidth + (srcX + height - 1 - row);
            step = -imageWidth;
            break;
        case 6:
            s = source + (srcY + height - 1 - row) * imageWidth + srcX - 1;
            step = 1;
            break;
        case 7:
            s = source + (srcX + row) + (srcY - 1) * imageWidth;
            step = imageWidth;
            break;
        }
        a = s + (imageWidth * imageHeight * 2 >> 1);
        for (col = 0; col < width; col++) {
            s += step;
            d++;
            a += step;
            if (*a != 0) {
                color = palette[*s];
                red = color >> 11;
                green = (color & 0x7e0u) >> 5;
                blue = color & 31;
                opacity = alpha * *a >> 8;
                if (level != 32) {
                    red = ClampChannel(level * red >> 5);
                    green = ClampGreen(level * green * 2 >> 6);
                    blue = ClampChannel(level * blue >> 5);
                }
                if (opacity == 255) {
                    *d = red << 11 | green << 5 | blue;
                } else {
                    old = *d;
                    *d = (((256 - opacity) * (old >> 11) * 0x800 + (red << 11) * opacity) >> 19 << 11)
                        | (((256 - opacity) * (old & 0x7e0) + (green << 5) * opacity) >> 8 & 0x7e0)
                        | ((opacity * blue + (256 - opacity) * (old & 31)) >> 8 & 0x1f);
                }
            }
        }
    }
}

void WINE_DrawImage24coloralpha(Image24 *image, int x, int y, int width, int height, int srcX, int srcY,
                                int flip, int effect, int level, int alpha, ScreenImage *screen)
{
    unsigned char *source = (unsigned char *)image->pixels;
    unsigned short *palette = image->palette;
    int imageWidth = image->unsignedWidth;
    int imageHeight = image->unsignedHeight;
    int screenWidth = screen->width;
    int screenHeight = screen->height;
    unsigned short *dest = screen->pixels;
    void (*change)(int *, int *, int *);
    int mode, row, step, opacity, red, green, blue;
    unsigned old;
    unsigned char *s, *a, *sourceRow;
    unsigned short *d;
    int col;

    if (alpha > 254)
        alpha = 256;
    if (source == 0 || x >= screenWidth || y >= screenHeight)
        return;
    if (x + width < 0 || y + height < 0)
        return;
    if (flip % 2 == 1) {
        /* Retail swaps through red (it stores the width
           into red's stack slot), so the channel doubles as the swap temporary. */
        red = width;
        width = height;
        height = red;
    }
    if (x + width >= screenWidth) {
        switch (flip) {
        case 2:
        case 4:
            srcX += width + (x - screenWidth);
            break;
        case 1:
        case 5:
            srcY += width + (x - screenWidth);
            break;
        }
        width = screenWidth - x;
    }
    if (y + height >= screenHeight) {
        switch (flip) {
        case 3:
        case 5:
            srcX += height + (y - screenHeight);
            break;
        case 2:
        case 6:
            srcY += height + (y - screenHeight);
            break;
        }
        height = screenHeight - y;
    }
    if (x < 0) {
        width += x;
        switch (flip) {
        case 0:
        case 6:
            srcX -= x;
            break;
        case 3:
        case 7:
            srcY -= x;
            break;
        }
        x = 0;
    }
    if (y < 0) {
        height += y;
        switch (flip) {
        case 0:
        case 4:
            srcY -= y;
            break;
        case 1:
        case 7:
            srcX -= y;
            break;
        }
        y = 0;
    }
    if (width <= 0 || height <= 0)
        return;
    mode = flip % 8;
    switch (effect % 19) {
    default:
        change = ColorChange0;
        break;
    case 1:
        change = ColorChange1;
        break;
    case 2:
        change = ColorChange2;
        break;
    case 3:
        change = ColorChange3;
        break;
    case 4:
        change = ColorChange4;
        break;
    case 5:
        change = ColorChange5;
        break;
    case 6:
        change = ColorChange6;
        break;
    case 7:
        change = ColorChange7;
        break;
    case 8:
        change = ColorChange8;
        break;
    case 9:
        change = ColorChange9;
        break;
    case 10:
        change = ColorChange10;
        break;
    case 11:
        change = ColorChange11;
        break;
    case 12:
        change = ColorChange12;
        break;
    case 13:
        change = ColorChange13;
        break;
    case 14:
        change = ColorChange14;
        break;
    case 15:
        change = ColorChange15;
        break;
    case 16:
        change = ColorChange16;
        break;
    case 17:
        change = ColorChange17;
        break;
    case 18:
        change = ColorChange18;
        break;
    }
    s = 0;
    for (row = 0; row < height; row++) {
        d = dest + (y + row) * screenWidth + x - 1;
        step = 0;
        sourceRow = source + (srcY + row) * imageWidth;
        switch (mode) {
        case 0:
            s = sourceRow + srcX - 1;
            step = 1;
            break;
        case 1:
            s = source + (srcX + row) + (srcY + width) * imageWidth;
            step = -imageWidth;
            break;
        case 2:
            s = source + (srcY + height - 1 - row) * imageWidth + srcX + width;
            step = -1;
            break;
        case 3:
            s = source + (srcY - 1) * imageWidth + (srcX + height - 1 - row);
            step = imageWidth;
            break;
        case 4:
            s = sourceRow + srcX + width;
            step = -1;
            break;
        case 5:
            s = source + (srcY + width) * imageWidth + (srcX + height - 1 - row);
            step = -imageWidth;
            break;
        case 6:
            s = source + (srcY + height - 1 - row) * imageWidth + srcX - 1;
            step = 1;
            break;
        case 7:
            s = source + (srcX + row) + (srcY - 1) * imageWidth;
            step = imageWidth;
            break;
        }
        a = s + (imageWidth * imageHeight * 2 >> 1);
        for (col = 0; col < width; col++) {
            s += step;
            d++;
            a += step;
            if (*a != 0) {
                opacity = alpha * *a >> 8;
                red = palette[*s] >> 11;
                green = (palette[*s] & 0x7e0u) >> 6;
                blue = palette[*s] & 31;
                if (level != 32) {
                    red = ClampChannel(level * red >> 5);
                    green = ClampChannel(level * green >> 5);
                    blue = ClampChannel(level * blue >> 5);
                }
                change(&red, &green, &blue);
                if (opacity == 255) {
                    *d = blue | red << 11 | green << 6;
                } else {
                    old = *d;
                    *d = (((red << 11) * opacity + (old >> 11 << 11) * (256 - opacity)) >> 19 << 11)
                        | (((green << 6) * opacity + (old & 0x7e0) * (256 - opacity)) >> 8 & 0x7e0)
                        | (((old & 31) * (256 - opacity) + opacity * blue) >> 8 & 0x1f);
                }
            }
        }
    }
}

/* Scale the indexed image and its alpha plane to width x height by
   nearest-neighbour sampling. Opaque texels (alpha >> 3 == 31) are copied,
   the others are blended into the screen. */
void WINE_DrawImage24Fastest_interp(Image24 *image, int x, int y, int width, int height,
                                    ScreenImage *screen)
{
    unsigned char *pixels = (unsigned char *)image->pixels;
    unsigned short *palette = image->palette;
    unsigned short *dest = screen->pixels;
    unsigned short iw = image->width;
    unsigned short ih = image->height;
    int sw = screen->width;
    int sh = screen->height;
    int cw, ch, sx = 0, sy = 0, row, col;
    double rx, ry;

    if (!pixels || x >= sw || y >= sh || x + width < 0 || y + height < 0) {
        return;
    }
    cw = width;
    if (x + width > sw) {
        cw = sw - x;
    }
    ch = height;
    if (y + height > sh) {
        ch = sh - y;
    }
    rx = (double)width / iw;
    if (x < 0) {
        cw += x;
        sx = (int)(-x / rx);
        x = 0;
    }
    ry = (double)height / ih;
    if (y < 0) {
        ch += y;
        sy = (int)(-y / ry);
        y = 0;
    }
    for (row = 0; row < ch; row++) {
        int py = (int)(row / ry);
        if (py >= ih) {
            py = ih - 1;
        }
        for (col = 0; col < cw; col++) {
            int px = (int)(col / rx), index, alpha;
            unsigned short color;
            if (px >= iw) {
                px = iw - 1;
            }
            index = (py + sy) * iw + px + sx;
            alpha = pixels[index + (iw * ih * 2 >> 1)];
            alpha >>= 3;
            if (alpha == 31) {
                dest[x + col + (y + row) * sw] = palette[pixels[index]];
            } else {
                int blend;
                color = palette[pixels[index]];
                blend = alpha * ((color << 16 | color) & 0x07e0f81f)
                      + ((dest[x + col + (y + row) * sw] << 16 | dest[x + col + (y + row) * sw])
                         & 0x07e0f81f) * (31 - alpha);
                blend >>= 5;
                dest[x + col + (y + row) * sw] = (blend & 0xf81f) | ((blend & 0x07e00000) >> 16);
            }
        }
    }
}

void WINE_DrawImageFaster_interp(unsigned short *source,int iw,int ih,int x,int y,int width,int height,int unused,int unused2,ScreenImage *screen) {
    int sw=screen->width;
    unsigned short sh=screen->height;
    unsigned short *dest=screen->pixels;
    int onScreen=source && x<sw && y<(short)sh && x+width>=0;
    if(onScreen && y+height>=0) {
        int xx,yy,w=width,h=height,sx=0,sy=0,row,col;
        double xs,ys;
        if(x+width>sw)w=sw-x;
        if(y+height>(short)sh)h=(short)sh-y;
        xs=(double)width/iw;
        if(x<0){w+=x;sx=-x/xs;x=0;}
        ys=(double)height/ih;
        if(y<0){h+=y;sy=-y/ys;y=0;}
        int stride=sw*2;
        dest+=(y*sw+x);
        int ih1=ih-1;
        int iw1=iw-1;
        for(row=0;row<h; ++ row ) {
            yy=row/ys;
            if(yy>=ih)yy=ih1;
            yy=(yy+sy)*iw;
            col=0;
            while(col<w) {
                xx=col/xs;
                if(xx>=iw)xx=iw1;
                * ( dest + col ) = * ( source + ( xx+sx+yy ) ) ; col ++ ;
            }
            dest=(unsigned short*)((char*)dest+stride);
        }
    }
}
/* Palettised image: palette at 0, pixel indices at 8, size at 12/14 (signed,
   as in Image24; the blitter reads it into unsigned short locals). The two
   bytes at 5 and 6 multiply into the palette offset (palette bank). */

/* WINE_DrawImageFaster_interp for a palettised image: nearest-neighbour scale
   of image to width x height at (x, y); the transparent colour is skipped. */
void WINE_DrawImageFaster_Indexed_interp(IndexedPixelsImage *image, int x, int y, int width, int height, int unused,
                                         unsigned transparent, int sw, int sh, unsigned short *dest)
{
    unsigned short ih = image->height;
    unsigned char *source = (unsigned char *)image->pixels;
    unsigned short iw = image->width;
    unsigned short *palette = image->palette;
    int ox = image->unk_5;
    int oy = image->unk_6;
    if (source && x < sw && y < sh && x + width >= 0 && y + height >= 0) {
        int xx, yy, w = width, h = height, sx = 0, sy = 0, row, col;
        double xs, ys;
        if (x + width > sw) w = sw - x;
        if (y + height > sh) h = sh - y;
        xs = (double)width / iw;
        if (x < 0) { w += x; sx = (int)(-x / xs); x = 0; }
        ys = (double)height / ih;
        if (y < 0) { h += y; sy = (int)(-y / ys); y = 0; }
        palette += ox * oy;
        for (row = 0; row < h; row++) {
            yy = (int)(row / ys);
            if (yy >= ih) yy = ih - 1;
            yy = (yy + sy) * iw;
            for (col = 0; col < w; col++) {
                unsigned short pixel;
                xx = (int)(col / xs);
                if (xx >= iw) xx = iw - 1;
                pixel = palette[source[xx + sx + yy]];
                if (transparent != pixel) dest[(y + row) * sw + x + col] = pixel;
            }
        }
    }
}

/* Darken the screen through a 4-bit alpha map (two texels per byte, rows
   padded to whole bytes). Bits 8, 4 and 2 of a texel subtract a quarter, an
   eighth and a sixteenth of the pixel. flip != 0 mirrors the map horizontally. */
void WINE_DrawAlphaMap(Image24 *map, int x, int y, int width, int height, int srcX, int srcY, int flip,
                       ScreenImage *screen)
{
    int mapWidth = map->width;
    int mapHeight = map->height;
    unsigned short *dest = screen->pixels;
    unsigned char *source = (unsigned char *)map->pixels;
    int screenWidth = screen->width;
    int screenHeight = screen->height;
    int row, col, odd, alpha;
    unsigned char *s;
    unsigned short *d;
    unsigned short value, result;

    if (source == 0 || x >= screenWidth || y >= screenHeight)
        return;
    if (x + width < 0 || y + height < 0)
        return;
    if (x + width > screenWidth)
        width = screenWidth - x;
    if (height + y > screenHeight)
        height = screenHeight - y;
    if (width + srcX > mapWidth)
        width = mapWidth - srcX;
    if (height + srcY > mapHeight)
        height = mapHeight - srcY;
    if (x < 0) {
        width += x;
        srcX -= x;
        x = 0;
    }
    if (y < 0) {
        height += y;
        srcY -= y;
        y = 0;
    }
    if (flip != 0) {
        for (row = height + srcY - 1; row >= srcY; row--) {
            s = source + row * ((mapWidth + 1) >> 1) + ((mapWidth - width - srcX) >> 1);
            d = dest + (row + y - srcY) * screenWidth + x + width - 1;
            for (col = mapWidth - width - srcX; col < mapWidth - srcX; col++) {
                odd = col & 1;
                alpha = *s >> (odd * 4);
                value = *d;
                result = value;
                if (alpha & 8)
                    result = value - ((value >> 2) & 0x39c7);
                if (alpha & 4)
                    result -= (value >> 3) & 0x18c3;
                if (alpha & 2)
                    result -= (value >> 4) & 0x0841;
                *d = result;
                s += odd;
                d--;
            }
        }
    } else {
        for (row = height + srcY - 1; row >= srcY; row--) {
            s = source + row * ((mapWidth + 1) >> 1) + (srcX >> 1);
            d = dest + (row + y - srcY) * screenWidth + x;
            for (col = srcX; col < srcX + width; col++) {
                odd = col & 1;
                alpha = *s >> (odd * 4);
                value = *d;
                result = value;
                if (alpha & 8)
                    result = value - ((value >> 2) & 0x39c7);
                if (alpha & 4)
                    result -= (value >> 3) & 0x18c3;
                if (alpha & 2)
                    result -= (value >> 4) & 0x0841;
                *d++ = result;
                s += odd;
            }
        }
    }
}

/* WINE_DrawAlphaMapR 0x8f12c, 548 bytes: WINE_DrawAlphaMap darkening only the
   red channel of each pixel (masks inside bits 5-8 of the shifted value). The
   mirrored path also honours texel bit 1. Retail's shared "height + srcY - 1"
   before the flip test is crossjump head merging of both arms' first insn,
   which needs both rows allocated to the same register; the local
   declaration order is what gives that allocation. */
void WINE_DrawAlphaMapR(Image24 *map, int x, int y, int width, int height, int srcX, int srcY, int flip,
                       ScreenImage *screen)
{
    int mapWidth = map->width;
    int mapHeight = map->height;
    unsigned short *dest = screen->pixels;
    int screenWidth = screen->width;
    short screenHeight = screen->height;
    unsigned char *source = (unsigned char *)map->pixels;
    int alpha, col, odd, row;
    unsigned char *s;
    unsigned short *d;
    unsigned short value, result;

    if (x >= screenWidth || y >= screenHeight)
        return;
    if (x + width < 0 || y + height < 0)
        return;
    if (x + width > screenWidth)
        width = screenWidth - x;
    if (height + y > screenHeight)
        height = screenHeight - y;
    if (width + srcX > mapWidth)
        width = mapWidth - srcX;
    if (height + srcY > mapHeight)
        height = mapHeight - srcY;
    if (x < 0) {
        width += x;
        srcX -= x;
        x = 0;
    }
    if (y < 0) {
        height += y;
        srcY -= y;
        y = 0;
    }
    if (flip != 0) {
        for (row = height + srcY - 1; row >= srcY; row--) {
            s = source + row * ((mapWidth + 1) >> 1) + ((mapWidth - width - srcX) >> 1);
            d = dest + (row + y - srcY) * screenWidth + width + x - 1;
            for (col = mapWidth - width - srcX; col < mapWidth - srcX; col++) {
                odd = col & 1;
                alpha = *s >> (odd * 4);
                value = *d;
                result = value;
                if (alpha & 8)
                    result = value - ((value >> 2) & 0x1e0);
                if (alpha & 4)
                    result -= (value >> 3) & 0xe0;
                if (alpha & 2)
                    result -= (value >> 4) & 0x60;
                if (alpha & 1)
                    result -= (value >> 5) & 0x20;
                *d = result;
                s += odd;
                d--;
            }
        }
    } else {
        for (row = height + srcY - 1; row >= srcY; row--) {
            s = source + row * ((mapWidth + 1) >> 1) + (srcX >> 1);
            d = dest + (row + y - srcY) * screenWidth + x;
            for (col = srcX; col < srcX + width; col++) {
                odd = col & 1;
                alpha = *s >> (odd * 4);
                value = *d;
                result = value;
                if (alpha & 8)
                    result = value - ((value >> 2) & 0x1c0);
                if (alpha & 4)
                    result -= (value >> 3) & 0xc0;
                if (alpha & 2)
                    result -= (value >> 4) & 0x40;
                *d++ = result;
                s += odd;
            }
        }
    }
}

void WINE_DrawAlphaMap_interp(const Image24 *image,int x,int y,int width,int height,ScreenImage *screen) {
    unsigned short *dest=screen->pixels;
    int sw=screen->width;
    short iw=image->width,ih=image->height;
    unsigned char *source=(unsigned char *)image->pixels;
    int sh=screen->height;
    int cw,ch,sx=0,sy=0,row,col,pitch;
    double rx,ry;
    if(!source || x>=sw || y>=sh || x+width<0 || y+height<0)return;
    cw=width;if(x+width>sw)cw=sw-x;
    ch=height;if(y+height>sh)ch=sh-y;
    rx=(double)width / iw;
    if(x<0){cw+=x;sx=(int)(-x / rx);x=0;}
    ry=(double)height / ih;
    if(y<0){ch+=y;sy=(int)(-y / ry);y=0;}
    pitch=(iw+1)&~1;
    dest+=sw*y+x;
    for(row=0;row<ch;row++) {
        int py=(int)(row / ry);
        if(py>=ih)py=ih-1;
        for(col=0;col<cw;col++) {
            int px=(int)(col / rx);
            int index,alpha;
            unsigned short original,result;
            if(px>=iw)px=iw-1;
            index=(py+sy)*pitch+px+sx;
            alpha=source[index>>1]>>((index&1)*4);
            original=dest[row*sw+col];
            result=original;
            if(alpha&8)result-=((original>>1)&0x7bcf);
            if(alpha&4)result-=((original>>2)&0x39c7);
            if(alpha&2)result-=((original>>3)&0x18c3);
            if(alpha&1)result-=((original>>3)&0x0841);
            dest[row*sw+col]=result;
        }
    }
}
extern int WINE_ROOT(int);
extern int WINE_COS(int);
extern int WINE_SIN(int);
extern int __aeabi_idiv(int, int);
static inline unsigned ReadImagePixel(const Image24 *image, int x, int y)
{
    return image->pixels[x + image->width * y];
}
static inline void CopyImagePixel(const Image24 *image, int sourceX, int sourceY,
                                 unsigned short *dest, int destX, int destRow)
{
    dest[destX + destRow] = ReadImagePixel(image, sourceX, sourceY);
}

/* WINE_DrawImageVector 0x8f548: project image columns and fill adjacent samples. */
void WINE_DrawImageVector(Image24 *image, int x, int y, int angle, int rotation,
                         int unused, int distance, int pitch, int unused2,
                         unsigned short *dest)
{
    int halfWidth = image->width >> 1, halfHeight = image->height >> 1;
    int row, col, scaled;
    WINE_ROOT(halfWidth * halfWidth + halfHeight * halfHeight);
    WINE_COS(angle);
    WINE_SIN(angle);
    WINE_COS(rotation);
    WINE_SIN(rotation);
    rotation %= 360;
    scaled = distance * -halfHeight;
    for (row = -halfHeight; row < halfHeight; row++, scaled += distance) {
        for (col = -halfWidth; col < halfWidth; col++) {
            int cosine = WINE_COS(rotation), sine = WINE_SIN(rotation);
            int columnDistance = distance * __aeabi_idiv(col * cosine, 10000);
            int denominator = distance - __aeabi_idiv(col * sine, 10000);
            int dy = scaled / denominator;
            int dx = columnDistance / denominator;
            int targetX = x + dx, targetY = y + dy;
            int destRow = pitch * targetY;
            int sourceX = col + halfWidth, sourceY = row + halfHeight;
            CopyImagePixel(image, sourceX, sourceY, dest, targetX, destRow);
            if (row != halfHeight - 1)
                CopyImagePixel(image, sourceX, sourceY, dest, targetX,
                               pitch * (y + 1 + dy));
            if (col != halfWidth - 1)
                CopyImagePixel(image, sourceX, sourceY, dest, targetX + 1, destRow);
        }
    }
}

/* Scale image about the centre of the screen by 1 / scaleX, 1 / scaleY,
   blending the 2x2 source block around each sample with bilinear weights in
   the packed 0x07e0f81f form. Each corner sample is weighted in place before
   the sum, which is what keeps retail's conversion order (all four samples
   converted to float before any product). */
void DrawImageScale_biLinear(Image24 *image, float scaleX, float scaleY, ScreenImage *screen)
{
    unsigned short *source = image->pixels;
    unsigned short *dest = screen->pixels;
    short imageWidth = image->width;
    short halfWidth = imageWidth / 2;
    short halfHeight = image->height / 2;
    int screenWidth = screen->width;
    int halfScreenWidth = screen->width / 2;
    int halfScreenHeight = screen->height / 2;
    int row, col;

    if (source == 0)
        return;
    for (row = -halfScreenHeight; row < halfScreenHeight; row++, dest += screenWidth) {
        for (col = -halfScreenWidth; col < halfScreenWidth; col++) {
            float fy = (float)row / scaleY;
            float fx = (float)col / scaleX;
            int sy = fy > 0 ? fy : fy - 1;
            int sx = fx > 0 ? fx : fx - 1;

            if (sy > -halfHeight && sy < halfHeight && sx >= -halfWidth && sx < halfWidth) {
                float dy = fy - sy;
                float dx = fx - sx;
                unsigned short c = source[(sy + halfHeight) * imageWidth + sx + halfWidth];
                float p00 = (c << 16 | c) & 0x07e0f81f;
                double invY = 1.0 - dy;
                double invX = 1.0 - dx;
                float p01, p10, p11;
                int value;

                c = source[(sy + halfHeight) * imageWidth + sx + 1 + halfWidth];
                p01 = (c << 16 | c) & 0x07e0f81f;
                c = source[(sy + 1 + halfHeight) * imageWidth + sx + halfWidth];
                p10 = (c << 16 | c) & 0x07e0f81f;
                c = source[(sy + 1 + halfHeight) * imageWidth + sx + 1 + halfWidth];
                p11 = (c << 16 | c) & 0x07e0f81f;
                p00 *= (float)(invY * invX);
                p01 *= (float)(dx * invY);
                p10 *= (float)(dy * invX);
                p11 *= dx * dy;
                value = p00 + p01 + p10 + p11;
                dest[halfScreenWidth + col] = (value & 0xf81f) | ((value & 0x07e00000) >> 16);
            }
        }
    }
}

/* Scale image about the centre of the screen by scaleX / scaleY (1024 = 1:1),
   sampling a 2x2 source block per screen pixel with bilinear weights.
   Retail's arithmetic is kept as shipped: the coordinates are not shifted back
   by 10 bits, each weighted term keeps only non-positive values, the clamps are
   lower bounds and red is built from the blue sum. The clamps are conditional
   expressions (retail compares against 31/63 held in a register, which an
   if-statement's folded "<= 30" does not give), and the low and high halves of
   the packed pixel are separate sums. */
void DrawImageScale_biLinear2(Image24 *image, int scaleX, int scaleY, ScreenImage *screen)
{
    unsigned short *dest = screen->pixels;
    unsigned short *source = image->pixels;
    int imageWidth = image->width;
    short halfWidth = image->width / 2;
    short halfHeight = image->height / 2;
    int screenWidth = screen->width;
    int halfScreenWidth = screen->width / 2;
    int halfScreenHeight = screen->height / 2;
    int row, col;

    if (source == 0)
        return;
    for (row = -halfScreenHeight; row < halfScreenHeight; row++, dest += screenWidth) {
        for (col = -halfScreenWidth; col < halfScreenWidth; col++) {
            int v = (row << 10) / scaleY;
            int u = (col << 10) / scaleX;
            int sy = v, sx = u;

            if (v <= 0)
                sy = v - 1024;
            if (u <= 0)
                sx = u - 1024;
            if (sy > -halfHeight && sy < halfHeight && sx >= -halfWidth && sx < halfWidth) {
                int fy = v - sy, fx = u - sx;
                int w00 = (1024 - fy) * (1024 - fx);
                unsigned short p00 = source[(sy + halfHeight) * imageWidth + sx + halfWidth];
                int w01 = (1024 - fy) * fx;
                unsigned short p01 = source[(sy + halfHeight) * imageWidth + sx + 1 + halfWidth];
                int w10 = (1024 - fx) * fy;
                unsigned short p10, p11;
                int t00, t01, t10, t11, red, green, blue;

                p10 = source[(sy + 1 + halfHeight) * imageWidth + sx + halfWidth];
                p11 = source[(sy + 1 + halfHeight) * imageWidth + sx + 1 + halfWidth];
                t00 = (p00 & 31) * w00;
                t01 = (p01 & 31) * w01;
                t10 = (p10 & 31) * w10;
                t11 = (p11 & 31) * (fx * fy);
                blue = (t00 > 0 ? 0 : t00) + (t01 > 0 ? 0 : t01) + (t10 > 0 ? 0 : t10) + (t11 > 0 ? 0 : t11);
                red = blue;
                blue = blue < 31 ? 31 : blue;
                t00 = (p00 >> 5 & 63) * w00;
                t01 = (p01 >> 5 & 63) * w01;
                t10 = (p10 >> 5 & 63) * w10;
                t11 = (p11 >> 5 & 63) * (fx * fy);
                green = ((t00 > 0 ? 0 : t00) + (t01 > 0 ? 0 : t01) + (t10 > 0 ? 0 : t10) + (t11 > 0 ? 0 : t11)) << 5;
                green = green < 63 ? 63 : green;
                red <<= 11;
                red = red < 31 ? 31 : red;
                dest[halfScreenWidth + col] = ((red + blue + green) & 0xf81f) | ((blue + green + red) & 0x07e00000) >> 16;
            }
        }
    }
}
/* Average two RGB565 pixels through the 0x07e0f81f spread form. */
#define SPREAD565(pixel) (((pixel) | (pixel) << 16) & 0x07e0f81f)

/* Copy image to the top-left of screen at 1x (scale 10), 1.5x (15) or 2x (20).
   The scaled modes fill the new columns, then the new rows, with the average
   of their two neighbours. */
void DrawImageScale_MyInterpolation(ScreenImage *image, int scale, ScreenImage *screen)
{
    unsigned short *dest = screen->pixels;
    int columns;
    unsigned short *s;
    int row;
    unsigned short *next;
    int column;
    unsigned short *source = image->pixels;
    int mixed;
    int screenHeight = screen->height;
    int screenWidth = screen->width;
    unsigned short *middle;
    short imageWidth = image->width;
    int rows;
    short imageHeight = image->height;
    unsigned short *d;
    unsigned short *line;

    if (scale == 10) {
        for (row = 0; row < imageHeight; row++) {
            memcpy(dest, source, imageWidth * 2);
            source += imageWidth;
            dest += screenWidth;
        }
    } else if (scale == 15) {
        rows = (screenHeight * 2 + 1) / 3;
        for (row = 0; row < rows; row++) {
            s = source + row * imageWidth;
            d = dest + screenWidth * ((row * 3 + 1) >> 1);
            for (column = 0; column < (screenWidth * 2 + 1) / 3; column++) {
                *d = *s;
                s++;
                if ((column & 1) == 0) {
                    d++;
                } else {
                    mixed = (SPREAD565(*(s - 1)) + SPREAD565(*s)) >> 1;
                    d[1] = (mixed & 0xf81f) | ((mixed & 0x07e00000) >> 16);
                    d += 2;
                }
            }
        }
        for (row = 0; row < imageHeight / 2 - 1; row++) {
            line = dest + row * screenWidth * 3;
            next = dest + (row * 3 + 2) * screenWidth;
            middle = line + screenWidth;
            for (column = 0; column < screenWidth; column++) {
                mixed = (SPREAD565(line[column]) + SPREAD565(next[column])) >> 1;
                middle[column] = (mixed & 0xf81f) | ((mixed & 0x07e00000) >> 16);
            }
        }
    } else if (scale == 20) {
        rows = screenHeight / 2;
        if (rows > imageHeight)
            rows = imageHeight;
        columns = screenWidth / 2;
        if (columns > imageWidth)
            columns = imageWidth;
        for (row = 0; row < rows; row++) {
            d = dest + row * screenWidth * 2;
            s = source + row * imageWidth;
            for (column = 0; column < columns; column++) {
                *d = *s;
                s++;
                mixed = (SPREAD565(*(s - 1)) + SPREAD565(*s)) >> 1;
                d[1] = (mixed & 0xf81f) | ((mixed & 0x07e00000) >> 16);
                d += 2;
            }
        }
        for (row = 0; row < rows - 1; row++) {
            columns = imageWidth * 2;
            if (columns > screenWidth)
                columns = screenWidth;
            next = dest + (row + 1) * screenWidth * 2;
            line = next - screenWidth * 2;
            middle = line + screenWidth;
            for (column = 0; column < columns; column++) {
                mixed = (SPREAD565(line[column]) + SPREAD565(next[column])) >> 1;
                middle[column] = (mixed & 0xf81f) | ((mixed & 0x07e00000) >> 16);
            }
        }
    }
}
