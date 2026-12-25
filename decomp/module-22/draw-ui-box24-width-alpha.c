#include "../include/wine-drawing.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"
#include "../include/frame-buffer.h"



/* DrawUIBox24WidthAlpha 0x87490, 452 bytes: a horizontally stretched bar at
   m_scale: left cap, repeated middle tiles, a partial tile and the right cap. */
void DrawUIBox24WidthAlpha(Image24 *image, int x, int y, int width, int alpha, int brightness)
{
    int scale = m_scale;
    if (width) {
        int height = image->height;
        if (width >= scale * 40) {
            int middle = width - scale * 40;
            int tile = scale * 20;
            int i;
            int count;
            int rest;
            WINE_DrawImage24alpha(image, x, y, tile, height, 0, 0, 0, brightness + 32, alpha, getOffScreen());
            count = middle / tile;
            for (i = 1; i <= count; i++)
                WINE_DrawImage24alpha(image, x + i * 20 * m_scale, y, m_scale * 20, image->height, m_scale * 10, 0, 0,
                                      brightness + 32, alpha, getOffScreen());
            rest = middle % tile;
            if (rest)
                WINE_DrawImage24alpha(image, x + i * 20 * m_scale, y, rest, image->height, m_scale * 10, 0, 0,
                                      brightness + 32, alpha, getOffScreen());
            WINE_DrawImage24alpha(image, x + i * 20 * m_scale + rest, y, m_scale * 20, image->height,
                                  image->width - m_scale * 20, 0, 0, brightness + 32, alpha, getOffScreen());
        } else {
            int half = width / 2;
            int odd = width & 1;
            WINE_DrawImage24alpha(image, x, y, half + odd, height, 0, 0, 0, brightness + 32, alpha, getOffScreen());
            WINE_DrawImage24alpha(image, x + half + odd, y, half, image->height, image->width - half, 0, 0,
                                  brightness + 32, alpha, getOffScreen());
        }
    }
}
