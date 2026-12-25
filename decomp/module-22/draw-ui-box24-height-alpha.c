#include "../include/wine-drawing.h"
/* DrawUIBox24HeightAlpha (0x86e3e), used by UI panels for vertical image tiling. */



/* DrawUIBox24HeightAlpha 0x86e3e, 250 bytes */
void DrawUIBox24HeightAlpha(Image24 *image, int x, int y, int height, int alpha) {
    int rows = (height - 40) / 20;
    int rest = (height - 40) % 20;
    int i;
    WINE_DrawImage24alpha(image, x, y, image->width, 20, 0, 0, 0, 32, alpha, getOffScreen());
    for (i = 1; i <= rows; i++) {
        WINE_DrawImage24alpha(image, x, y + 20 * i, image->width, 20, 10, 0, 0, 32, alpha, getOffScreen());
    }
    if (rest) {
        WINE_DrawImage24alpha(image, x, y + 20 * i, image->width, rest, 10, 0, 0, 32, alpha, getOffScreen());
    }
    WINE_DrawImage24alpha(image, x, y + 20 * i + rest, image->width, 20, 0, image->height - 20, 0, 32, alpha, getOffScreen());
}
