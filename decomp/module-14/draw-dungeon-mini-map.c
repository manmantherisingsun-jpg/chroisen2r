#include "../include/wine-drawing.h"
#include "../include/world-map.h"
#include "../include/dungeon.h"




extern int frame;
extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern int GetDungeonRoomLink(int, int), GetHasDirect(int), GetDungeonRoomKInd(int, int), GetDungeonRoomClear(int, int);




/* DrawDungeonMiniMap 0x67adc, 576 bytes.
 * The room origin is spelled inline as x + 2 + column * 8 / y + 2 + row * 8;
 * naming it in a local changes the allocation of the whole loop.
 * */
void DrawDungeonMiniMap(int x, int y)
{
    int width;
    int height;
    int row;
    int column;
    getOffScreen();
    if (x < 0)
        x = 0;
    width = MyDungeon.width * 8;
    height = MyDungeon.height * 8;
    WMap.scrollX = WMap.cellWidth * WMap.column - 30 - GetHScreenSizeX();
    WMap.scrollY = WMap.cellHeight * WMap.row - 30 - GetHScreenSizeY();
    GetHScreenSizeX();
    GetHScreenSizeY();
    WINE_FillRect(x, y, width + 1, height + 1, 0, 200, getOffScreen());
    for (row = 0; row < MyDungeon.height; row++) {
        for (column = 0; column < MyDungeon.width; column++) {
            if (GetHasDirect(GetDungeonRoomLink(column, row)) & 4)
                WINE_DrawLine(x + 2 + column * 8 + 2, y + 2 + row * 8 + 4,
                              x + 2 + column * 8 + 2, y + 2 + row * 8 + 7,
                              0xffdf, 255, getOffScreen());
            if (GetHasDirect(GetDungeonRoomLink(column, row)) & 2)
                WINE_DrawLine(x + 2 + column * 8 + 4, y + 2 + row * 8 + 2,
                              x + 2 + column * 8 + 7, y + 2 + row * 8 + 2,
                              0xffdf, 255, getOffScreen());
            if (column == MyDungeon.roomX && row == MyDungeon.roomY) {
                if (frame & 1)
                    WINE_DrawRect(x + 2 + column * 8, y + 2 + row * 8, 5, 5, 0x67df, 200, getOffScreen());
                else
                    WINE_DrawRect(x + 2 + column * 8 + 1, y + 2 + row * 8 + 1, 3, 3, 0x67cc, 200, getOffScreen());
            } else {
                switch (GetDungeonRoomKInd(column, row)) {
                case 2:
                    WINE_FillRect(x + 2 + column * 8, y + 2 + row * 8, 5, 5, 0x67cc, 200, getOffScreen());
                    break;
                case 1:
                    WINE_FillRect(x + 2 + column * 8, y + 2 + row * 8, 5, 5, 0xffdf, 200, getOffScreen());
                    break;
                case 3:
                case 4:
                case 5:
                    WINE_DrawRect(x + 2 + column * 8, y + 2 + row * 8, 5, 5, 0xfb0c, 200, getOffScreen());
                    break;
                }
            }
            if (GetDungeonRoomClear(column, row)) {
                WINE_DrawLine(x + 2 + column * 8, y + 2 + row * 8,
                              x + 2 + column * 8 + 4, y + 2 + row * 8 + 4,
                              0xf800, 255, getOffScreen());
                WINE_DrawLine(x + 2 + column * 8, y + 2 + row * 8 + 4,
                              x + 2 + column * 8 + 4, y + 2 + row * 8,
                              0xf800, 255, getOffScreen());
            }
        }
    }
    WINE_DrawRect(x, y, width + 1, height + 1, 0xffdf, 255, getOffScreen());
}
