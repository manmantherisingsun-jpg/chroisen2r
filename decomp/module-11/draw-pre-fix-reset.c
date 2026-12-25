#include "../include/wine-drawing.h"
#include "../include/item-tables.h"
#include "../include/selected-items.h"
#include "../include/geometry.h"
#include "../include/player.h"
#include "../include/item-globals.h"
#include "../include/graphics-globals.h"
#include "../include/popup.h"
#include "../include/image.h"
#include "../include/item-icon-state.h"
#include "../include/frame-buffer.h"

extern int GetHScreenSizeX(void), GetHScreenSizeY(void), IsExistItem(Item *);
extern int DrawItemName(Item *, int, int, int, int, int, int, int, int);
extern void DrawSmallBase(int, int, int);
extern void DrawUIBox24WidthAlpha2(Image24 *, int, int, int, int, int, int);
extern void DrawUIBox24alpha(Image24 *, int, int, int, int, int, int);
extern void DrawScrollBar(int, int, int, int, int, int);
extern void TextDraw_F(char *, int, int, int, int, int, int);

extern void WINESetCursorTarget(int, int, int);
extern void DrawItemIcon(Image24 *, int, int, int);
extern void SetTouchArea(int, int, int, int, int, unsigned char);

/* DrawPreFixReset: the prefix-reset menu (selected item name, 5 x 3 grid of material items, scroll bar). */
void DrawPreFixReset(void) {
    int x = GetHScreenSizeX();
    int y = GetHScreenSizeY() - m_scale * 115;
    int scroll;
    int left, top;
    int row, col;
    int kind;

    DrawSmallBase(0, 210, 0);
    DrawUIBox24WidthAlpha2(&I_MainUI24[137], x - m_scale * 100, y + m_scale * 15, m_scale * 200, 25, 255, 0);
    TextDraw_F("PREFIX RESET", x + RelPos.values[0], y + m_scale * 25 + RelPos.values[1], 9, 1, m_scale, 1);
    DrawUIBox24alpha(&I_Default24[10], x - (m_scale * 194 >> 1), y + m_scale * 54, m_scale * 194, m_scale * 44, 120,
                     2);
    if (DrawItemName(pSelectedItem.items[0], x - m_scale * 90 + RelPos.values[0],
                     y + RelPos.values[1] + m_scale * 69, 999, 17, 0, 0, 0, 1) > 360)
        DrawItemName(pSelectedItem.items[0], x - m_scale * 90 + RelPos.values[0],
                     y + RelPos.values[1] + m_scale * 64, 360, 17, 0, 0, 0, 0);
    else
        DrawItemName(pSelectedItem.items[0], x - m_scale * 90 + RelPos.values[0],
                     y + RelPos.values[1] + m_scale * 69, 999, 17, 0, 0, 0, 0);
    scroll = PopupState.values[1];
    if (LoadItemCount > 15)
        DrawScrollBar(x + m_scale * 98, y + m_scale * 110, m_scale * 110, (LoadItemCount + 4) / 5 * 38, 114,
                      scroll * 38);
    left = x - m_scale * 135;
    top = y + m_scale * 55;
    for (row = 0; row < 3; row++) {
        for (col = 0; col < 5; col++) {
            if (LoadItemCount > row * 5 + col + scroll * 5) {
                SetTouchArea(left + m_scale * 40 + col * 38 * m_scale, top + m_scale * 51 + row * 38 * m_scale,
                             m_scale * 40, m_scale * 38, 0, row * 5 + col);
                kind = TargetItemNumber[row * 5 + col];
                if (kind != 255 && IsExistItem(&Xion.record.items[kind])) {
                    WINE_DrawImage24Fastest(&I_MainUI24[108], left + m_scale * 41 + col * 38 * m_scale,
                                            top + m_scale * 50 + row * 38 * m_scale, getOffScreen());
                    if (PopupState.values[0] - scroll * 5 == row * 5 + col) {
                        WINE_DrawImage24Fastest(&I_MainUI24[109], left + m_scale * 38 + col * 38 * m_scale,
                                                top + m_scale * 46 + row * 38 * m_scale, getOffScreen());
                        WINESetCursorTarget(left + m_scale * 62 + col * 38 * m_scale,
                                            top + m_scale * 71 + row * 38 * m_scale, 170);
                    }
                    DrawItemIcon(&I_Icon[row * 5 + col], left + m_scale * 51 + col * 38 * m_scale,
                                 top + m_scale * 60 + row * 38 * m_scale, 1);
                }
            }
        }
    }
}
