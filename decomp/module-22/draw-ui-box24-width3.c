#include "../include/wine-drawing.h"
#include "../include/graphics-globals.h"
/* DrawUIBox24Width3 (0x87388) and DrawUIBox8Width (0x888a0), called by UI panels. */





/* DrawUIBox24Width3 0x87388, 264 bytes */
void DrawUIBox24Width3(Image24 *image, int x, int y, int width, int source_x) {
    int scale = m_scale;
    int tile = 10 * scale;
    int rows = (width - 40 * scale) / tile;
    int rest = (width - 40 * scale + 120 * scale - 40 * scale) % tile;
    int i;
    WINE_DrawImage24(image, x, y, tile, image->height, 0, 0, 0, 32, getOffScreen());
    for (i = 1; i <= rows; i++) {
        WINE_DrawImage24(image, x + tile * i, y, tile, image->height, source_x, 0, 0, 32, getOffScreen());
    }
    if (rest) {
        WINE_DrawImage24(image, x + tile * i, y, rest, image->height, source_x, 0, 0, 32, getOffScreen());
    }
    WINE_DrawImage24(image, x + tile * i + rest, y, tile, image->height, image->width - tile, 0, 0, 32, getOffScreen());
}

/* DrawUIBox8Width 0x888a0, 288 bytes */
void DrawUIBox8Width(Image24 *image, int x, int y, int width) {
    int i;
    int rest;
    if (width > 127) {
        int middle = width - 40;
        WINE_DrawImageFaster(image, x, y, 20, image->height, 0, 0, 0, 0xf81f, getOffScreen());
        for (i = 1; i <= middle / 20; i++) {
            WINE_DrawImageFaster(image, x + 20 * i, y, 20, image->height, 10, 0, 0, 0xf81f, getOffScreen());
        }
        rest = middle % 20;
        if (rest) {
            WINE_DrawImageFaster(image, x + 20 * i, y, rest, image->height, 10, 0, 0, 0xf81f, getOffScreen());
        }
        WINE_DrawImageFaster(image, x + 20 * i + rest, y, 20, image->height, image->width - 20, 0, 0, 0xf81f, getOffScreen());
    } else {
        WINE_DrawImageFaster(image, x, y, width, image->height, 0, 0, 0, 0xf81f, getOffScreen());
    }
}
