#include "../include/frame-buffer.h"


extern int GetScreenSizeX(void);
extern int GetScreenSizeY(void);

#define EXPAND_RGB565(pixel) (((unsigned)(pixel) | ((unsigned)(pixel) << 16)) & 0x07e0f81fU)
#define BLUR_PIXEL(index) do { \
    int sum = (int)(EXPAND_RGB565(center[index]) + EXPAND_RGB565(center[(index) + 2]) + \
                    EXPAND_RGB565(below[index]) + EXPAND_RGB565(above[index])); \
    sum >>= 2; \
    center[index] = (sum & 0xfffff81f) | ((sum & 0x07e00000) >> 16); \
} while (0)

/*
 * Row filter inlined into DrawBlurAllNew; no symbol survives, so the name is a
 * placeholder. The cursor is this parameter, separate from the caller's const
 * row start, which is why the retail code copies the row start into it.
 */
static void FUN_00015fc4_row(unsigned short *center, unsigned short *above, unsigned short *below, int count)
{
    int col = 1;
    while (col < count) {
        /* The in-place filter samples two columns to the right. */
        BLUR_PIXEL(0);
        BLUR_PIXEL(1);
        BLUR_PIXEL(2);
        BLUR_PIXEL(3);
        BLUR_PIXEL(4);
        above += 5;
        below += 5;
        col++;
        center += 5;
    }
}

/* DrawBlurAllNew 0x15fc4, 404 bytes */
void DrawBlurAllNew(void)
{
    unsigned short *pixels = offScreenBuffer.buffer->pixels;
    int count = GetScreenSizeX() / 5;
    int row;
    for (row = 1; row < GetScreenSizeY() - 2; row++) {
        unsigned short *const line = pixels + GetScreenSizeX() * row;
        FUN_00015fc4_row(line, line - GetScreenSizeX(), line + GetScreenSizeX(), count);
    }
}
