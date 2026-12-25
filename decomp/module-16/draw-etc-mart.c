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
    MART_COLUMNS = 5,
    MART_ROWS = 5,
    SLOT_SIZE = 38,
    ICON_FRAMES = 3,       /* I_Default[3] is a strip of three equal frames */
    DRAWN_FRAME = 1        /* the strip frame drawn after the name: source y = frame * height / frames */
};

extern Image24 I_Default24[100];
extern Image24 I_MainUI24[139];

extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern int GetMenuStateDepth(void), GetMenuStateVal(int), GetMenuStateVal2(int);
extern int GetGold(void);
extern void DrawUIBox24WidthAlpha2(Image24 *, int, int, int, int, int, int);
extern void DrawUIBox24(Image24 *, int, int, int, int, int);
extern void DrawScrollBar(int, int, int, int, int, int);
extern int TextDrawSentence(const char *, int, int, int, int, int, int, int, int, int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);
extern void SetTouchAreaNewEx(int, int, int, int, int, int);
extern void WINESetCursorTarget(int, int, int);


extern void DrawItemIcon(Image24 *, int, int, int);
extern int DrawDigit24(Image24 *, int, int, unsigned, int, int, int, int);
extern int DrawItemNameWithGold(Item *, int, int, int, int, int, int);
extern void DrawItemDescript(Item *, int, int, int, int);

/* DrawETCMart 0x71d4c, 1392 bytes: the miscellaneous-goods shop (gold, the 5 x 5 item grid and the selected item). */
void DrawETCMart(void)
{
    int x = GetHScreenSizeX() - m_scale * 120;
    int y = GetHScreenSizeY() - m_scale * 120;
    int page;
    int row;
    int col;
    int width;

    DrawUIBox24WidthAlpha2(&I_MainUI24[104], x + m_scale * 5, y + m_scale * 7, m_scale * 230, 10, 255, 0);
    DrawUIBox24(&I_MainUI24[129], x + m_scale * 20, y + m_scale * 7, m_scale * 200, m_scale * 22, 2);
    WINE_DrawImage24Fastest(&I_MainUI24[41], x + m_scale * 40, y + m_scale * 13, getOffScreen());
    DrawDigit24(&I_Default24[63], x + m_scale * 200, y + m_scale * 11, GetGold(), m_scale * 9 - 2, 13, 0, 2);
    WINE_DrawImage24Fastest(&I_MainUI24[123], x, y + m_scale * 37, getOffScreen());
    TextDrawSentence(ppStr.rows[604], x + m_scale * 20 + RelPos.values[0], y + m_scale * 57 + RelPos.values[1], 66, 22, 15, 10, 0, 255, 255, m_scale, 1);

    page = GetMenuStateVal2(2);
    if (LoadItemCount > MART_ROWS * MART_COLUMNS)
        DrawScrollBar(x + m_scale * 232, y + m_scale * 50, m_scale * 180, (LoadItemCount + MART_COLUMNS - 1) / MART_COLUMNS * SLOT_SIZE, 190, page * SLOT_SIZE);

    for (row = 0; row < MART_ROWS; row++) {
        for (col = 0; col < MART_COLUMNS; col++) {
            if (MartItem.records[row * MART_COLUMNS + col].kind != 0) {
                SetTouchArea(x + m_scale * 40 + col * SLOT_SIZE * m_scale, y + m_scale * 41 + row * SLOT_SIZE * m_scale, m_scale * 40, m_scale * 38, 0, (unsigned char)(row * MART_COLUMNS + col));
                WINE_DrawImage24Fastest(&I_MainUI24[108], x + m_scale * 41 + col * SLOT_SIZE * m_scale, y + m_scale * 40 + row * SLOT_SIZE * m_scale + 1, getOffScreen());
                if (GetMenuStateVal(2) - page * MART_COLUMNS == row * MART_COLUMNS + col && GetMenuStateDepth() == 2) {
                    WINE_DrawImage24Fastest(&I_MainUI24[109], x + m_scale * 37 + col * SLOT_SIZE * m_scale + 1, y + m_scale * 36 + row * SLOT_SIZE * m_scale, getOffScreen());
                    WINESetCursorTarget(x + m_scale * 62 + col * SLOT_SIZE * m_scale, y + m_scale * 61 + row * SLOT_SIZE * m_scale, 170);
                }
                DrawItemIcon(&I_Icon[row * MART_COLUMNS + col], x + m_scale * 51 + col * SLOT_SIZE * m_scale, y + m_scale * 50 + row * SLOT_SIZE * m_scale, 0);
            }
        }
    }

    if (GetMenuStateDepth() == 2 && MartItem.records[GetMenuStateVal(2) - page * MART_COLUMNS].kind != 0) {
        if (Xion.record.showDescription == 0) {
            width = DrawItemNameWithGold(pSelectedItem.items[0], x + m_scale * 9 + RelPos.values[0], y + m_scale * 218 + RelPos.values[1], 17, 17, 0, 1);
            DrawUIBox24(&I_Default24[23], x + m_scale * 7, y + m_scale * 214, width + 105, m_scale * 20, 0);
            DrawItemNameWithGold(pSelectedItem.items[0], x + m_scale * 9 + RelPos.values[0], y + m_scale * 218 + RelPos.values[1], 17, 0, 0, 0);
            WINE_DrawImageFaster(&I_Default[3], x + m_scale * 5 + width + m_scale * 8, y + m_scale * 220, I_Default[3].width, I_Default[3].height / ICON_FRAMES, 0, DRAWN_FRAME * I_Default[3].height / ICON_FRAMES, 0, ClearVal, getOffScreen());
            SetTouchAreaNewEx(x + m_scale * 25 + width, y + m_scale * 218, 40, 15, m_scale * 3, 0);
        } else {
            DrawItemDescript(pSelectedItem.items[0], x + m_scale * 69 + GetMenuStateVal(2) % MART_COLUMNS * SLOT_SIZE * m_scale, y + m_scale * 62 + (GetMenuStateVal(2) / MART_COLUMNS - page) * SLOT_SIZE * m_scale, 0, 1);
        }
    }
}
