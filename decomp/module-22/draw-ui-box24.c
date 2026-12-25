#include "../include/wine-drawing.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"
#include "../include/touch-release.h"
#include "../include/frame-buffer.h"

/* Indexed 8-bit box source: pixels hold palette indices. */


extern unsigned short TouchPointer[2];



extern void SetTouchAreaRelease(int x, int y, int width, int height, int padding, int index);
extern signed char GetTouchAreaRelease(int x, int y);

/* DrawUIBox24 0x877c4, 1024 bytes */
void DrawUIBox24(Image24 *image, int x, int y, int width, int height, int mode)
{
    int imageWidth = image->width;
    int imageHeight = image->height;
    int scale = m_scale;
    unsigned short color = image->palette[((unsigned char *)image->pixels)[imageWidth / 2 + imageWidth * imageHeight / 2]];
    unsigned char alpha = ((unsigned char *)image->pixels)[imageWidth / 2 + imageWidth * 3 * imageHeight / 2];
    void *screen = getOffScreen();
    if (width > 19 && height > 19) {
        int tile = scale * 10;
        int sourceRight = imageWidth - tile;
        int sourceBottom = imageHeight - tile;
        int middleHeight = height - tile * 2;
        int middleWidth, right, bottom, columns, restHeight, restWidth;
        int i;
        WINE_DrawImage24(image, x, y, tile, tile, 0, 0, 0, 32, screen);
        right = x + width - tile;
        WINE_DrawImage24(image, right, y, tile, tile, sourceRight, 0, 0, 32, screen);
        bottom = y + height - tile;
        WINE_DrawImage24(image, right, bottom, tile, tile, sourceRight, sourceBottom, 0, 32, screen);
        WINE_DrawImage24(image, x, bottom, tile, tile, 0, sourceBottom, 0, 32, screen);
        for (i = 0; i < middleHeight / (m_scale * 10); i++) {
            WINE_DrawImage24(image, x, y + tile * i + tile, tile, tile, 0, tile, 0, 32, screen);
            WINE_DrawImage24(image, right, y + tile * i + tile, tile, tile, sourceRight, tile, 0, 32, screen);
        }
        restHeight = middleHeight % tile;
        if (restHeight) {
            WINE_DrawImage24(image, x, bottom - restHeight, tile, restHeight, 0, tile, 0, 32, screen);
            WINE_DrawImage24(image, right, bottom - restHeight, tile, restHeight, sourceRight, tile, 0, 32, screen);
        }
        middleWidth = width - tile * 2;
        columns = middleWidth / tile;
        for (i = 0; i < columns; i++) {
            WINE_DrawImage24(image, x + tile * i + tile, y, tile, tile, tile, 0, 0, 32, screen);
            WINE_DrawImage24(image, x + tile * i + tile, bottom, tile, tile, tile, sourceBottom, 0, 32, screen);
        }
        restWidth = middleWidth % tile;
        if (restWidth) {
            WINE_DrawImage24(image, right - restWidth, y, restWidth, tile, tile, 0, 0, 32, screen);
            WINE_DrawImage24(image, right - restWidth, bottom, restWidth, tile, tile, sourceBottom, 0, 32, screen);
        }
        if (mode == 2) {
            int fillRows = middleHeight / 20;
            int fillColumns = middleWidth / 20;
            int j;
            for (i = 0; i < fillRows; i++)
                for (j = 0; j < fillColumns; j++)
                    WINE_DrawImage24(image, x + tile * j + tile, y + tile * i + tile, tile, tile, 10, 10, 0, 32, screen);
            for (j = 0; j < fillColumns; j++)
                WINE_DrawImage24(image, x + tile * j + tile, bottom - restHeight, tile, restHeight, 10, 10, 0, 32,
                                 screen);
            for (i = 0; i < fillRows; i++)
                WINE_DrawImage24(image, right - restWidth, y + tile * i + tile, restWidth, tile, 10, 10, 0, 32, screen);
            WINE_DrawImage24(image, right - restWidth, bottom - restHeight, restWidth, restHeight, 10, 10, 0, 32,
                             screen);
        } else {
            WINE_FillRect(x + tile, y + tile, middleWidth, middleHeight, color, alpha, screen);
            if (mode == 1) {
                WINE_DrawImage24Fastest(&I_Default24[11], x + width - 26, y + 4, screen);
                SetTouchAreaRelease(x + width - 26, y + 4, I_Default24[11].width, I_Default24[11].height, 10, 0);
                if (TouchAreaRelease[0].unk_c == 1 && GetTouchAreaRelease(TouchPointer[0], TouchPointer[1]) == 0)
                    WINE_DrawImage24Fastest(&I_Default24[12], x + width - 30, y, screen);
            }
        }
    }
}
