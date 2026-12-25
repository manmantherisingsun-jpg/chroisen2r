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
#include "../include/selected-items.h"
#include "../include/frame-buffer.h"

enum {
    AUCTION_COLUMNS = 5,
    AUCTION_ROWS = 2,
    AUCTION_SCROLL_ROWS = 3,   /* the scroll bar appears past three rows of results */
    SLOT_SIZE = 38
};

/* Auction reply (same view as DrawMyAuction and KeyAutionSearchResult). The shared NetData header covers this
   range with unk_0/unk_d6; prices[] feeds "%d Glod", times[] the elapsed-time display, page/pages the
   pager. */
struct NetworkData {
    unsigned char unk_0[92];
    int prices[10];
    int times[10];
    unsigned char unk_ac[59];
    unsigned char page;
    unsigned char pages;
};
extern struct NetworkData gNetData __attribute__((aligned(4)));

extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern int GetMenuStateVal(int), GetMenuStateVal2(int);
extern long long MC_knlCurrentTime(void);
extern void DrawUIBox24WidthAlpha2(Image24 *, int, int, int, int, int, int);
extern void DrawUIBox24alpha(Image24 *, int, int, int, int, int, int);
extern void DrawUIBox24(Image24 *, int, int, int, int, int);
extern void DrawScrollBar(int, int, int, int, int, int);
extern void DrawTime(int, int, int, int);
extern void TextDraw_F(const char *, int, int, int, int, int, int);
extern void TextDrawBold(const char *, int, int, int, int, int);
extern void setAlpha(int value);
extern void SetTouchArea(int, int, int, int, int, int);
extern void WINESetCursorTarget(int, int, int);

extern void DrawItemIcon(Image24 *, int, int, int);
extern void DrawItemDescript(Item *, int, int, int, int);
#ifndef C2R_PORT
extern int sprintf(char *, const char *, ...);
#endif

/* DrawAutionSearchResult 0x725e8, 1732 bytes: one page of auction search results (2 x 5 grid) and the pager. */
void DrawAutionSearchResult(void)
{
    int x = GetHScreenSizeX();
    int y = GetHScreenSizeY();
    int boxHeight = m_scale * 235;
    int cellWidth = m_scale * 42;
    int cellHeight = m_scale * 36;
    long long now = MC_knlCurrentTime();
    int page;
    int row;
    int col;

    DrawUIBox24alpha(&I_Default24[10], GetHScreenSizeX() - m_scale * 120, GetHScreenSizeY() - boxHeight / 2, m_scale * 240, boxHeight, 200, 2);
    DrawUIBox24WidthAlpha2(&I_MainUI24[137], x - m_scale * 115, y - m_scale * 113, m_scale * 230, 25, 255, 0);
    TextDrawBold(ppStr.text + 617000, GetHScreenSizeX() + RelPos.values[0], y + RelPos.values[1] - m_scale * 103, 0, m_scale, 1);
    DrawUIBox24alpha(&I_Default24[10], x - m_scale * 115, y - m_scale * 75, m_scale * 230, m_scale * 71, 128, 2);
    if (GetMenuStateVal(4) < LoadItemCount) {
        DrawItemDescript(pSelectedItem.items[0], x - m_scale * 114, y - m_scale * 87, 2, 0);
        DrawTime(now / 1000 - gNetData.times[GetMenuStateVal(4)], x - m_scale * 110, y - m_scale * 22, 0);
        sprintf(TEMPchar.text, "%d Glod", gNetData.prices[GetMenuStateVal(4)]);
        TextDraw_F(TEMPchar.text, x + m_scale * 105 + RelPos.values[0], y - m_scale * 22 + RelPos.values[1], 15, 9, m_scale, 2);
    }

    page = GetMenuStateVal2(4);
    x -= m_scale * 145;
    y -= m_scale * 49;
    if (LoadItemCount > AUCTION_SCROLL_ROWS * AUCTION_COLUMNS)
        DrawScrollBar(x + m_scale * 250, y + m_scale * 53, m_scale * 110, (LoadItemCount + 4) / AUCTION_COLUMNS * SLOT_SIZE, cellHeight * 3 / 2, page * SLOT_SIZE);
    for (row = 0; row < AUCTION_ROWS; row++) {
        for (col = 0; col < AUCTION_COLUMNS; col++) {
            SetTouchArea(x + m_scale * 40 + col * cellWidth, y + m_scale * 50 + row * cellHeight, m_scale * 40, cellWidth, 0, (unsigned char)(row * AUCTION_COLUMNS + col));
            WINE_DrawImage24Fastest(&I_MainUI24[108], x + m_scale * 41 + col * cellWidth, y + m_scale * 49 + row * cellHeight, getOffScreen());
            if (GetMenuStateVal(4) - page * AUCTION_COLUMNS == row * AUCTION_COLUMNS + col) {
                WINE_DrawImage24Fastest(&I_MainUI24[109], x + m_scale * 38 + col * cellWidth - 1, y + m_scale * 45 + row * cellHeight, getOffScreen());
                WINESetCursorTarget(x + m_scale * 62 + col * cellWidth, y + m_scale * 70 + row * cellHeight, 170);
            }
            if (MartItem.records[row * AUCTION_COLUMNS + col].kind != 0 && LoadItemCount > row * AUCTION_COLUMNS + col)
                DrawItemIcon(&I_Icon[row * AUCTION_COLUMNS + col], x + m_scale * 51 + col * cellWidth, y + m_scale * 59 + row * cellHeight, 1);
        }
    }

    x += m_scale * 25;
    y += m_scale * 30;
    if (GetMenuStateVal(4) > 9)
        WINESetCursorTarget(x + m_scale * 55 + (GetMenuStateVal(4) - 10) * m_scale * 130, y + m_scale * 115, 170);
    sprintf(TEMPchar.text, "%d/%d", gNetData.page + 1, gNetData.pages);
    TextDrawBold(TEMPchar.text, x + m_scale * 120 + RelPos.values[0], y + m_scale * 106 + RelPos.values[1], 0xffff, m_scale, 1);
    if (gNetData.page != 0) {
        DrawUIBox24(&I_Default24[8], x + m_scale * 20, y + m_scale * 95, m_scale * 70, m_scale * 35, 0);
        TextDrawBold("PREV", x + m_scale * 55 + RelPos.values[0], y + m_scale * 106 + RelPos.values[1], 0xffff, m_scale, 1);
        SetTouchArea(x + m_scale * 20, y + m_scale * 95, m_scale * 70, m_scale * 35, 0, 10);
    } else {
        DrawUIBox24alpha(&I_Default24[8], x + m_scale * 20, y + m_scale * 95, m_scale * 70, m_scale * 35, 100, 0);
        setAlpha(120);
        TextDraw_F("PREV", x + m_scale * 55 + RelPos.values[0], y + m_scale * 106 + RelPos.values[1], 1, 11, m_scale, 1);
        setAlpha(255);
    }
    if (gNetData.page < gNetData.pages - 1) {
        DrawUIBox24(&I_Default24[8], x + m_scale * 150, y + m_scale * 95, m_scale * 70, m_scale * 35, 0);
        TextDrawBold("NEXT", x + m_scale * 185 + RelPos.values[0], y + m_scale * 106 + RelPos.values[1], 0xffff, m_scale, 1);
        SetTouchArea(x + m_scale * 150, y + m_scale * 95, m_scale * 70, m_scale * 35, 0, 11);
    } else {
        DrawUIBox24alpha(&I_Default24[8], x + m_scale * 150, y + m_scale * 95, m_scale * 70, m_scale * 35, 100, 0);
        setAlpha(120);
        TextDraw_F("NEXT", x + m_scale * 185 + RelPos.values[0], y + m_scale * 106 + RelPos.values[1], 1, 11, m_scale, 1);
        setAlpha(255);
    }
}
