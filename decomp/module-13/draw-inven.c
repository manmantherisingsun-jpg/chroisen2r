#include "../include/wine-drawing.h"
#include "../include/primitive.h"
#include "../include/text.h"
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
extern void DrawUIBox24(Image24 *, int, int, int, int, int);
extern void TextDrawBold(const char *, int, int, int, int, int);
extern int str_width(const void *input, int scale);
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

/* DrawInven 0x57944, 1832 bytes */
void DrawInven(int mode, int depth)
{
    int x = GetHScreenSizeX() - m_scale * 120;
    int y = GetHScreenSizeY() - m_scale * 118;
    int i;
    int row;
    int col;
    int width;

    if (mode == 1)
        y = GetHScreenSizeY() - m_scale * 113;
    else if (mode == 2)
        y = GetHScreenSizeY() - m_scale * 115;

    for (i = 0; i < BAG_COUNT; i++) {
        if (GetMenuStateDepth() >= depth && GetMenuStateVal(depth) == i) {
            WINE_DrawImage24Fastest(&I_MainUI24[123], x - 1, y + m_scale * 24 + i * 36 * m_scale + 24, getOffScreen());
            WINE_DrawImage24Fastest(&I_MainUI24[38], x + m_scale * 7, y + m_scale * 32 + i * 36 * m_scale + 25, getOffScreen());
            WINESetCursorTarget(x + m_scale * 22, y + m_scale * 50 + i * 36 * m_scale + 25, 170);
        } else {
            WINE_DrawImage24Fastest(&I_MainUI24[122], x + m_scale * 2, y + m_scale * 26 + i * 36 * m_scale + 25, getOffScreen());
            if (Xion.record.bagCapacity[i] != 0)
                WINE_DrawImage24Fastest(&I_Default24[53], x + m_scale * 7, y + m_scale * 32 + i * 36 * m_scale + 25, getOffScreen());
        }
        SetTouchArea(x, y + m_scale * 26 + i * 36 * m_scale + 25, m_scale * 40, m_scale * 36, 0, i + 6);
    }

    for (row = 0; row < BAG_ROWS; row++) {
        for (col = 0; col < BAG_COLUMNS; col++) {
            SetTouchArea(x + m_scale * 40 + col * 40 * m_scale, y + m_scale * 36 + row * 36 * m_scale, m_scale * 40, m_scale * 38, 0, row * BAG_COLUMNS + col + 11);
            if (Xion.record.bagCapacity[GetMenuStateVal(depth)] > row * BAG_COLUMNS + col) {
                WINE_DrawImage24Fastest(&I_MainUI24[108], x + m_scale * 41 + col * 40 * m_scale, y + m_scale * 36 + row * 36 * m_scale - 1, getOffScreen());
                if (GetMenuStateVal(depth + 1) == row * BAG_COLUMNS + col && GetMenuStateDepth() == depth + 1) {
                    WINE_DrawImage24Fastest(&I_MainUI24[109], x + m_scale * 37 + col * 40 * m_scale + 1, y + m_scale * 32 + row * 36 * m_scale, getOffScreen());
                    WINESetCursorTarget(x + m_scale * 62 + col * 40 * m_scale, y + m_scale * 56 + row * 36 * m_scale, 170);
                }
                if (IsExistItem(&Xion.record.items[GetMenuStateVal(depth) * BAG_SLOTS + row * BAG_COLUMNS + col])) {
                    DrawItemIcon(&I_Icon[row * BAG_COLUMNS + col], x + m_scale * 51 + col * 40 * m_scale, y + m_scale * 45 + row * 36 * m_scale, 1);
                    if (Xion.record.items[GetMenuStateVal(depth) * BAG_SLOTS + row * BAG_COLUMNS + col].kind >= 32)
                        DrawDigit24(&I_Default24[28], x + m_scale * 70 + col * 40 * m_scale, y + m_scale * 57 + row * 36 * m_scale,
                                    GetItCount(&Xion.record.items[GetMenuStateVal(depth) * BAG_SLOTS + row * BAG_COLUMNS + col]),
                                    m_scale * 5, 10, 0, 2);
                    if (IsEquipedItem(row * BAG_COLUMNS + col + GetMenuStateVal(depth) * BAG_SLOTS))
                        WINE_DrawImage24Fastest(&I_Default24[40], x + m_scale * 45 + col * 40 * m_scale + 2, y + m_scale * 40 + row * 36 * m_scale, getOffScreen());
                }
            }
        }
    }

    if (GetMenuStateDepth() == depth + 1 && IsExistItem(&Xion.record.items[GetMenuStateVal(depth) * BAG_SLOTS + GetMenuStateVal(depth + 1)])) {
        if (Xion.record.showDescription == 0) {
            width = DrawItemName(pSelectedItem.items[0], x + m_scale * 8 + RelPos.values[0], y + m_scale * 221 + RelPos.values[1], 999, 17, 17, 0, 0, 1);
            DrawUIBox24(&I_Default24[23], x + m_scale * 4, y + m_scale * 217, m_scale * 55 + width, m_scale * 20, 0);
            width = DrawItemName(pSelectedItem.items[0], x + m_scale * 8 + RelPos.values[0], y + m_scale * 221 + RelPos.values[1], 999, 17, 0, 0, 0, 0);
            /* frame height, then the source offset of frame 1 (frame * height / frames) */
            WINE_DrawImageFaster(&I_Default[3], x + m_scale * 15 + width, y + m_scale * 223, I_Default[3].width, I_Default[3].height / ICON_FRAMES, 0, 1 * I_Default[3].height / ICON_FRAMES, 0, ClearVal, getOffScreen());
            SetTouchAreaNewEx(x + m_scale * 25 + width, y + m_scale * 218, 40, 15, m_scale * 3, 0);
        } else {
            DrawItemDescript(&Xion.record.items[GetMenuStateVal(depth) * BAG_SLOTS + GetMenuStateVal(depth + 1)],
                             x + m_scale * 68 + GetMenuStateVal(depth + 1) % BAG_COLUMNS * 40 * m_scale,
                             y + m_scale * 59 + GetMenuStateVal(depth + 1) / BAG_COLUMNS * 36 * m_scale, 0, 0);
        }
        return;
    }
    if (GetMenuStateDepth() == depth && mode == 0) {
        DrawUIBox24(&I_Default24[23], x + m_scale * 64 - (str_width(ppStr.text + 422000, m_scale) + 20) / 2, y + m_scale * 217, str_width(ppStr.text + 422000, m_scale) + 20, m_scale * 20, 2);
        TextDrawBold(ppStr.text + 422000, x + m_scale * 64 + RelPos.values[0], y + m_scale * 221 + RelPos.values[1], 0xffff, m_scale, 1);
        SetTouchArea(x + m_scale * 26, y + m_scale * 210, m_scale * 80, m_scale * 30, 0, 36);
    }
}
