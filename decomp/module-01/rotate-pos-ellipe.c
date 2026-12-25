#include "../include/frame-buffer.h"
#include "../include/effects.h"
/* Screen and effect leaves below . */
extern int WINE_COS(int angle), WINE_SIN(int angle);
extern int GetScreenSizeX(void), GetScreenSizeY(void);







void RotatePosEllipe(int centerX, int centerY, int *x, int *y, int angle) {
    int cosine = WINE_COS(angle);
    int sine = WINE_SIN(angle);
    int dx = *x - centerX;
    int dy = *y - centerY;
    int saved = *x;
    *x = (cosine * dx + ((dy * sine) << 1) + 10000 * centerX) / 10000;
    *y = ((centerX - saved) * sine + ((dy * cosine) << 1) + 20000 * centerY) / 20000;
}

void RotatePosNormal(int centerX, int centerY, short *x, short *y, int angle) {
    int cosine = WINE_COS(angle);
    int sine = WINE_SIN(angle);
    int px = *x;
    int py = *y;
    *x = (short)((cosine * (px - centerX) + (py - centerY) * sine + 10000 * centerX) / 10000);
    *y = (short)(((centerX - px) * sine + cosine * (py - centerY) + 10000 * centerY) / 10000);
}

void RotatePos(int centerX, int centerY, int *x, int *y, int angle) {
    int cosine = WINE_COS(angle);
    int sine = WINE_SIN(angle);
    int dx = *x - centerX;
    int py = *y;
    *x = (dx * cosine + sine * (centerY - py)) / 10000 + centerX;
    *y = (sine * dx + cosine * (py - centerY)) / 10000 + centerY;
}

void ChangeRWide(void) {
    unsigned short *source = offScreenBuffer.buffer->pixels;
    unsigned short *dest = offScreenBuffer2.buffer->pixels;
    int y = 0;
    while (y < GetScreenSizeY()) {
        int flipped = GetScreenSizeY() - y - 1;
        int x = 0;
        while (x < GetScreenSizeX()) {
            dest[x * GetScreenSizeY() + flipped] = source[x + GetScreenSizeX() * y];
            x++;
        }
        y++;
    }
}

int StateGoEffectSet(void) {
    unsigned char *frames = EffectSet.frames;
    unsigned char *cursor = (unsigned char *)EffSet.records + 7;
    unsigned char *end = (unsigned char *)EffSet.records + 247;
    unsigned char marker = 255;
    int changed = 0;
    do {
        unsigned char age = *cursor;
        unsigned char extra;
        if ((signed char)age >= 0) {
            *cursor = (unsigned char)(age + 1);
            changed = 1;
        }
        extra = cursor[3];
        if (extra) {
            extra = (unsigned char)(extra - 1);
            cursor[3] = extra;
            if (!extra) *cursor = extra;
        } else {
            int limit = frames[*(short *)(cursor - 3)] - 1;
            if ((signed char)*cursor >= limit) {
                unsigned char mode = cursor[2];
                if (mode == 255) *cursor = extra;
                else if (!mode) *cursor = marker;
                else {
                    cursor[2] = (unsigned char)(mode - 1);
                    *cursor = extra;
                }
            }
        }
        cursor += 12;
    } while (cursor != end);
    return changed;
}
