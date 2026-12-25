#include "../include/file.h"
#include "../include/world-map.h"
#include "../include/geometry.h"
#include "../include/image.h"
#include "../include/entity.h"

#include "../include/dungeon.h"
#include "../include/frame-buffer.h"

extern WorldMapRecord WMap;
extern Image24 I_Dungeon24[10];
extern Image24 I_Default[54];
extern PartImage I_Parts[120];
extern unsigned char Ani6[6];
extern unsigned char debugmode;
extern int frame;

extern int GetScreenSizeX(void), GetScreenSizeY(void);
extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern int GetDungeonRoomLink(int, int), GetHasDirect(int), GetDungeonRoomKInd(int, int), GetDungeonRoomClear(int, int);
extern int hasPartsIndex(Entity *, int, int);
extern void WINE_FillRect(int x, int y, int width, int height, unsigned color, int alpha, ScreenImage *screen);
extern void WINE_DrawLine(int, int, int, int, int, int, void *);
extern void WINE_DrawImage24Fastest(Image24 *, int, int, void *);
extern void WINE_DrawImageFaster(Image24 *image, int x, int y, int width, int height, int srcX, int srcY, int flip, unsigned key, ScreenImage *screen);
extern void WINE_DrawImageColor_indexed(PartImage *, int, int, int, int, int, int, int, int, int, int, int, int, int, int, void *);
extern void FillRectC(int, int, int, int, int, int, int, int);

/* DrawDungeonMap 0x2b57c, 1140 bytes: the full-screen dungeon map (32-pixel
   rooms), then the player's head on the current room. */
void DrawDungeonMap(void)
{
    int x;
    int y;
    int col;
    int row;
    int part;

    WINE_FillRect(0, 0, (short)GetScreenSizeX(), (short)GetScreenSizeY(), 0, 150, getOffScreen());
    WMap.scrollX = WMap.cellWidth * WMap.column - 30 - GetHScreenSizeX();
    WMap.scrollY = WMap.cellHeight * WMap.row - 30 - GetHScreenSizeY();
    x = GetHScreenSizeX() - ((MyDungeon.width - 1) << 4);
    y = GetHScreenSizeY() - ((MyDungeon.height - 1) << 4);
    x += MyDungeon.viewOffsetX;
    y += MyDungeon.viewOffsetY;
    for (row = 0; row < MyDungeon.height; row++) {
        for (col = 0; col < MyDungeon.width; col++) {
            if (GetHasDirect(GetDungeonRoomLink(col, row)) & 4)
                WINE_DrawLine(x + col * 32, y + row * 32 + 10, x + col * 32, y + row * 32 + 21, 0xffdf, 200, getOffScreen());
            if (GetHasDirect(GetDungeonRoomLink(col, row)) & 2)
                WINE_DrawLine(x + col * 32 + 22, y + row * 32, x + col * 32 + 11, y + row * 32, 0xffdf, 200, getOffScreen());
            switch (GetDungeonRoomKInd(col, row)) {
            case 2:
                WINE_DrawImage24Fastest(&I_Dungeon24[1], col * 32 - I_Dungeon24[1].width / 2 + x, row * 32 - I_Dungeon24[1].height / 2 + y, getOffScreen());
                /* fall through */
            case 1:
                WINE_DrawImage24Fastest(&I_Dungeon24[0], col * 32 - I_Dungeon24[0].width / 2 + x, row * 32 - I_Dungeon24[0].height / 2 + y, getOffScreen());
                break;
            case 4:
                if (debugmode == 1)
                    WINE_DrawImage24Fastest(&I_Dungeon24[0], col * 32 - I_Dungeon24[0].width / 2 + x, row * 32 - I_Dungeon24[0].height / 2 + y, getOffScreen());
                /* fall through */
            case 3:
            case 5:
                WINE_DrawImage24Fastest(&I_Dungeon24[2], col * 32 - I_Dungeon24[2].width / 2 + x, row * 32 - I_Dungeon24[2].height / 2 + y, getOffScreen());
                break;
            }
            if (GetDungeonRoomClear(col, row)) {
                switch (GetDungeonRoomKInd(col, row)) {
                case 1:
                case 2:
                    FillRectC(col * 32 + RelPos.values[0] + x - 6, row * 32 + RelPos.values[1] + y - 6, 12, 12, 178, 0, 0, 180);
                    WINE_DrawImageFaster(&I_Default[18], x + col * 32 - 6, y + row * 32 - 6, 12, 12, 0, 0, 0, 0xf81f, getOffScreen());
                    break;
                case 3:
                case 5:
                    FillRectC(col * 32 - 8 + RelPos.values[0] + x, row * 32 - 8 + RelPos.values[1] + y, 16, 16, 255, 255, 0, 200);
                    break;
                }
            }
        }
    }
    part = hasPartsIndex(&gEntity.entities[0], 0, 0);
    if (part >= 0) {
        int step = frame / 2 % 6;
        WINE_DrawImageColor_indexed(&I_Parts[part], step,
                                    MyDungeon.roomX * 32 - I_Parts[part].widths[step] / 2 + x,
                                    MyDungeon.roomY * 32 - I_Parts[part].heights[step] / 2 + y - 10 - (Ani6[step] >> 2),
                                    I_Parts[part].widths[step], I_Parts[part].heights[step],
                                    0, 0, 0, 255, 32, 32, 32, 0, 0xf81f, getOffScreen());
    } else {
        part = hasPartsIndex(&gEntity.entities[0], 29, 0);
        WINE_DrawImageColor_indexed(&I_Parts[part], 0,
                                    MyDungeon.roomX * 32 - I_Parts[part].widths[0] / 2 + x,
                                    MyDungeon.roomY * 32 - I_Parts[part].heights[0] / 2 + y - 10 - (Ani6[frame / 2 % 6] >> 2),
                                    I_Parts[part].widths[0], I_Parts[part].heights[0],
                                    0, 0, 0, 255, 32, 32, 32, 0, 0xf81f, getOffScreen());
    }
}
