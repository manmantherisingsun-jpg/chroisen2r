#include "../include/wine-drawing.h"
#include "../include/graphics-globals.h"






#define WIDTH(name, cap, border, src) \
void name(Image24 *image, int x, int y, int width) { \
    int scale = m_scale; \
    if (width) { \
        if (width >= border * scale) { \
            int middle = width - border * scale; \
            int tile = cap * scale; \
            int i, rows; \
            WINE_DrawImage24(image, x, y, tile, image->height, 0, 0, 0, 32, getOffScreen()); \
            rows = middle / tile; \
            for (i = 1; i <= rows; i++) { \
                int current = m_scale; \
                WINE_DrawImage24(image, x + cap * i * current, y, cap * current, image->height, src * current, 0, 0, 32, getOffScreen()); \
            } \
            int rest = middle % tile; \
            if (rest) { \
                int current = m_scale; \
                WINE_DrawImage24(image, x + cap * i * current, y, rest, image->height, src * current, 0, 0, 32, getOffScreen()); \
            } \
            int current = m_scale; \
            WINE_DrawImage24(image, x + cap * i * current + rest, y, cap * current, image->height, image->width - cap * current, 0, 0, 32, getOffScreen()); \
        } else { \
            int half = width / 2; \
            int odd = width & 1; \
            WINE_DrawImage24(image, x, y, half + odd, image->height, 0, 0, 0, 32, getOffScreen()); \
            WINE_DrawImage24(image, x + half + odd, y, half, image->height, image->width - half, 0, 0, 32, getOffScreen()); \
        } \
    } \
}
/* DrawUIBox24Width 0x86f38, 420 bytes */
WIDTH(DrawUIBox24Width, 20, 40, 10)
/* DrawUIBox24WidthB 0x870dc, 420 bytes */
WIDTH(DrawUIBox24WidthB, 5, 10, 5)

/* DrawUIBox24WidthAlpha2 0x87654, 366 bytes */
void DrawUIBox24WidthAlpha2(Image24 *image, int x, int y, int width, int source_x, int alpha, int brightness) {
    if (width) {
        int height = image->height;
        brightness += 32;
        if (width >= 40) {
            int middle = width - 40;
            int i, rows;
            WINE_DrawImage24alpha(image, x, y, 20, height, 0, 0, 0, brightness, alpha, getOffScreen());
            rows = middle / 20;
            for (i = 1; i <= rows; i++)
                WINE_DrawImage24alpha(image, x + 20 * i, y, 20, image->height, source_x, 0, 0, brightness, alpha, getOffScreen());
            int rest = middle % 20;
            if (rest)
                WINE_DrawImage24alpha(image, x + 20 * i, y, rest, image->height, source_x, 0, 0, brightness, alpha, getOffScreen());
            WINE_DrawImage24alpha(image, x + 20 * i + rest, y, 20, image->height, image->width - 20, 0, 0, brightness, alpha, getOffScreen());
        } else {
            int half = width / 2;
            int odd = width & 1;
            WINE_DrawImage24alpha(image, x, y, half + odd, height, 0, 0, 0, brightness, alpha, getOffScreen());
            WINE_DrawImage24alpha(image, x + half + odd, y, half, image->height, image->width - half, 0, 0, brightness, alpha, getOffScreen());
        }
    }
}

/* DrawVersion 0x231dc, 348 bytes */
void DrawVersion(int x, int y, int alpha) {
    Image24 *image = &I_Default24[38];
    int height = image->height;
    WINE_DrawImage24alpha(image, x, y, 40, height, 140, 0, 0, 32, alpha, getOffScreen());
    x += m_scale * 22;
    WINE_DrawImage24alpha(image, x, y, 14, image->height, 14, 0, 0, 32, alpha, getOffScreen());
    x += m_scale * 6;
    WINE_DrawImage24alpha(image, x, y, 4, image->height, 176, 0, 0, 32, alpha, getOffScreen());
    x += m_scale * 3;
    WINE_DrawImage24alpha(image, x, y, 14, image->height, 0, 0, 0, 32, alpha, getOffScreen());
    x += m_scale * 6;
    WINE_DrawImage24alpha(image, x, y, 4, image->height, 176, 0, 0, 32, alpha, getOffScreen());
    x += m_scale * 3;
    WINE_DrawImage24alpha(image, x, y, 14, image->height, 84, 0, 0, 32, alpha, getOffScreen());
}
