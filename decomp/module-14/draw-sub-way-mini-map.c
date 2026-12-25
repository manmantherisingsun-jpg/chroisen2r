#include "../include/wine-drawing.h"
#include "../include/world-map.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"
#include "../include/frame-buffer.h"

extern Image24 I_MapUI[3];
extern int GetScreenSizeX(void), GetScreenSizeY(void);



/* DrawSubWayMiniMap: the corner minimap of the subway grid, one colored square per station. */
void DrawSubWayMiniMap(void)
{
    int scale = m_scale;
    int step = scale * 2;
    int frame = scale * 12;
    int top = scale * 5;
    int width = GetScreenSizeX();
    int columns = WMap.columns;
    int x = step;
    int y;
    int col, row;
    unsigned short map;
    unsigned kind;
    unsigned char *cell;

    if (GetScreenSizeX() <= GetScreenSizeY()) {
        int margin = step * 2;
        x = width - step * columns;
        x -= margin;
    }
    WINE_DrawImageFaster(&I_MapUI[1], x, step, I_MapUI[1].width, I_MapUI[1].height, 0, 0, 0, 0xf81f,
                         getOffScreen());
    x += frame;
    for (col = 0; col < WMap.columns; col++) {
        for (row = 0; row < WMap.rows; row++) {
            y = step + top + row * step;
            unsigned char *stations = WMap.files[0].data;
            cell = (stations + 3) + (row * WMap.columns + col) * 4;
            map = cell[0] + cell[1] * 256;
            if (map != 9999) {
                kind = (cell[3] & 31) >> 2;
                if (kind < 5) {
                    switch (kind) {
                    case 0:
                        WINE_DrawRect(x, y, scale, scale, 0xf800, 255, getOffScreen());
                        break;
                    case 1:
                        WINE_DrawRect(x, y, scale, scale, 0xffc0, 255, getOffScreen());
                        break;
                    case 2:
                        WINE_DrawRect(x, y, scale, scale, 0x7c0, 255, getOffScreen());
                        break;
                    case 3:
                        WINE_DrawRect(x, y, scale, scale, 0xffff, 255, getOffScreen());
                        break;
                    }
                }
            }
        }
        x += step;
    }
}
