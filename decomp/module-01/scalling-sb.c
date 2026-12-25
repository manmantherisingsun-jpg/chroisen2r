#include "../include/frame-buffer.h"

extern int GetScreenSizeX(void);
extern int GetScreenSizeY(void);

/* ScallingSB: doubles the off-screen frame into offScreenBuffer3, each source
   pixel becoming a 2x2 block. When rotated, the second buffer is read with the
   screen axes swapped. */
void ScallingSB(int rotated)
{
    unsigned short *source;
    int width, height;
    unsigned short *destination;
    unsigned short *first;
    unsigned short *second;
    unsigned short pixel;
    int x, y;

    if (rotated == 0) {
        source = offScreenBuffer.buffer->pixels;
        width = GetScreenSizeX();
        height = GetScreenSizeY();
    } else {
        source = offScreenBuffer2.buffer->pixels;
        width = GetScreenSizeY();
        height = GetScreenSizeX();
    }
    destination = offScreenBuffer3.buffer->pixels;
    first = destination;
    second = destination + width * 2;
    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            pixel = *source++;
            *first++ = pixel;
            *first++ = pixel;
            *second++ = pixel;
            *second++ = pixel;
        }
        second += width * 2;
        first += width * 2;
    }
}
