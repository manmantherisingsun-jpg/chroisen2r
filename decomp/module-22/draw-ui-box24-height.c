#include "../include/wine-drawing.h"
/* DrawUIBox24Height (0x86d54), used by UI panels for vertical image tiling. */



/* DrawUIBox24Height 0x86d54, 234 bytes */
void DrawUIBox24Height(Image24 *image, int x, int y, int height) {
    int rows = (height - 20) / 10;
    int rest = (height - 20) % 10;
    int i;
    WINE_DrawImage24(image, x, y, image->width, 10, 0, 0, 0, 32, getOffScreen());
    for (i = 1; i <= rows; i++) {
        WINE_DrawImage24(image, x, y + 10 * i, image->width, 10, 10, 0, 0, 32, getOffScreen());
    }
    if (rest) {
        WINE_DrawImage24(image, x, y + 10 * i, image->width, rest, 10, 0, 0, 32, getOffScreen());
    }
    WINE_DrawImage24(image, x, y + 10 * i + rest, image->width, 10, 0, image->height - 10, 0, 32, getOffScreen());
}
