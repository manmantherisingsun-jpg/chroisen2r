#include "../include/wine-drawing.h"
#include "../include/graphics-globals.h"
#include "../include/frame-buffer.h"

/* Indexed 8-bit box source: pixels hold palette indices. */





/* DrawUIBox24fix 0x87bc4, 844 bytes */
void DrawUIBox24fix(Image24 *image, int x, int y, int width, int height, unsigned unk_6, int gap)
{
    int scale = m_scale;
    short imageWidth = image->width;
    short imageHeight = image->height;
    void *screen = getOffScreen();
    if (width >= m_scale * 20 && height >= m_scale * 20) {
        int tile = scale * 10;
        int sourceRight = imageWidth - tile;
        int sourceBottom = imageHeight - tile;
        int middleHeight = height - tile * 2;
        int right, bottom, rows, columns, restHeight, restWidth, restTop, topWidth, middleWidth;
        int i, j;
        WINE_DrawImage24(image, x, y, tile, tile, 0, 0, 0, 32, screen);
        right = x + width - tile;
        bottom = y + height - tile;
        WINE_DrawImage24(image, right, bottom, tile, tile, sourceRight, sourceBottom, 0, 32, screen);
        WINE_DrawImage24(image, x, bottom, tile, tile, 0, sourceBottom, 0, 32, screen);
        rows = middleHeight / tile;
        for (i = 0; i < rows; i++) {
            WINE_DrawImage24(image, x, y + tile * i + tile, tile, tile, 0, tile, 0, 32, screen);
            WINE_DrawImage24(image, right, y + tile * i + tile, tile, tile, sourceRight, tile, 0, 32, screen);
        }
        restHeight = middleHeight % tile;
        if (restHeight) {
            WINE_DrawImage24(image, x, bottom - restHeight, tile, restHeight, 0, tile, 0, 32, screen);
            WINE_DrawImage24(image, right, bottom - restHeight, tile, restHeight, sourceRight, tile, 0, 32, screen);
        }
        topWidth = width - tile - gap;
        columns = topWidth / tile;
        for (i = 0; i < columns; i++)
            WINE_DrawImage24(image, x + tile * i + tile, y, tile, tile, tile, 0, 0, 32, screen);
        restTop = topWidth % tile;
        if (restTop)
            WINE_DrawImage24(image, x + width - gap - restTop, y, restTop, tile, tile, 0, 0, 32, screen);
        middleWidth = width - tile * 2;
        columns = middleWidth / tile;
        for (i = 0; i < columns; i++)
            WINE_DrawImage24(image, x + tile * i + tile, bottom, tile, tile, tile, sourceBottom, 0, 32, screen);
        restWidth = middleWidth % tile;
        if (restWidth)
            WINE_DrawImage24(image, right - restWidth, bottom, restWidth, tile, tile, sourceBottom, 0, 32, screen);
        for (i = 0; i < columns; i++) {
            for (j = 0; j < rows; j++)
                WINE_DrawImage24(image, x + tile * i + tile, y + tile * j + tile, tile, tile, 10, 10, 0, 32, screen);
        }
        if (restHeight > 0)
            for (i = 0; i < columns; i++)
                WINE_DrawImage24alpha(image, x + tile * i + tile, bottom - restHeight, tile, restHeight, 10, 10, 0, 32, 255, screen);
        if (restWidth > 0) {
            for (i = 0; i < rows; i++)
                WINE_DrawImage24alpha(image, right - restWidth, y + tile * i + tile, restWidth, tile, 10, 10, 0, 32, 255, screen);
        }
        if (restWidth > 0 && restHeight > 0)
            WINE_DrawImage24alpha(image, right - restWidth, bottom - restHeight, restWidth, restHeight, 10, 10, 0,
                                  32, 255, screen);
    }
}
