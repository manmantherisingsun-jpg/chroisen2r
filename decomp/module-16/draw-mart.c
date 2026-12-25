#ifdef C2R_PORT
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
#include "../include/item-globals.h"
#include "../include/item-icon-state.h"
#include "../include/menu-state.h"
#include "../include/player.h"
#include "../include/selected-items.h"
#include "../include/frame-buffer.h"

enum {
    MART_TABS = 4,
    MART_COLUMNS = 5,
    MART_ROWS = 5,
    SLOT_SIZE = 38,
    ICON_FRAMES = 3        /* I_Default[3] is a strip of three equal frames */
};

extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern int GetMenuStateDepth(void), GetMenuStateVal(int), GetMenuStateVal2(int);
extern int GetGold(void);
extern void DrawUIBox24WidthAlpha2(Image24 *, int, int, int, int, int, int);
extern void DrawUIBox24(Image24 *, int, int, int, int, int);
extern void DrawScrollBar(int, int, int, int, int, int);
extern void TextDrawSentence(const char *, int, int, int, int, int, int, int, int, int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);
extern void SetTouchAreaNewEx(int, int, int, int, int, int);
extern void WINESetCursorTarget(int, int, int);


extern void DrawItemIcon(Image24 *, int, int, int);
extern void DrawDigit24(Image24 *, int, int, int, int, int, int, int);
extern int DrawItemName(Item *, int, int, int, int, int, int, int, int);
extern void DrawItemDescript(Item *, int, int, int, int);
#ifndef C2R_PORT
extern char *strcpy(char *, const char *);
#endif

/* DrawMart 0x71664, 1768 bytes: the NPC shop (gold, four tabs, the 5 x 5 item grid and the selected item). */
void DrawMart(void)
{
    int x = GetHScreenSizeX() - m_scale * 120;
    int y = GetHScreenSizeY() - m_scale * 120;
    int i;
    int page;
    int row;
    int col;
    int width;
    char names[MART_TABS][1000];

    strcpy(names[0], ppStr.text + 599000);
    strcpy(names[1], ppStr.text + 600000);
    strcpy(names[2], ppStr.text + 601000);
    strcpy(names[3], ppStr.text + 602000);
    DrawUIBox24WidthAlpha2(&I_MainUI24[104], x + m_scale * 5, y + m_scale * 11, m_scale * 230, 10, 255, 0);
    DrawUIBox24(&I_MainUI24[129], x + m_scale * 10, y + m_scale * 11, m_scale * 220, m_scale * 22, 2);
    WINE_DrawImage24Fastest(&I_MainUI24[41], x + m_scale * 40, y + m_scale * 17, getOffScreen());
    DrawDigit24(&I_Default24[63], x + m_scale * 210, y + m_scale * 15, GetGold(), m_scale * 9 - 2, 13, 0, 2);

    for (i = 0; i < MART_TABS; i++) {
        if (GetMenuStateDepth() >= 2 && GetMenuStateVal(2) == i) {
            DrawUIBox24WidthAlpha2(&I_MainUI24[123], x - m_scale * 4 - 1, y + m_scale * 44 + i * 47 * m_scale - 1, m_scale * 49, 20, 255, 0);
            TextDrawSentence(names[i], x + m_scale * 20 + RelPos.values[0], y + m_scale * 62 + i * 47 * m_scale + RelPos.values[1], 85, 22, 15, 10, 2, 255, 255, m_scale, 1);
            WINESetCursorTarget(x + m_scale * 20, y + m_scale * 62 + i * 47 * m_scale, 170);
        } else {
            DrawUIBox24WidthAlpha2(&I_MainUI24[122], x - m_scale * 2, y + m_scale * 46 + i * 47 * m_scale, m_scale * 44, 10, 255, 0);
            TextDrawSentence(names[i], x + m_scale * 20 + RelPos.values[0], y + m_scale * 62 + i * 47 * m_scale + RelPos.values[1], 85, 22, 1, 10, 2, 255, 255, m_scale, 1);
        }
        SetTouchArea(x, y + m_scale * 47 + i * 47 * m_scale, m_scale * 40, m_scale * 38, 0, i + 6);
    }

    page = GetMenuStateVal2(3);
    if (LoadItemCount > MART_ROWS * MART_COLUMNS)
        DrawScrollBar(x + m_scale * 235, y + m_scale * 46, m_scale * 180, (LoadItemCount + MART_COLUMNS - 1) / MART_COLUMNS * SLOT_SIZE, 190, page * SLOT_SIZE);

    for (row = 0; row < MART_ROWS; row++) {
        for (col = 0; col < MART_COLUMNS; col++) {
            SetTouchArea(x + m_scale * 41 + col * SLOT_SIZE * m_scale, y + m_scale * 41 + row * SLOT_SIZE * m_scale, m_scale * 40, m_scale * 38, 0, (unsigned char)(row * MART_COLUMNS + 11 + col));
            WINE_DrawImage24Fastest(&I_MainUI24[108], x + m_scale * 42 + col * SLOT_SIZE * m_scale, y + m_scale * 40 + row * SLOT_SIZE * m_scale + 1, getOffScreen());
            if (GetMenuStateVal(3) - page * MART_COLUMNS == row * MART_COLUMNS + col && GetMenuStateDepth() == 3) {
                WINE_DrawImage24Fastest(&I_MainUI24[109], x + m_scale * 38 + col * SLOT_SIZE * m_scale + 1, y + m_scale * 36 + row * SLOT_SIZE * m_scale, getOffScreen());
                WINESetCursorTarget(x + m_scale * 63 + col * SLOT_SIZE * m_scale, y + m_scale * 61 + row * SLOT_SIZE * m_scale, 170);
            }
            if (MartItem.records[row * MART_COLUMNS + col].kind != 0)
                DrawItemIcon(&I_Icon[row * MART_COLUMNS + col], x + m_scale * 52 + col * SLOT_SIZE * m_scale, y + m_scale * 50 + row * SLOT_SIZE * m_scale, 0);
        }
    }

    if (GetMenuStateDepth() == 3 && MartItem.records[GetMenuStateVal(3) - page * MART_COLUMNS].kind != 0) {
        if (Xion.record.showDescription == 0) {
            width = DrawItemName(pSelectedItem.items[0], x + m_scale * 9 + RelPos.values[0], y + m_scale * 218 + RelPos.values[1], 999, 17, 17, 0, 0, 1);
            DrawUIBox24(&I_Default24[23], x + m_scale * 7, y + m_scale * 214, m_scale * 55 + width, m_scale * 20, 0);
            width = DrawItemName(pSelectedItem.items[0], x + m_scale * 9 + RelPos.values[0], y + m_scale * 218 + RelPos.values[1], 999, 17, 0, 0, 0, 0);
            /* frame height, then the source offset of frame 1 (frame * height / frames) */
            WINE_DrawImageFaster(&I_Default[3], x + m_scale * 15 + width, y + m_scale * 220, I_Default[3].width, I_Default[3].height / ICON_FRAMES, 0, 1 * I_Default[3].height / ICON_FRAMES, 0, ClearVal, getOffScreen());
            SetTouchAreaNewEx(x + m_scale * 25 + width, y + m_scale * 218, 40, 15, m_scale * 3, 0);
        } else {
            DrawItemDescript(pSelectedItem.items[0], x + m_scale * 67 + GetMenuStateVal(3) % MART_COLUMNS * SLOT_SIZE * m_scale, y + m_scale * 62 + (GetMenuStateVal(3) / MART_COLUMNS - page) * SLOT_SIZE * m_scale, 0, 1);
        }
    }
}
