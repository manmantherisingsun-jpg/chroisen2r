#include "../include/wine-drawing.h"
#include "../include/image.h"
#include "../include/graphics-globals.h"
#include "../include/frame-buffer.h"
/* DrawUIEdit -- draw the five layout editor actions. */
extern int  DpadPos[];
extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern void DrawUIBox24(Image24 *, int, int, int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);


/* DrawUIEdit 0x20b40, 324 bytes */
void DrawUIEdit(void) {
    int y = GetHScreenSizeY() - m_scale * 43;
    int width = m_scale * 42;
    int height = m_scale * 28;
    int gap = m_scale * 3;
    int step = width + gap;
    int x;
    int top;
    int index;
    DpadPos[0] = 0;
    DpadPos[1] = 0;
    x = GetHScreenSizeX() + m_scale * 10 - step * 5 / 2 + gap / 2;
    top = y - (height >> 1);
    for (index = 0; index < 5; index++) {
        Image24 *image = &I_Option24[14];
        short imageWidth;
        int drawY;
        int drawX;
        short imageHeight;
        short halfHeight;
        void *screen;
        DrawUIBox24(&I_Default24[44], x, top, width, height, 0);
        SetTouchArea(x, top, width, height, m_scale * 2, index);
        imageWidth = image->width;
        drawX = x + (width >> 1) - imageWidth / 2;
        imageHeight = image->height;
        halfHeight = (short)(imageHeight / 5) / 2;
        drawY = y - halfHeight;
        screen = getOffScreen();
        WINE_DrawImage24(image, drawX, drawY, imageWidth, (short)(imageHeight / 5),
                         0, index * imageHeight / 5, 0, 32, screen);
        x += step;
    }
}
