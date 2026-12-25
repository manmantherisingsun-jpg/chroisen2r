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
#include "../include/menu-state.h"
#include "../include/player.h"
#include "../include/popup.h"
#include "../include/selected-items.h"
#include "../include/frame-buffer.h"

enum {
    UPGRADE_COLUMNS = 5,
    UPGRADE_ROWS = 2,
    UPGRADE_VISIBLE = UPGRADE_COLUMNS * UPGRADE_ROWS,
    NO_ITEM = 0xff,
    ICON_FRAMES = 3        /* I_Default[3] is a strip of three equal frames */
};

extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern void DrawSmallBase(int, int, int);
extern void DrawUIBox24Width(Image24 *, int, int, int);
extern void DrawUIBox24(Image24 *, int, int, int, int, int);
extern void TextDrawBold(const char *, int, int, int, int, int);


extern void DrawScrollBar(int, int, int, int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);
extern void SetTouchAreaNewEx(int, int, int, int, int, int);
extern void WINESetCursorTarget(int, int, int);


extern void DrawItemIcon(Image24 *, int, int, int);
extern int DrawItemName(Item *, int, int, int, int, int, int, int, int);
extern void DrawItemDescript(Item *, int, int, int, int);
extern int IsExistItem(Item *);

/* DrawUpgradeItem 0x51518, 1356 bytes: the item to upgrade and the 2 x 5 bag grid of materials. */
void DrawUpgradeItem(void)
{
    int x = GetHScreenSizeX();
    int y = GetHScreenSizeY() - m_scale * 115;
    int boxWidth;
    int boxLeft;
    int scroll;
    int row;
    int col;
    int width;

    DrawSmallBase(0, 220, 1);
    DrawUIBox24Width(&I_Default24[67], x - m_scale * 70, y + m_scale * 20, m_scale * 142);
    TextDrawBold(ppStr.text + 411000, x + RelPos.values[0], y + m_scale * 33 + RelPos.values[1], 0x6152, m_scale, 1);
    boxWidth = m_scale * 225;
    boxLeft = x - boxWidth / 2;
    WINE_DrawRectFix(boxLeft, y + m_scale * 58, boxWidth, m_scale * 74, 0xce59, 128, getOffScreen());
    WINE_FillRect(boxLeft + 1, y + m_scale * 59, boxWidth - 2, m_scale * 72, 0, 70, getOffScreen());
    DrawItemDescript(pSelectedItem.items[0], x - m_scale * 113, y + m_scale * 47, 1, 0);

    scroll = PopupState.values[1];
    if (LoadItemCount > UPGRADE_VISIBLE)
        DrawScrollBar(x + m_scale * 106, y + m_scale * 140, m_scale * 80, (LoadItemCount + 4) / 5 * 38, 76, scroll * 38);
    x -= m_scale * 135;
    y += m_scale * 90;

    for (row = 0; row < UPGRADE_ROWS; row++) {
        for (col = 0; col < UPGRADE_COLUMNS; col++) {
            SetTouchArea(x + m_scale * 40 + col * 38 * m_scale, y + m_scale * 51 + row * 38 * m_scale, m_scale * 40, m_scale * 38, 0, (unsigned char)(row * UPGRADE_COLUMNS + 6 + col));
            if (TargetItemNumber[row * UPGRADE_COLUMNS + col] != NO_ITEM && IsExistItem(&Xion.record.items[TargetItemNumber[row * UPGRADE_COLUMNS + col]])) {
                WINE_DrawImage24Fastest(&I_Default24[52], x + m_scale * 42 + col * 38 * m_scale, y + m_scale * 52 + row * 38 * m_scale, getOffScreen());
                if (PopupState.values[0] - scroll * UPGRADE_COLUMNS == row * UPGRADE_COLUMNS + col) {
                    WINE_DrawImage24Fastest(&I_MainUI24[40], x + m_scale * 42 + col * 38 * m_scale, y + m_scale * 51 + row * 38 * m_scale, getOffScreen());
                    WINESetCursorTarget(x + m_scale * 62 + col * 38 * m_scale, y + m_scale * 71 + row * 38 * m_scale, 170);
                }
                DrawItemIcon(&I_Icon[row * UPGRADE_COLUMNS + col], x + m_scale * 51 + col * 38 * m_scale, y + m_scale * 60 + row * 38 * m_scale, 1);
            }
        }
    }

    x += m_scale * 25;
    y -= m_scale * 65;
    if (IsExistItem(&Xion.record.items[TargetItemNumber[PopupState.values[0] - scroll * UPGRADE_COLUMNS]])) {
        if (Xion.record.showDescription == 0) {
            width = DrawItemName(pSelectedItem.items[1], x + m_scale * 9 + RelPos.values[0], y + m_scale * 218 + RelPos.values[1], 999, 17, 17, 0, 0, 1);
            DrawUIBox24(&I_Default24[23], x + m_scale * 7, y + m_scale * 214, m_scale * 55 + width, m_scale * 20, 0);
            width = DrawItemName(pSelectedItem.items[1], x + m_scale * 9 + RelPos.values[0], y + m_scale * 218 + RelPos.values[1], 999, 17, 0, 0, 0, 0);
            /* frame height, then the source offset of frame 1 (frame * height / frames) */
            WINE_DrawImageFaster(&I_Default[3], x + m_scale * 15 + width, y + m_scale * 220, I_Default[3].width, I_Default[3].height / ICON_FRAMES, 0, 1 * I_Default[3].height / ICON_FRAMES, 0, ClearVal, getOffScreen());
            SetTouchAreaNewEx(x + m_scale * 25 + width, y + m_scale * 218, 40, 15, m_scale * 3, 0);
        } else {
            DrawItemDescript(pSelectedItem.items[1], x + m_scale * 42 + PopupState.values[0] % UPGRADE_COLUMNS * 38 * m_scale,
                             y + m_scale * 136 + (PopupState.values[0] / UPGRADE_COLUMNS - scroll) * 38 * m_scale, 0, 0);
        }
    }
}
