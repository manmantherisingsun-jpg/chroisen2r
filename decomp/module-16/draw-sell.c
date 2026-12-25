#include "../include/wine-drawing.h"
#include "../include/primitive.h"
#include "../include/geometry.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"
#include "../include/item.h"
#include "../include/item-icon-state.h"
#include "../include/menu-state.h"
#include "../include/player.h"
#include "../include/selected-items.h"
#include "../include/frame-buffer.h"

enum {
    BAG_COUNT = 5,
    BAG_COLUMNS = 5,
    BAG_ROWS = 5,
    BAG_SLOTS = BAG_COLUMNS * BAG_ROWS,
    ICON_FRAMES = 3        /* I_Default[3] is a strip of three equal frames */
};

extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern int GetMenuStateDepth(void), GetMenuStateVal(int);
extern int GetGold(void);
extern void DrawUIBox24WidthAlpha2(Image24 *, int, int, int, int, int, int);
extern void DrawUIBox24(Image24 *, int, int, int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);
extern void SetTouchAreaNewEx(int, int, int, int, int, int);
extern void WINESetCursorTarget(int, int, int);


extern void DrawItemIcon(Image24 *, int, int, int);
extern void DrawDigit24(Image24 *, int, int, int, int, int, int, int);
extern int DrawItemName(Item *, int, int, int, int, int, int, int, int);
extern void DrawItemDescript(Item *, int, int, int, int);
extern int IsExistItem(Item *);
extern int IsEquipedItem(int);
extern int GetItCount(Item *);

/* DrawSell 0x77f68, 1720 bytes */
void DrawSell(void)
{
    int x = GetHScreenSizeX() - m_scale * 120;
    int y = GetHScreenSizeY() - m_scale * 116;
    int i;
    int row;
    int col;
    int width;

    DrawUIBox24WidthAlpha2(&I_MainUI24[104], x + m_scale * 5, y + m_scale * 5, m_scale * 230, 10, 255, 0);
    DrawUIBox24(&I_MainUI24[129], x + m_scale * 10, y + m_scale * 5, m_scale * 220, m_scale * 22, 2);
    WINE_DrawImage24Fastest(&I_MainUI24[41], x + m_scale * 40, y + m_scale * 11, getOffScreen());
    DrawDigit24(&I_Default24[63], x + m_scale * 210, y + m_scale * 9, GetGold(), m_scale * 9 - 2, 13, 0, 2);

    for (i = 0; i < BAG_COUNT; i++) {
        if (GetMenuStateDepth() >= 2 && GetMenuStateVal(2) == i) {
            WINE_DrawImage24Fastest(&I_MainUI24[123], x - 1, y + m_scale * 32 + i * 39 * m_scale - 1, getOffScreen());
            WINE_DrawImage24Fastest(&I_MainUI24[38], x + m_scale * 7, y + m_scale * 40 + i * 39 * m_scale, getOffScreen());
            WINESetCursorTarget(x + m_scale * 19, y + m_scale * 54 + i * 39 * m_scale, 170);
        } else {
            WINE_DrawImage24Fastest(&I_MainUI24[122], x + m_scale * 2, y + m_scale * 34 + i * 39 * m_scale, getOffScreen());
            if (Xion.record.bagCapacity[i] != 0)
                WINE_DrawImage24Fastest(&I_Default24[53], x + m_scale * 7, y + m_scale * 40 + i * 39 * m_scale, getOffScreen());
        }
        SetTouchArea(x, y + m_scale * 32 + i * 39 * m_scale, m_scale * 40, m_scale * 39, 0, i + 6);
    }

    for (row = 0; row < BAG_ROWS; row++) {
        for (col = 0; col < BAG_COLUMNS; col++) {
            SetTouchArea(x + m_scale * 40 + col * 40 * m_scale, y + m_scale * 32 + row * 39 * m_scale, m_scale * 40, m_scale * 39, 0, (unsigned char)(row * BAG_COLUMNS + 11 + col));
            if (Xion.record.bagCapacity[GetMenuStateVal(2)] > row * BAG_COLUMNS + col) {
                WINE_DrawImage24Fastest(&I_MainUI24[108], x + m_scale * 41 + col * 40 * m_scale, y + m_scale * 31 + row * 39 * m_scale, getOffScreen());
                if (GetMenuStateVal(3) == row * BAG_COLUMNS + col && GetMenuStateDepth() == 3) {
                    WINE_DrawImage24Fastest(&I_MainUI24[109], x + m_scale * 38 + col * 40 * m_scale - 1, y + m_scale * 27 + row * 39 * m_scale - 1, getOffScreen());
                    WINESetCursorTarget(x + m_scale * 62 + col * 40 * m_scale, y + m_scale * 51 + row * 39 * m_scale, 170);
                }
                if (IsExistItem(&Xion.record.items[GetMenuStateVal(2) * BAG_SLOTS + row * BAG_COLUMNS + col])) {
                    DrawItemIcon(&I_Icon[row * BAG_COLUMNS + col], x + m_scale * 51 + col * 40 * m_scale, y + m_scale * 40 + row * 39 * m_scale, 1);
                    if (Xion.record.items[GetMenuStateVal(2) * BAG_SLOTS + row * BAG_COLUMNS + col].kind >= 32)
                        DrawDigit24(&I_Default24[28], x + m_scale * 70 + col * 40 * m_scale, y + m_scale * 52 + row * 39 * m_scale,
                                    GetItCount(&Xion.record.items[GetMenuStateVal(2) * BAG_SLOTS + row * BAG_COLUMNS + col]),
                                    m_scale * 5, 10, 0, 2);
                    if (IsEquipedItem(row * BAG_COLUMNS + col + GetMenuStateVal(2) * BAG_SLOTS))
                        WINE_DrawImage24Fastest(&I_Default24[40], x + m_scale * 46 + col * 40 * m_scale, y + m_scale * 36 - 1 + row * 39 * m_scale, getOffScreen());
                }
            }
        }
    }

    if (GetMenuStateDepth() == 3 && IsExistItem(&Xion.record.items[GetMenuStateVal(2) * BAG_SLOTS + GetMenuStateVal(3)])) {
        if (Xion.record.showDescription == 0) {
            width = DrawItemName(pSelectedItem.items[0], x + m_scale * 9 + RelPos.values[0], y + m_scale * 218 + RelPos.values[1], 999, 17, 17, 0, 0, 1);
            DrawUIBox24(&I_Default24[23], x + m_scale * 7, y + m_scale * 214, m_scale * 55 + width, m_scale * 20, 2);
            width = DrawItemName(pSelectedItem.items[0], x + m_scale * 9 + RelPos.values[0], y + m_scale * 218 + RelPos.values[1], 999, 17, 0, 0, 0, 0);
            /* frame height, then the source offset of frame 1 (frame * height / frames) */
            WINE_DrawImageFaster(&I_Default[3], x + m_scale * 15 + width, y + m_scale * 220, I_Default[3].width, I_Default[3].height / ICON_FRAMES, 0, 1 * I_Default[3].height / ICON_FRAMES, 0, ClearVal, getOffScreen());
            SetTouchAreaNewEx(x + m_scale * 25 + width, y + m_scale * 218, 40, 15, m_scale * 3, 0);
        } else {
            DrawItemDescript(&Xion.record.items[GetMenuStateVal(2) * BAG_SLOTS + GetMenuStateVal(3)],
                             x + m_scale * 66 + GetMenuStateVal(3) % BAG_COLUMNS * 40 * m_scale,
                             y + m_scale * 53 + GetMenuStateVal(3) / BAG_COLUMNS * 38 * m_scale, 0, 2);
        }
    }
#ifdef C2R_PORT
    extern void port_game_sell_draw(int,int,int);
    port_game_sell_draw(x,y,m_scale);
#endif
}
