/* original object 25 (0x8fde0-0x90cd4, WINE_SIN .. WINE_FillRound) as one unit: the WINE fixed-point math
   helpers and the 16-bit screen primitives, 23 of its 24 functions in retail address order, each body from its
   registered exact unit. WINE_DrawLineDot keeps its own unit: it shares the inlined Sign helper with WINE_DrawLine,
   and with two users in one unit GCC keeps Sign out of line (6 calls), while retail inlines it in both. The screen argument is the shared ScreenImage descriptor (pixels, handle, width, height: the same 12
   bytes the donor units declared locally as RasterScreen, Image or the first fields of Image24). Retail's
   read-only data of this object is the first 256 B of anchor block 0xa44a8 (WINE_SIN's sines, then
   WINE_ATAN_approximate's tangents). */
#include "../include/frame-buffer.h"
#include "../include/image.h"
#include "../include/wine-drawing.h"
#include <stddef.h>

/* WINE_SIN 0x8fde0, 92 bytes: sine of a whole-degree angle, scaled by 10000. */
int WINE_SIN(int angle)
{
    unsigned short table[91] = {
    0, 175, 349, 523, 698, 872, 1045, 1219, 1392, 1564, 1736, 1908, 2079,
    2250, 2419, 2588, 2756, 2924, 3090, 3256, 3420, 3584, 3746, 3907, 4067, 4226,
    4384, 4540, 4695, 4848, 5000, 5150, 5299, 5446, 5592, 5736, 5878, 6018, 6157,
    6293, 6428, 6561, 6691, 6820, 6947, 7071, 7193, 7314, 7431, 7547, 7660, 7771,
    7880, 7986, 8090, 8192, 8290, 8387, 8480, 8572, 8660, 8746, 8829, 8910, 8988,
    9063, 9135, 9205, 9272, 9336, 9397, 9455, 9511, 9563, 9613, 9659, 9703, 9744,
    9781, 9816, 9848, 9877, 9903, 9925, 9945, 9962, 9976, 9986, 9994, 9998, 10000
};
    int index;

    while (angle < 0) {
        angle += 360;
    }
    angle %= 360;
    if (angle <= 90) {
        return table[angle];
    }
    if (angle <= 180) {
        return table[180 - angle];
    }
    if (angle <= 270) {
        index = angle - 180;
    }
    else {
        index = 360 - angle;
    }
    return -table[index];
}

/* WINE_COS 0x8fe3c, 10 bytes */
int WINE_COS(int angle) { return WINE_SIN(angle + 90); }

/* WINE_TAN 0x8fe48, 36 bytes */
int WINE_TAN(int angle) { return 10000 * WINE_SIN(angle) / WINE_SIN(angle + 90); }

/* WINE_ATAN 0x8fe6c, 56 bytes */
int WINE_ATAN(int value) {
    int angle = 0;
    /* The original has no fallback when every distance is at least 10,000. */
    int best;
    int distance = 10000;
    do {
        int delta = value - WINE_TAN(angle);
        int sign = delta >> 31;
        delta = (delta + sign) ^ sign;
        if (distance <= delta) {
            delta = distance;
        } else {
            best = angle;
        }
        angle++;
        distance = delta;
    } while (angle != 90);
    if (value < 0) {
        return -best;
    }
    return best;
}

/* WINE_ATAN_approximate 0x8fea4, 144 bytes: the angle (degrees, 5-degree steps) of the vector (x, y). */
int WINE_ATAN_approximate(int x, int y)
{
    /* tan(5 * i degrees), scaled by 10000 */
    int table[18] = {0, 875, 1763, 2679, 3640, 4663, 5774, 7002, 8391, 10000, 11918, 14281, 17321, 21445, 27475,
                     37321, 56713, 114301};
    int angle;

    if (y == 0) {
        angle = 90;
    } else {
        int ratio = x * 10000 / y;
        int best = 100000000;
        int selected = 18;
        int difference;
        int i;

        if (ratio < 0) ratio = -ratio;
        for (i = 0; i < 18; i++) {
            difference = table[i] - ratio;
            if (difference < 0) difference = -difference;
            if (best > difference) {
                best = difference;
                selected = i;
            }
        }
        angle = selected * 5;
    }
    if (x >= 0) {
        if (y >= 0) angle = 180 - angle;
    } else if (y >= 0) {
        angle += 180;
    } else {
        angle = 360 - angle;
    }
    return angle;
}

/* WINE_DIV_I_ 0x8ff34, 18 bytes */
int WINE_DIV_I_(int a, int b) { return b ? a / b : 1; }

/* WINE_POWER 0x8ff46, 20 bytes */
int WINE_POWER(int base, int exponent) {
    int result = 1;
    int count = 0;
    while (count < exponent) { result *= base; count++; }
    return result;
}

/* WINE_ROOT 0x8ff5c, 52 bytes */
unsigned WINE_ROOT(unsigned value) {
    unsigned scaled = value * 10000u;
    int guess = 50;
    int next;
    do {
        next = (int)((scaled / (unsigned)guess + (unsigned)guess) >> 1);
        int difference = next - guess;
        if (difference < 0) difference = -difference;
        if (difference <= 10) break;
        guess = next;
    } while (1);
    return (unsigned)((next + 50) / 100);
}

/* WINE_ROOT_I. Halving is an arithmetic shift. The original
   scales in two steps; GCC only keeps the first product in r0 that way. */
/* WINE_ROOT_I 0x8ff90, 52 bytes */
int WINE_ROOT_I(int value) {
    if (value <= 0) return 0;
    int scaled = value * 100;
    int dividend = scaled * 100;
    int guess = 50;
    for (;;) {
        int next = (guess + dividend / guess) >> 1;
        int difference = next - guess;
        if (difference < 0) difference = -difference;
        if (difference <= 10) return next;
        guess = next;
    }
}

/* WINE_SQR 0x8ffc4, 6 bytes */
int WINE_SQR(int value) {
    int copy = value;
    return value * copy;
}

/* Sign: -1, 0 or 1 for the DDA step direction. Invented name (no symbol: the
   helper is always inlined). Retail's step values are SSA names created by the
   inliner, after height and pixels, which only an inlined helper reproduces. */
static inline int Sign(int value)
{
    return value > 0 ? 1 : value < 0 ? -1 : 0;
}

/* WINE_DrawLine 0x8ffca, 422 bytes: clipped DDA line, opaque or alpha blended. */
void WINE_DrawLine(int x, int y, int endX, int endY, int color, int alpha, ScreenImage *screen)
{
    int width = screen->width;
    int height = screen->height;
    unsigned short *pixels = screen->pixels;
    int steps;
    int i;
    int stepX;
    int stepY;
    int errorX;
    int errorY;
    int dx;
    int dy;
    int absX;
    int absY;

    alpha = alpha > 255 ? 255 : alpha < 0 ? 0 : alpha;
    dx = endX - x;
    dy = endY - y;
    absX = dx < 0 ? -dx : dx;
    absY = dy < 0 ? -dy : dy;
    steps = absX < absY ? absY : absX;
    if (alpha == 255) {
        stepX = Sign(dx);
        stepY = Sign(dy);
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
                pixels[y * width + x] = color;
            }
        }
    } else {
        unsigned char inverse = 256 - alpha;
        unsigned sourceRed = (color >> 11) * alpha;
        unsigned sourceGreen = ((color >> 5) & 63) * alpha;
        unsigned sourceBlue = (color & 31) * alpha;
        stepX = Sign(dx);
        stepY = Sign(dy);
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
                unsigned short *pixel = &pixels[x + y * width];
                unsigned short value = *pixel;
                *pixel = ((((value >> 11) * inverse + sourceRed) >> 8) << 11)
                    | (((((value >> 5) & 63) * inverse + sourceGreen) >> 8) << 5)
                    | (((value & 31) * inverse + sourceBlue) >> 8);
            }
        }
    }
}

/* WINE_DrawHorLine: inclusive RGB565 span.
 * NOTE: the original blend reads the following pixel. */
void WINE_DrawHorLine(int x, int y, int width, unsigned color, int alpha, ScreenImage *screen) {
    unsigned short *pixels = screen->pixels;
    unsigned short *pixel = pixels + (screen->width * y + x);
    int source = ((color | (color << 16)) & 0x07e0f81f) * (alpha >> 3);
    int inverse = 32 - (alpha >> 3);
    int index;
    if (alpha == 255) {
        for (index = 0; index <= width; index++) {
            pixel[index] = color;
        }
    } else {
        for (index = 0; index <= width; index++) {
            int next = pixel[1];
            int mixed = inverse * ((next | (next << 16)) & 0x07e0f81f) + source;
            mixed >>= 5;
            *pixel = (mixed & 0xf81f) | ((mixed & 0x07e00000) >> 16);
            pixel++;
        }
    }
}

/* WINE_DrawRect 0x90396, 126 bytes */
void WINE_DrawRect(int x, int y, int w, int h, unsigned short color, unsigned char mode, void *dst) {
    WINE_DrawLine(x, y, x + (w - 1), y, color, mode, dst);
    WINE_DrawLine(x, y, x, y + (h - 1), color, mode, dst);
    WINE_DrawLine(x + (w - 1), y, x + (w - 1), y + (h - 1), color, mode, dst);
    WINE_DrawLine(x, y + (h - 1), x + (w - 1), y + (h - 1), color, mode, dst);
}

/* WINE_DrawRectFix 0x90414, 130 bytes */
void WINE_DrawRectFix(int x, int y, int w, int h, int color, int mode, void *dst) {
    WINE_DrawLine(x + 1, y, x + (w - 1) - 1, y, color, mode, dst);
    WINE_DrawLine(x, y + 1, x, y + (h - 1) - 1, color, mode, dst);
    WINE_DrawLine(x + (w - 1), y + 1, x + (w - 1), y + (h - 1) - 1, color, mode, dst);
    WINE_DrawLine(x + 1, y + (h - 1), x + (w - 1) - 1, y + (h - 1), color, mode, dst);
}

/* WINE_DrawRectRaised: bright top/left edges and dark bottom/right edges.
 * Channels use the same 8-bit `& 255` widening as WINE_DrawRectDowned. */
void WINE_DrawRectRaised(int x, int y, int width, int height, unsigned short color,
                         unsigned char shift, unsigned char alpha, ScreenImage *screen) {
    int r = ((color >> 11) << 3) & 255;
    int g;
    int b;
    int darkR, darkG, darkB;
    unsigned short bright, dark;
    if (r + shift > 255) {
        return;
    }
    darkR = r - shift;
    if (darkR < 0) {
        return;
    }
    g = ((color >> 5) << 2) & 255;
    if (g + shift > 255) {
        return;
    }
    darkG = g - shift;
    if (darkG < 0) {
        return;
    }
    b = (color << 3) & 255;
    if (b + shift > 255) {
        return;
    }
    darkB = b - shift;
    if (darkB < 0) {
        return;
    }
    bright = (((r + shift) >> 3) << 11) | (((g + shift) >> 3) << 6) | ((b + shift) >> 3);
    WINE_DrawLine(x, y, x + (width - 1), y, bright, alpha, screen);
    WINE_DrawLine(x, y, x, y + (height - 1), bright, alpha, screen);
    dark = ((darkR >> 3) << 11) | ((darkG >> 3) << 6) | (darkB >> 3);
    WINE_DrawLine(x + (width - 1), y, x + (width - 1), y + (height - 1), dark, alpha, screen);
    WINE_DrawLine(x, y + (height - 1), x + (width - 1), y + (height - 1), dark, alpha, screen);
}

/* WINE_DrawRectDowned: dark top/left edges and bright bottom/right edges.
 * Each RGB565 channel is widened to an 8-bit value with the same `& 255` mask. */
void WINE_DrawRectDowned(int x, int y, int width, int height,
                         unsigned short color, unsigned char shift,
                         unsigned char alpha, void *screen) {
    int r = ((color >> 11) << 3) & 255;
    int brightR = r + shift;
    if (brightR > 255) {
        return;
    }
    r -= shift;
    if (r < 0) {
        return;
    }
    int g = ((color >> 5) << 2) & 255;
    int brightG = g + shift;
    if (brightG > 255) {
        return;
    }
    g -= shift;
    if (g < 0) {
        return;
    }
    int b = (color << 3) & 255;
    int brightB = b + shift;
    if (brightB > 255) {
        return;
    }
    b -= shift;
    if (b < 0) {
        return;
    }
    int right = x + (width - 1);
    r = (r >> 3) << 11;
    g = (g >> 3) << 6;
    b >>= 3;
    unsigned short dark = r | g | b;
    WINE_DrawLine(x, y, right, y, dark, alpha, screen);
    int bottom = y + (height - 1);
    WINE_DrawLine(x, y, x, bottom, dark, alpha, screen);
    brightR = (brightR >> 3) << 11;
    brightG = (brightG >> 3) << 6;
    brightB >>= 3;
    unsigned short bright = brightR | brightG | brightB;
    WINE_DrawLine(right, y, right, bottom, bright, alpha, screen);
    WINE_DrawLine(x, bottom, right, bottom, bright, alpha, screen);
}

static int clamp(int value, int maximum) {
    return value > maximum ? maximum : (value < 0 ? 0 : value);
}

/* WINE_FillRect 0x90654, 124 bytes */
void WINE_FillRect(int x, int y, int width, int height, unsigned color,
                   int alpha, ScreenImage *screen) {
    int row;
    if (x < 0) {
        width += x;
        x = 0;
    }
    if (y < 0) {
        height += y;
        y = 0;
    }
    x = clamp(x, screen->width);
    y = clamp(y, screen->height);
    width = clamp(width, screen->width - x);
    height = clamp(height, screen->height - y);
    width--;
    for (row = y; row - y < height; row++) {
        WINE_DrawHorLine(x, row, width, color, alpha, screen);
    }
}

/* WINE_FillRectRaised 0x906d0, 74 bytes */
void WINE_FillRectRaised(int x, int y, int width, int height, unsigned short fill, unsigned char edge,
                         unsigned char ink, ScreenImage *screen) {
    WINE_FillRect(x, y, width, height, fill, ink, screen);
    WINE_DrawRectRaised(x, y, width, height, fill, edge, ink, screen);
}

/* WINE_FillRectDowned 0x9071a, 74 bytes */
void WINE_FillRectDowned(int x, int y, int width, int height, unsigned short fill, unsigned char edge,
                         unsigned char ink, ScreenImage *screen) {
    WINE_FillRect(x, y, width, height, fill, ink, screen);
    WINE_DrawRectDowned(x, y, width, height, fill, edge, ink, screen);
}

/* WINE_DrawBlurRect (0x90764, 304 B): in-place 5-tap blur of an RGB565 rectangle.
   The rectangle coordinates are shorts. The centre pixel has weight 4 and its
   channels are formed in unsigned char, as retail's `& 255` on the green term shows. */
void WINE_DrawBlurRect(short x,short y,short w,short h,ScreenImage *screen) {
    if(x<0)x=0;
    if(y<0)y=0;
    int row,col,sw=screen->width;
    unsigned short *pixels=screen->pixels;
    for(row=y+1;row<y+h-2;row++) {
        for(col=x+1;col<x+w-2;col++) {
            unsigned short c;
            unsigned char r,g,b;
            int red,green,blue;
            c=pixels[col+1+row*sw];
            red=c>>11; green=(c>>5)&63; blue=c&31;
            c=pixels[col-1+row*sw];
            red+=c>>11; green+=(c>>5)&63; blue+=c&31;
            c=pixels[col+(row-1)*sw];
            red+=c>>11; green+=(c>>5)&63; blue+=c&31;
            c=pixels[col+(row+1)*sw];
            red+=c>>11; green+=(c>>5)&63; blue+=c&31;
            c=pixels[col+row*sw];
            r=(c>>11)<<2; g=((c>>5)&63)<<2; b=(c&31)<<2;
            red+=r; green+=g; blue+=b;
            pixels[col+row*sw]=(red>>3)<<11 | (blue>>3) | (green>>3)<<5;
        }
    }
}

/* Inlined clamp of a colour channel to 255. Called while building the packed
   colour, so the line coordinates are computed before the colour and each
   channel is clamped before the next one, as in retail. The packed RGB565
   colour is a 16-bit framebuffer pixel, held in an unsigned short. */
static inline unsigned char ClampChannel(int value)
{
    return value > 255 ? 255 : value;
}

void WINE_FillRectWaterUI(int x, int y, int width, int height, unsigned char red, unsigned char green,
                          unsigned char blue, unsigned char alpha, int screenWidth, int screenHeight,
                          unsigned short *pixels)
{
    ScreenImage screen;
    unsigned short right;
    unsigned char lightRed, lightGreen, lightBlue;
    int top;
    unsigned char bottom;
    int row, shade, step, ratio;

    screen.height = screenHeight;
    screen.width = screenWidth;
    screen.pixels = pixels;
    right = width - 1;
    lightRed = red + 70 > 255 ? 255 : red + 70;
    lightGreen = green + 70 > 255 ? 255 : green + 70;
    lightBlue = blue + 70 > 255 ? 255 : blue + 70;
    top = (unsigned char)((unsigned)height / 3);
    bottom = height * 2 / 3;
    for (row = 0; row < top; row++) {
        unsigned short colour;

        shade = row * 60 / top;
        colour = ClampChannel(red + 150 - shade) >> 3 << 11
                 | ClampChannel(green + 150 - shade) >> 3 << 6
                 | ClampChannel(blue + 150 - shade) >> 3;
        WINE_DrawLine(x, y + row, x + right, y + row, colour, alpha, &screen);
    }
    WINE_FillRect(x, y + top, right + 1, bottom - top, (green >> 3) << 6 | blue >> 3 | (red >> 3) << 11, alpha,
                  &screen);
    if (bottom != 0) {
        step = 256 / height;
        for (row = bottom; row < height; row++) {
            unsigned short colour;

            ratio = row * step * 3;
            colour = ClampChannel((ratio * (lightRed - red) >> 8) + (red * 3 - lightRed * 2)) >> 3 << 11
                     | ClampChannel((ratio * (lightGreen - green) >> 8) + (green * 3 - lightGreen * 2)) >> 3 << 6
                     | ClampChannel((ratio * (lightBlue - blue) >> 8) + (blue * 3 - lightBlue * 2)) >> 3;
            WINE_DrawLine(x, y + row, x + right, y + row, colour, alpha, &screen);
        }
    }
}

/* WINE_DrawRound 0x90a98, 204 bytes: plots the pixels of screen that lie on the
   circle of the given radius around (x, y), in fixed point (scale 10000). */
void WINE_DrawRound(int x, int y, int radius, int color, ScreenImage *screen)
{
    unsigned short *pixels = screen->pixels;
    int height = screen->height, width = screen->width;
    if (radius <= 5 || radius + x < 0 || x - radius >= width || y - radius < 0 || y - radius >= height)
        return;
    int left = x - radius, right = radius + x;
    if (left < 0)
        left = 0;
    if (right >= width)
        right = width - 1;
    /* Retail quirks: a circle above the top edge is rejected rather than clipped,
       and the bottom clip tests > height, so bottom can equal height. */
    int bottom = radius + y;
    if (bottom > height)
        bottom = height - 1;
    int squared = radius * radius * 10000;
    int iy, ix;
    for (iy = y - radius; iy <= bottom; iy++) {
        int dy = (iy - y) * (iy - y) * 10000;
        unsigned short *destination = pixels + width * iy + left;
        for (ix = left; ix <= right; ix++) {
            int dx = (ix - x) * (ix - x) * 10000;
            int difference = squared - (dy + dx);
            if (difference < 0)
                difference = -difference;
            if (difference < radius * 10000)
                *destination = color;
            destination++;
        }
    }
}

/* WINE_FillRound 0x90b64: fills the disc of the given radius around (x, y),
   opaque when alpha is 255, otherwise blended at alpha / 8 out of 32. */
void WINE_FillRound(int x, int y, int radius, unsigned short color, int alpha, ScreenImage *screen)
{
    unsigned short *pixels = screen->pixels;
    int width = screen->width, height = screen->height;
    if (radius <= 5 || radius + x < 0 || x - radius >= width || y - radius < 0 || y - radius >= height)
        return;
    int left = x - radius, right = radius + x;
    if (left < 0)
        left = 0;
    if (right >= width)
        right = width - 1;
    int bottom = radius + y;
    if (bottom > height)
        bottom = height - 1;
    int squared = radius * radius * 10000;
    int iy, ix;
    if (alpha == 255) {
        for (iy = y - radius; iy <= bottom; iy++) {
            int dy = (iy - y) * (iy - y) * 10000;
            unsigned short *destination = pixels + width * iy + left;
            for (ix = left; ix <= right; ix++) {
                int dx = (ix - x) * (ix - x) * 10000;
                int difference = squared - (dy + dx);
                if (difference >= radius * 10000)
                    *destination = color;
                destination++;
            }
        }
    } else {
        int packed = (color | color << 16) & 0x07e0f81f;
        int inverse = 32 - (alpha >> 3);
        packed *= alpha >> 3;
        for (iy = y - radius; iy <= bottom; iy++) {
            int dy = (iy - y) * (iy - y) * 10000;
            unsigned short *destination = pixels + width * iy + left;
            for (ix = left; ix <= right; ix++) {
                int dx = (ix - x) * (ix - x) * 10000;
                int difference = squared - (dy + dx);
                if (difference >= radius * 10000) {
                    int blend = packed + inverse * ((*destination | *destination << 16) & 0x07e0f81f);
                    blend >>= 5;
                    *destination = (blend & 0xfffff81f) | ((blend & 0x07e00000) >> 16);
                }
                destination++;
            }
        }
    }
}
