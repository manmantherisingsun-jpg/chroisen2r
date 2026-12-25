#include "../include/menu-state.h"
#include "../include/frame-buffer.h"
typedef struct { unsigned short *pixels; void *unknown; short width, height; } Image;
extern void WINE_DrawLine(int, int, int, int, unsigned short, unsigned char, void *);
extern void WINE_DrawImage24(Image *, int, int, unsigned short, int, int, int, int, int, void *);
extern void WINE_DrawImageFaster(Image *, int, int, unsigned short, int, int, int, int, int, void *);

#define DIGIT_BODY(name, draw, colorExpr, dimensions) \
int name(Image *image, int x, int y, unsigned value, int step, int divisor, int digits, int alignment) { \
    unsigned temp = value; \
    if (!digits) { while (temp) { temp /= 10; digits++; } if (!digits) digits = 1; } \
    int total = (unsigned)step * digits; \
    if (alignment == 1) x += total / 2; else if (alignment == 0) x += total; \
    if (!value) { \
        int position = x - step; \
        unsigned short w = image->width / divisor; \
        int h = image->height; \
        int color = colorExpr; void *screen = getOffScreen(); \
        draw(image, position, y, w, h, 0, 0, 0, color, screen); \
    } \
    int width = digits * step; int count = digits; \
    do { \
        int position = x - (unsigned char)(digits + 1 - count) * step; \
        dimensions; \
        int color = colorExpr; void *screen = getOffScreen(); \
        unsigned short w = iw / divisor; \
        unsigned short offset = ((unsigned)iw * (value % 10)) / divisor; \
        draw(image, position, y, w, h, offset, 0, 0, color, screen); \
        value /= 10; count--; \
    } while (count); \
    return width; \
}
/* DrawDigit24 0x1642c, 286 bytes */
DIGIT_BODY(DrawDigit24, WINE_DrawImage24, 32, int h = image->height; int iw = image->width)
/* DrawDigit 0x162f4, 312 bytes */
DIGIT_BODY(DrawDigit, WINE_DrawImageFaster, ClearVal, int iw = image->width; int h = image->height)
