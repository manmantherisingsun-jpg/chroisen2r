#include "../include/wine-drawing.h"
#include "../include/primitive.h"
#include "../include/text.h"
#include "../include/geometry.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"
#include "../include/item.h"
#include "../include/item-globals.h"
#include "../include/item-icon-state.h"
#include "../include/item-tables.h"
#include "../include/player.h"
#include "../include/selected-items.h"
#include "../include/frame-buffer.h"

enum {
    SELL_COLUMNS = 5,
    SELL_ROWS = 3,
    SELL_VISIBLE = SELL_COLUMNS * SELL_ROWS,
    NO_ITEM = 0xff
};

extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern int GetMenuStateVal(int), GetMenuStateVal2(int);
extern void DrawUIBox24WidthAlpha2(Image24 *, int, int, int, int, int, int);
extern void DrawUIBox24alpha(Image24 *, int, int, int, int, int, int);
extern void TextDrawBold(const char *, int, int, int, int, int);
extern void DrawScrollBar(int, int, int, int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);
extern void WINESetCursorTarget(int, int, int);

extern void DrawItemIcon(Image24 *, int, int, int);
extern void DrawItemDescript(Item *, int, int, int, int);
extern int IsExistItem(Item *);

/* DrawSellAuction 0x722bc, 812 bytes: the item to put up for auction and the 3 x 5 bag grid to pick it from. */
void DrawSellAuction(void)
{
    int x = GetHScreenSizeX();
    int y = GetHScreenSizeY();
    int boxHeight = m_scale * 240;
    int cellWidth = m_scale * 42;
    int cellHeight = m_scale * 36;
    int scroll;
    int row;
    int col;

    DrawUIBox24alpha(&I_Default24[10], GetHScreenSizeX() - m_scale * 124, GetHScreenSizeY() - (boxHeight >> 1), m_scale * 248, boxHeight, 200, 2);
    DrawUIBox24WidthAlpha2(&I_MainUI24[137], x - m_scale * 120, y - m_scale * 116, m_scale * 240, 25, 255, 0);
    TextDrawBold(ppStr.text + 611000, GetHScreenSizeX() + RelPos.values[0], y + RelPos.values[1] - m_scale * 106, 0, m_scale, 1);
    DrawUIBox24alpha(&I_Default24[10], x - m_scale * 120, y - m_scale * 76, m_scale * 240, m_scale * 71, 128, 2);
    DrawItemDescript(pSelectedItem.items[0], x - m_scale * 114, y - m_scale * 90, 1, 0);

    scroll = GetMenuStateVal2(3);
    x -= m_scale * 145;
    y -= m_scale * 49;
    if (LoadItemCount > SELL_VISIBLE)
        DrawScrollBar(x + m_scale * 250, y + m_scale * 51, m_scale * 110, (LoadItemCount + 4) / 5 * 38, cellHeight * 3 >> 1, scroll * 38);

    for (row = 0; row < SELL_ROWS; row++) {
        for (col = 0; col < SELL_COLUMNS; col++) {
            SetTouchArea(x + m_scale * 40 + col * cellWidth, y + m_scale * 51 + row * cellHeight, m_scale * 40, cellWidth, 0, (unsigned char)(row * SELL_COLUMNS + 6 + col));
            if (TargetItemNumber[row * SELL_COLUMNS + col] != NO_ITEM && IsExistItem(&Xion.record.items[TargetItemNumber[row * SELL_COLUMNS + col]])) {
                WINE_DrawImage24Fastest(&I_MainUI24[108], x + m_scale * 41 + col * cellWidth, y + m_scale * 50 + row * cellHeight, getOffScreen());
                if (GetMenuStateVal(3) - scroll * SELL_COLUMNS == row * SELL_COLUMNS + col) {
                    WINE_DrawImage24Fastest(&I_MainUI24[109], x + m_scale * 38 + col * cellWidth - 1, y + m_scale * 46 + row * cellHeight, getOffScreen());
                    WINESetCursorTarget(x + m_scale * 62 + col * cellWidth, y + m_scale * 71 + row * cellHeight, 170);
                }
                DrawItemIcon(&I_Icon[row * SELL_COLUMNS + col], x + m_scale * 51 + col * cellWidth, y + m_scale * 60 + row * cellHeight, 1);
            }
        }
    }
}
