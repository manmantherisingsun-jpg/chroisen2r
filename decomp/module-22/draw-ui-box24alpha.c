#include "../include/wine-drawing.h"
#include "../include/image.h"
#include "../include/touch-release.h"
#include "../include/frame-buffer.h"

/* Indexed 8-bit box source: pixels hold palette indices. */


extern unsigned short TouchPointer[2];


extern void SetTouchAreaRelease(int x, int y, int width, int height, int padding, int index);
extern signed char GetTouchAreaRelease(int x, int y);

/* DrawUIBox24alpha 0x87f10, 940 bytes */
void DrawUIBox24alpha(Image24 *image, int x, int y, int width, int height, unsigned alpha, int tab)
{
    short imageWidth = image->width;
    short imageHeight = image->height;
    void *screen = getOffScreen();
    if (width > 19 && height > 19) {
        int sourceRight = imageWidth - 10;
        int sourceBottom = imageHeight - 10;
        int middleHeight = height - 20;
        int middleWidth;
        int right, bottom, rows, columns, restHeight, restWidth, i, j;
        WINE_DrawImage24alpha(image, x, y, 10, 10, 0, 0, 0, 32, alpha, screen);
        right = x + width - 10;
        WINE_DrawImage24alpha(image, right, y, 10, 10, sourceRight, 0, 0, 32, alpha, screen);
        bottom = y + height - 10;
        WINE_DrawImage24alpha(image, right, bottom, 10, 10, sourceRight, sourceBottom, 0, 32, alpha, screen);
        WINE_DrawImage24alpha(image, x, bottom, 10, 10, 0, sourceBottom, 0, 32, alpha, screen);
        rows = middleHeight / 10;
        for (i = 0; i < rows; i++) {
            WINE_DrawImage24alpha(image, x, y + 10 * i + 10, 10, 10, 0, 10, 0, 32, alpha, screen);
            WINE_DrawImage24alpha(image, right, y + 10 * i + 10, 10, 10, sourceRight, 10, 0, 32, alpha, screen);
        }
        restHeight = middleHeight % 10;
        if (restHeight) {
            WINE_DrawImage24alpha(image, x, bottom - restHeight, 10, restHeight, 0, 10, 0, 32, alpha, screen);
            WINE_DrawImage24alpha(image, right, bottom - restHeight, 10, restHeight, sourceRight, 10, 0, 32, alpha,
                                  screen);
        }
        middleWidth = width - 20;
        columns = middleWidth / 10;
        for (i = 0; i < columns; i++) {
            WINE_DrawImage24alpha(image, x + 10 * i + 10, y, 10, 10, 10, 0, 0, 32, alpha, screen);
            WINE_DrawImage24alpha(image, x + 10 * i + 10, bottom, 10, 10, 10, sourceBottom, 0, 32, alpha, screen);
        }
        restWidth = middleWidth % 10;
        if (restWidth) {
            WINE_DrawImage24alpha(image, right - restWidth, y, restWidth, 10, 10, 0, 0, 32, alpha, screen);
            WINE_DrawImage24alpha(image, right - restWidth, bottom, restWidth, 10, 10, sourceBottom, 0, 32, alpha,
                                  screen);
        }
        for (i = 0; i < rows; i++)
            for (j = 0; j < columns; j++)
                WINE_DrawImage24alpha(image, x + 10 * j + 10, y + 10 * i + 10, 10, 10, 10, 10, 0, 32, alpha, screen);
        for (j = 0; j < columns; j++)
            WINE_DrawImage24alpha(image, x + 10 * j + 10, bottom - restHeight, 10, restHeight, 10, 10, 0, 32, alpha, screen);
        for (i = 0; i < rows; i++)
            WINE_DrawImage24alpha(image, right - restWidth, y + 10 * i + 10, restWidth, 10, 10, 10, 0, 32, alpha, screen);
        WINE_DrawImage24alpha(image, right - restWidth, bottom - restHeight, restWidth, restHeight, 10, 10, 0, 32,
                              alpha, screen);
        if (tab == 1) {
            WINE_DrawImage24Fastest(&I_Default24[11], x + width - 26, y + 4, screen);
            SetTouchAreaRelease(x + width - 26, y + 4, I_Default24[11].width, I_Default24[11].height, 10, 0);
            if (TouchAreaRelease[0].unk_c == 1 && GetTouchAreaRelease(TouchPointer[0], TouchPointer[1]) == 0)
                WINE_DrawImage24Fastest(&I_Default24[12], x + width - 30, y, screen);
        }
    }
}
