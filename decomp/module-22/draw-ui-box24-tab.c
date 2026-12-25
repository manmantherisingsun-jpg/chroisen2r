#include "../include/wine-drawing.h"
#include "../include/image.h"
#include "../include/touch-release.h"
#include "../include/frame-buffer.h"

/* Indexed 8-bit box source: pixels hold palette indices. */


extern unsigned short TouchPointer[2];



extern void SetTouchAreaRelease(int x, int y, int width, int height, int padding, int index);
extern signed char GetTouchAreaRelease(int x, int y);

/* DrawUIBox24Tab 0x882bc, 756 bytes */
void DrawUIBox24Tab(Image24 *image, int x, int y, int width, int height, int tab)
{
    int imageWidth = image->width;
    int imageHeight = image->height;
    unsigned short color = image->palette[((unsigned char *)image->pixels)[imageWidth / 2 + imageWidth * imageHeight / 2]];
    unsigned char alpha = ((unsigned char *)image->pixels)[imageWidth / 2 + imageWidth * 3 * imageHeight / 2];
    void *screen = getOffScreen();
    if (width > 19 && height > 19) {
        int sourceRight = imageWidth - 10;
        int sourceBottom = imageHeight - 10;
        int middleHeight = height - 20;
        int middleWidth;
        int right, bottom, rows, rest, i, position;
        WINE_DrawImage24(image, x, y, 10, 10, 0, 0, 0, 16, screen);
        right = x + width - 10;
        WINE_DrawImage24(image, right, y, 10, 10, sourceRight, 0, 0, 16, screen);
        bottom = y + height - 10;
        WINE_DrawImage24(image, right, bottom, 10, 10, sourceRight, sourceBottom, 0, 32, screen);
        WINE_DrawImage24(image, x, bottom, 10, 10, 0, sourceBottom, 0, 32, screen);
        rows = middleHeight / 10;
        position = y + 10;
        for (i = 0; i < rows; i++, position += 10) {
            WINE_DrawImage24(image, x, position, 10, 10, 0, 10, 0, 32, screen);
            WINE_DrawImage24(image, right, position, 10, 10, sourceRight, 10, 0, 32, screen);
        }
        rest = middleHeight % 10;
        if (rest) {
            WINE_DrawImage24(image, x, bottom - rest, 10, rest, 0, 10, 0, 32, screen);
            WINE_DrawImage24(image, right, bottom - rest, 10, rest, sourceRight, 10, 0, 32, screen);
        }
        middleWidth = width - 20;
        rows = middleWidth / 10;
        position = x + 10;
        for (i = 0; i < rows; i++, position += 10) {
            WINE_DrawImage24(image, position, y, 10, 10, 10, 0, 0, 16, screen);
            WINE_DrawImage24(image, position, bottom, 10, 10, 10, sourceBottom, 0, 32, screen);
        }
        rest = middleWidth % 10;
        if (rest) {
            WINE_DrawImage24(image, right - rest, y, rest, 10, 10, 0, 0, 32, screen);
            WINE_DrawImage24(image, right - rest, bottom, rest, 10, 10, sourceBottom, 0, 32, screen);
        }
        WINE_FillRect(x + 10, y + 10, middleWidth, middleHeight, color, alpha, screen);
        if (tab == 1) {
            WINE_DrawImage24Fastest(&I_Default24[11], x + width - 26, y + 4, screen);
            SetTouchAreaRelease(x + width - 26, y + 4, I_Default24[11].width, I_Default24[11].height, 10, 0);
            if (TouchAreaRelease[0].unk_c == 1 && GetTouchAreaRelease(TouchPointer[0], TouchPointer[1]) == 0)
                WINE_DrawImage24Fastest(&I_Default24[12], x + width - 30, y, screen);
        }
    }
}
