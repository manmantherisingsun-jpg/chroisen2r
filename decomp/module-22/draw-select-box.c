#include "../include/wine-drawing.h"
#include "../include/image.h"
#include <stddef.h>

/* Sized from .dynsym (I_Default24 is 1600 bytes = 100 Image24 records). */
extern Image24 I_Default24[100];



#ifndef C2R_PORT
_Static_assert(sizeof(Image24) == 16, "guest image stride");
_Static_assert(offsetof(Image24, width) == 8, "guest image width");
#endif

enum { BORDER_INSET = 13, BORDER_EXPAND = 26, BORDER_TILE = 20, CORNER_SLACK = 5 };

/* DrawSelectBox 0x86864, 1264 bytes */
void DrawSelectBox(int x, int y, int width, int height, signed char border,
                   unsigned char shade, unsigned char alpha) {
    int outerWidth = width + border * 2 + BORDER_EXPAND;
    int cornerWidth = I_Default24[0].width;
    short tileWidth = I_Default24[4].width;
    short cornerHeight = I_Default24[0].height;
    ScreenImage *screen = getOffScreen();
    int outerHeight;
    int topHeight;
    int bottomHeight;
    int left;
    int top;
    int right;
    int bottom;
    int innerHeight;
    int innerWidth;
    int tiles;
    int index;
    int edgeY;
    int edgeX;
    int remainder;
    if (outerWidth < cornerWidth * 2) return;
    outerHeight = height + border * 2 + BORDER_EXPAND;
    if (outerHeight < (cornerHeight - CORNER_SLACK) * 2) return;
    topHeight = cornerHeight;
    bottomHeight = cornerHeight;
    if (outerHeight < cornerHeight * 2) {
        bottomHeight = outerHeight / 2 + outerHeight % 2;
        topHeight = outerHeight / 2;
    }
    left = x - border - BORDER_INSET;
    top = y - border - BORDER_INSET;
    if (alpha == 255) {
        WINE_DrawImage24(&I_Default24[0], left, top, cornerWidth, topHeight, 0, 0, 0, shade, screen);
        right = left + outerWidth - cornerWidth;
        WINE_DrawImage24(&I_Default24[1], right, top, cornerWidth, topHeight, 0, 0, 0, shade, screen);
        bottom = top + outerHeight - bottomHeight;
        WINE_DrawImage24(&I_Default24[2], right, bottom, cornerWidth, bottomHeight, 0, cornerHeight - bottomHeight, 0, shade, screen);
        WINE_DrawImage24(&I_Default24[3], left, bottom, cornerWidth, bottomHeight, 0, cornerHeight - bottomHeight, 0, shade, screen);
        innerHeight = outerHeight - cornerHeight * 2;
        tiles = innerHeight / BORDER_TILE;
        edgeY = top + cornerHeight;
        for (index = 0; index < tiles; index++) {
            WINE_DrawImage24(&I_Default24[7], left, edgeY, cornerWidth, tileWidth, 0, 0, 0, shade, screen);
            WINE_DrawImage24(&I_Default24[5], right, edgeY, cornerWidth, tileWidth, 0, 0, 0, shade, screen);
            edgeY += tileWidth;
        }
        edgeY = top + outerHeight - cornerHeight;
        remainder = innerHeight % tileWidth;
        WINE_DrawImage24(&I_Default24[7], left, edgeY - remainder, cornerWidth, remainder, 0, 0, 0, shade, screen);
        WINE_DrawImage24(&I_Default24[5], right, edgeY - remainder, cornerWidth, remainder, 0, 0, 0, shade, screen);
        innerWidth = outerWidth - cornerWidth * 2;
        tiles = innerWidth / BORDER_TILE;
        edgeX = left + cornerWidth;
        for (index = 0; index < tiles; index++) {
            WINE_DrawImage24(&I_Default24[4], edgeX, top, tileWidth, cornerHeight, 0, 0, 0, shade, screen);
            WINE_DrawImage24(&I_Default24[6], edgeX, edgeY, tileWidth, cornerHeight, 0, 0, 0, shade, screen);
            edgeX += tileWidth;
        }
        remainder = innerWidth % tileWidth;
        WINE_DrawImage24(&I_Default24[4], right - remainder, top, remainder, cornerHeight, 0, 0, 0, shade, screen);
        WINE_DrawImage24(&I_Default24[6], right - remainder, edgeY, remainder, cornerHeight, 0, 0, 0, shade, screen);
    } else {
        WINE_DrawImage24alpha(&I_Default24[0], left, top, cornerWidth, topHeight, 0, 0, 0, shade, alpha, screen);
        right = left + outerWidth - cornerWidth;
        WINE_DrawImage24alpha(&I_Default24[1], right, top, cornerWidth, topHeight, 0, 0, 0, shade, alpha, screen);
        bottom = top + outerHeight - bottomHeight;
        WINE_DrawImage24alpha(&I_Default24[2], right, bottom, cornerWidth, bottomHeight, 0, cornerHeight - bottomHeight, 0, shade, alpha, screen);
        WINE_DrawImage24alpha(&I_Default24[3], left, bottom, cornerWidth, bottomHeight, 0, cornerHeight - bottomHeight, 0, shade, alpha, screen);
        innerHeight = outerHeight - cornerHeight * 2;
        tiles = innerHeight / BORDER_TILE;
        edgeY = top + cornerHeight;
        for (index = 0; index < tiles; index++) {
            WINE_DrawImage24alpha(&I_Default24[7], left, edgeY, cornerWidth, tileWidth, 0, 0, 0, shade, alpha, screen);
            WINE_DrawImage24alpha(&I_Default24[5], right, edgeY, cornerWidth, tileWidth, 0, 0, 0, shade, alpha, screen);
            edgeY += tileWidth;
        }
        edgeY = top + outerHeight - cornerHeight;
        remainder = innerHeight % tileWidth;
        WINE_DrawImage24alpha(&I_Default24[7], left, edgeY - remainder, cornerWidth, remainder, 0, 0, 0, shade, alpha, screen);
        WINE_DrawImage24alpha(&I_Default24[5], right, edgeY - remainder, cornerWidth, remainder, 0, 0, 0, shade, alpha, screen);
        innerWidth = outerWidth - cornerWidth * 2;
        tiles = innerWidth / BORDER_TILE;
        edgeX = left + cornerWidth;
        for (index = 0; index < tiles; index++) {
            WINE_DrawImage24alpha(&I_Default24[4], edgeX, top, tileWidth, cornerHeight, 0, 0, 0, shade, alpha, screen);
            WINE_DrawImage24alpha(&I_Default24[6], edgeX, edgeY, tileWidth, cornerHeight, 0, 0, 0, shade, alpha, screen);
            edgeX += tileWidth;
        }
        remainder = innerWidth % tileWidth;
        WINE_DrawImage24alpha(&I_Default24[4], right - remainder, top, remainder, cornerHeight, 0, 0, 0, shade, alpha, screen);
        WINE_DrawImage24alpha(&I_Default24[6], right - remainder, edgeY, remainder, cornerHeight, 0, 0, 0, shade, alpha, screen);
    }
}
