#include "../include/frame-buffer.h"

/* WINE_DrawLineDot 0x901e8, 430 bytes: clipped DDA line that draws every
   other visible pixel, opaque or alpha blended (WINE_DrawLine's sibling). */
/* Sign: -1, 0 or 1 for the DDA step direction. Invented name (no symbol: the
   helper is always inlined), shared with WINE_DrawLine. */
static inline int Sign(int value)
{
    return value > 0 ? 1 : value < 0 ? -1 : 0;
}

void WINE_DrawLineDot(int x, int y, int endX, int endY, unsigned short color, unsigned char alpha,
                      ScreenImage *screen)
{
    int dx = endX - x;
    int dy = endY - y;
    int width = screen->width;
    int height = screen->height;
    unsigned short *pixels = screen->pixels;
    int absX = dx < 0 ? -dx : dx;
    int absY = dy < 0 ? -dy : dy;
    int steps = absX < absY ? absY : absX;
    int stepX, stepY, i, errorX, errorY;
    char dot;

    if (alpha == 255) {
        stepX = Sign(dx);
        stepY = Sign(dy);
        dot = 0;
        errorX = errorY = 0;
        for (i = 0; i <= steps; i++) {
            errorX += absX;
            errorY += absY;
            if (errorX > steps) {
                errorX -= steps;
                x += stepX;
            }
            if (errorY > steps) {
                errorY -= steps;
                y += stepY;
            }
            if (x >= 0 && x < width && y >= 0 && y < height) {
                if (dot == 0) {
                    pixels[x + y * width] = color;
                    dot = 1;
                } else {
                    dot = 0;
                }
            }
        }
    } else {
        unsigned char inverse = 256 - alpha;
        unsigned red = (color >> 11) * alpha;
        unsigned green = ((color >> 5) & 63) * alpha;
        unsigned blue = (color & 31) * alpha;

        stepX = Sign(dx);
        stepY = Sign(dy);
        dot = 0;
        errorX = errorY = 0;
        for (i = 0; i <= steps; i++) {
            errorX += absX;
            errorY += absY;
            if (errorX > steps) {
                errorX -= steps;
                x += stepX;
            }
            if (errorY > steps) {
                errorY -= steps;
                y += stepY;
            }
            if (x >= 0 && x < width && y >= 0 && y < height) {
                if (dot == 0) {
                    unsigned short *pixel = &pixels[x + y * width];
                    unsigned short value = *pixel;
                    *pixel = ((((value >> 11) * inverse + red) >> 8) << 11)
                        | (((value & 31) * inverse + blue) >> 8)
                        | (((((value >> 5) & 63) * inverse + green) >> 8) << 5);
                    dot = 1;
                } else {
                    dot = 0;
                }
            }
        }
    }
}
