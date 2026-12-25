#ifdef C2R_PORT
#include <stdio.h>
#endif

#include "../include/wine-drawing.h"
#include "../include/primitive.h"
#include "../include/text.h"
#include "../include/geometry.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"
#include "../include/item.h"
#include "../include/item-banks.h"
#include "../include/item-globals.h"
#include "../include/item-icon-state.h"
#include "../include/network-data.h"
#include "../include/frame-buffer.h"

enum {
    PRESENT_COLUMNS = 5,
    PRESENT_ROWS = 2,
    PRESENT_SLOTS = PRESENT_COLUMNS * PRESENT_ROWS,
    PREV_PAGE_AREA = 10,
    NEXT_PAGE_AREA = 11
};

extern Image24 I_Default24[100];
extern Image24 I_MainUI24[139];

extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern int GetMenuStateDepth(void), GetMenuStateVal(int);
extern void DrawUIBox24(Image24 *, int, int, int, int, int);
extern void DrawUIBox24alpha(Image24 *, int, int, int, int, int, int);
extern void DrawItemDescript(Item *, int, int, int, int);
extern void DrawItemIcon(Image24 *, int, int, int);
extern int GetItCount(const Item *);
extern int DrawDigit24(Image24 *, int, int, unsigned, int, int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);
extern void WINESetCursorTarget(int, int, int);

extern void TextDrawBold(const char *, int, int, int, int, int);
extern void TextDraw_F(const char *, int, int, int, int, int, int);
extern void setAlpha(int value);
#ifndef C2R_PORT
extern int sprintf(char *, const char *, ...);
#endif

/* DrawPresentBox 0x68dc0, 1288 bytes: the present box page (2 x 5 item grid, page counter, PREV/NEXT). */
void DrawPresentBox(void)
{
    int x = GetHScreenSizeX() - m_scale * 120;
    int y = GetHScreenSizeY() - m_scale * 120;
    int stepX = m_scale * 45;
    int stepY = m_scale * 40;
    int row;
    int col;

    DrawUIBox24alpha(&I_Default24[10], x + m_scale * 4, y + m_scale * 40, m_scale * 232, m_scale * 74, 120, 0);
    DrawItemDescript(&MartItem.records[GetMenuStateVal(3)], x + m_scale * 6, y + m_scale * 29, 1, 0);

    for (row = 0; row < PRESENT_ROWS; row++) {
        for (col = 0; col < PRESENT_COLUMNS; col++) {
            SetTouchArea(x + m_scale * 10 + col * stepX, y + m_scale * 117 + row * stepY, m_scale * 40, m_scale * 38, 0, row * PRESENT_COLUMNS + col);
            WINE_DrawImage24Fastest(&I_MainUI24[108], x + m_scale * 11 + col * stepX, y + m_scale * 117 + row * stepY, getOffScreen());
            if (GetMenuStateVal(3) == row * PRESENT_COLUMNS + col && GetMenuStateDepth() == 3) {
                WINE_DrawImage24Fastest(&I_MainUI24[109], x + m_scale * 8 + col * stepX - 1, y + m_scale * 113 + row * stepY - 1, getOffScreen());
                WINESetCursorTarget(x + m_scale * 32 + col * stepX, y + m_scale * 138 + row * stepY, 170);
            }
            if (LoadItemCount >= row * PRESENT_COLUMNS + col && MartItem.records[row * PRESENT_COLUMNS + col].kind != 0) {
                DrawItemIcon(&I_Icon[row * PRESENT_COLUMNS + col], x + m_scale * 21 + col * stepX, y + m_scale * 127 + row * stepY, 1);
                if (MartItem.records[row * PRESENT_COLUMNS + col].kind > 31 && MartItem.records[row * PRESENT_COLUMNS + col].kind != 50)
                    DrawDigit24(&I_Default24[28], x + m_scale * 40 + col * stepX, y + m_scale * 139 + row * stepY, GetItCount(&MartItem.records[row * PRESENT_COLUMNS + col]), m_scale * 5, 10, 0, 2);
            }
        }
    }

    if (GetMenuStateVal(3) >= PRESENT_SLOTS)
        WINESetCursorTarget(x + m_scale * 55 + (GetMenuStateVal(3) - PRESENT_SLOTS) * 130 * m_scale, y + m_scale * 220, 170);

    sprintf(TEMPchar.text, "%d/%d", gNetData.unk_d6[17] + 1, gNetData.unk_d6[18]);
    TextDrawBold(TEMPchar.text, x + m_scale * 120 + RelPos.values[0], y + m_scale * 209 + RelPos.values[1], 0xffff, m_scale, 1);

    if (gNetData.unk_d6[17] != 0) {
        DrawUIBox24(&I_Default24[8], x + m_scale * 20, y + m_scale * 198, m_scale * 70, m_scale * 35, 0);
        TextDraw_F("PREV", x + m_scale * 55 + RelPos.values[0], y + m_scale * 209 + RelPos.values[1], 1, 11, m_scale, 1);
        SetTouchArea(x + m_scale * 20, y + m_scale * 198, m_scale * 70, m_scale * 35, 0, PREV_PAGE_AREA);
    } else {
        DrawUIBox24alpha(&I_Default24[8], x + m_scale * 20, y + m_scale * 198, m_scale * 70, m_scale * 35, 100, 0);
        setAlpha(120);
        TextDraw_F("PREV", x + m_scale * 55 + RelPos.values[0], y + m_scale * 209 + RelPos.values[1], 1, 11, m_scale, 1);
        setAlpha(255);
    }

    if (gNetData.unk_d6[17] < gNetData.unk_d6[18] - 1) {
        DrawUIBox24(&I_Default24[8], x + m_scale * 150, y + m_scale * 198, m_scale * 70, m_scale * 35, 0);
        TextDraw_F("NEXT", x + m_scale * 185 + RelPos.values[0], y + m_scale * 209 + RelPos.values[1], 1, 11, m_scale, 1);
        SetTouchArea(x + m_scale * 150, y + m_scale * 198, m_scale * 70, m_scale * 35, 0, NEXT_PAGE_AREA);
    } else {
        DrawUIBox24alpha(&I_Default24[8], x + m_scale * 150, y + m_scale * 198, m_scale * 70, m_scale * 35, 100, 0);
        setAlpha(120);
        TextDraw_F("NEXT", x + m_scale * 185 + RelPos.values[0], y + m_scale * 209 + RelPos.values[1], 1, 11, m_scale, 1);
        setAlpha(255);
    }
}
