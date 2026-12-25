#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/wine-drawing.h"
#include "../include/primitive.h"
#include "../include/text.h"
#include "../include/geometry.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"
#include "../include/item.h"
#include "../include/item-banks.h"
#include "../include/item-icon-state.h"
#include "../include/frame-buffer.h"

enum {
    REBIRTH_TABS = 4,
    REBIRTH_COLUMNS = 5,
    REBIRTH_ROWS = 2,
    TAB_NAME_SIZE = 17,
    REBIRTH_STONE_KIND = 33     /* GetItemCount(33, n): the material counted for the set */
};

extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern int GetMenuStateDepth(void), GetMenuStateVal(int);
extern int GetItemCount(int kind, int index);
extern int getMakeRebirthSetRequestItemCount(int kind, int index);
extern void DrawUIBox24WidthAlpha2(Image24 *, int, int, int, int, int, int);
extern void DrawUIBox24alpha(Image24 *, int, int, int, int, int, int);
extern void TextDraw_F(const char *, int, int, int, int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);
extern void WINESetCursorTarget(int, int, int);

extern void DrawItemIcon(Image24 *, int, int, int);
extern void DrawItemDescript(Item *, int, int, int, int);
#ifndef C2R_PORT
extern char *strcpy(char *, const char *);
extern int sprintf(char *, const char *, ...);
#endif

/* DrawMakeRebirthSet 0x509a4, 1340 bytes: rebirth-set crafting screen (four tabs, 2 x 5 recipe grid, cost line). */
void DrawMakeRebirthSet(int kind)
{
    int x = GetHScreenSizeX() - m_scale * 130;
    int y = GetHScreenSizeY() - m_scale * 120;
    int cellWidth = m_scale * 40;
    int tabWidth = m_scale * 54;
    char names[REBIRTH_TABS][TAB_NAME_SIZE];
    int i;
    int row;
    int col;

    strcpy(names[0], ppStr.text + 413000);
    strcpy(names[1], ppStr1.text + 414000);
    strcpy(names[2], ppStr2.text + 414000);
    strcpy(names[3], ppStr3.text + 414000);

    for (i = 0; i < REBIRTH_TABS; i++) {
        if (GetMenuStateDepth() >= 2 && GetMenuStateVal(2) == i) {
            DrawUIBox24WidthAlpha2(&I_MainUI24[123], x + m_scale * 14 + tabWidth * i - 1, y + m_scale * 3 - 1, m_scale * 53, 20, 255, 0);
            TextDraw_F(names[i], x + m_scale * 39 + RelPos.values[0] + tabWidth * i, y + m_scale * 16 + RelPos.values[1], 15, 10, m_scale, 1);
            WINESetCursorTarget(x + m_scale * 40 + tabWidth * i, y + m_scale * 27, 170);
        } else {
            DrawUIBox24WidthAlpha2(&I_MainUI24[122], x + m_scale * 16 + tabWidth * i, y + m_scale * 5, m_scale * 47, 20, 255, 0);
            TextDraw_F(names[i], x + m_scale * 39 + RelPos.values[0] + tabWidth * i, y + m_scale * 16 + RelPos.values[1], 1, 10, m_scale, 1);
        }
        SetTouchArea(x + tabWidth * i + m_scale * 20, y + m_scale * 5, m_scale * 40, m_scale * 38, 0, i + 6);
    }

    for (row = 0; row < REBIRTH_ROWS; row++) {
        for (col = 0; col < REBIRTH_COLUMNS; col++) {
            if (MartItem.records[row * REBIRTH_COLUMNS + col].kind != 0) {
                SetTouchArea(x + m_scale * 20 + cellWidth * col, y + m_scale * 41 + row * 38 * m_scale, m_scale * 40, m_scale * 38, 0, (unsigned char)(row * REBIRTH_COLUMNS + 11 + col));
                WINE_DrawImage24Fastest(&I_MainUI24[108], x + m_scale * 21 + cellWidth * col + 1, y + m_scale * 40 + row * 38 * m_scale + 1, getOffScreen());
                if (GetMenuStateVal(3) == row * REBIRTH_COLUMNS + col && GetMenuStateDepth() == 3) {
                    WINE_DrawImage24Fastest(&I_MainUI24[109], x + m_scale * 18 + cellWidth * col, y + m_scale * 36 + row * 38 * m_scale, getOffScreen());
                    WINESetCursorTarget(x + m_scale * 42 + cellWidth * col, y + m_scale * 61 + row * 38 * m_scale, 170);
                }
                DrawItemIcon(&I_Icon[row * REBIRTH_COLUMNS + col], x + m_scale * 31 + cellWidth * col, y + m_scale * 50 + row * 38 * m_scale, 1);
            }
        }
    }

    if (GetMenuStateDepth() == 3 && MartItem.records[GetMenuStateVal(3)].kind != 0) {
        DrawUIBox24alpha(&I_Default24[10], x + m_scale * 5, y + m_scale * 119, m_scale * 250, m_scale * 40, 125, 0);
        TextDraw_F(ppStr.text + 414000, x + m_scale * 13 + RelPos.values[0], y + m_scale * 122 + RelPos.values[1], 1, 10, m_scale, 0);
        if (kind == 0)
            sprintf(TEMPchar.text, "%s %d/%d%s", ppStr.text + 415000, GetItemCount(REBIRTH_STONE_KIND, 215),
                    getMakeRebirthSetRequestItemCount(kind, GetMenuStateVal(3)), ppStr1.text + 415000);
        else
            sprintf(TEMPchar.text, "%s %d/%d%s", ppStr.text + 416000, GetItemCount(REBIRTH_STONE_KIND, 219),
                    getMakeRebirthSetRequestItemCount(kind, GetMenuStateVal(3)), ppStr1.text + 416000);
        TextDraw_F(TEMPchar.text, x + m_scale * 13 + RelPos.values[0], y + m_scale * 142 + RelPos.values[1], 1, 10, m_scale, 0);
        DrawUIBox24alpha(&I_Default24[10], x + m_scale * 5, y + m_scale * 164, m_scale * 250, m_scale * 70, 125, 0);
        DrawItemDescript(&MartItem.records[GetMenuStateVal(3)], x + m_scale * 15, y + m_scale * 152, 1, 0);
    }
}
