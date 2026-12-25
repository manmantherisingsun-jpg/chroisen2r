#include "../include/wine-drawing.h"
#include "../include/primitive.h"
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
    FUSION_COLUMNS = 5,
    FUSION_ROWS = 3,
    SLOT_SIZE = 38,
    NO_ITEM = 255,
    ICON_FRAMES = 3        /* I_Default[3] is a strip of three equal frames */
};

extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern void DrawSmallBase(int, int, int);
extern void DrawUIBox24WidthAlpha2(Image24 *, int, int, int, int, int, int);
extern void DrawUIBox24alpha(Image24 *, int, int, int, int, int, int);
extern void DrawUIBox24(Image24 *, int, int, int, int, int);
extern void DrawScrollBar(int, int, int, int, int, int);
extern void TextDraw_F(const char *, int, int, int, int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);
extern void SetTouchAreaNewEx(int, int, int, int, int, int);
extern void WINESetCursorTarget(int, int, int);


extern void DrawItemIcon(Image24 *, int, int, int);
extern int DrawItemName(Item *, int, int, int, int, int, int, int, int);
extern void DrawItemDescript(Item *, int, int, int, int);
extern int IsExistItem(Item *);

/* DrawFusion 0x5b8f8, 1560 bytes */
void DrawFusion(void)
{
    int x = GetHScreenSizeX();
    int y = GetHScreenSizeY() - m_scale * 115;
    int boxWidth;
    int boxOffset;
    int width;
    int page;
    int row;
    int col;

    DrawSmallBase(0, 210, 0);
    DrawUIBox24WidthAlpha2(&I_MainUI24[137], x - m_scale * 100, y + m_scale * 15, m_scale * 200, 25, 255, 0);
    TextDraw_F("FUSION", x + RelPos.values[0], y + m_scale * 25 + RelPos.values[1], 9, 1, m_scale, 1);
    boxWidth = m_scale * 200;
    boxOffset = -boxWidth / 2;
    width = DrawItemName(pSelectedItem.items[0], x + RelPos.values[0] + boxOffset + m_scale * 50, y + RelPos.values[1] + m_scale * 64, 999, 16, 1, 0, 0, 1);
    DrawUIBox24alpha(&I_Default24[10], x + boxOffset, y + m_scale * 54, boxWidth, m_scale * 44, 120, 2);
    WINE_DrawImage24Fastest(&I_MainUI24[108], x + boxOffset + m_scale * 6, y + m_scale * 57, getOffScreen());
    DrawItemIcon(I_SelectedIcon, x + boxOffset + m_scale * 16, y + m_scale * 66, 1);
    if (width > 280)
        DrawItemName(pSelectedItem.items[0], x + RelPos.values[0] + boxOffset + m_scale * 50, y + RelPos.values[1] + m_scale * 64, 280, 17, 0, 0, 0, 0);
    else
        DrawItemName(pSelectedItem.items[0], x + RelPos.values[0] + boxOffset + m_scale * 50, y + RelPos.values[1] + m_scale * 69, 999, 17, 0, 0, 0, 0);

    page = PopupState.values[1];
    if (LoadItemCount > FUSION_ROWS * FUSION_COLUMNS)
        DrawScrollBar(x + m_scale * 97, y + m_scale * 105, m_scale * 108, (LoadItemCount + FUSION_COLUMNS - 1) / FUSION_COLUMNS * SLOT_SIZE, 114, page * SLOT_SIZE);

    x -= m_scale * 137;
    y += m_scale * 51;
    for (row = 0; row < FUSION_ROWS; row++) {
        for (col = 0; col < FUSION_COLUMNS; col++) {
            SetTouchArea(x + m_scale * 40 + col * SLOT_SIZE * m_scale, y + m_scale * 51 + row * SLOT_SIZE * m_scale, m_scale * 40, m_scale * 38, 0, (unsigned char)(row * FUSION_COLUMNS + 6 + col));
            if (TargetItemNumber[row * FUSION_COLUMNS + col] != NO_ITEM && IsExistItem(&Xion.record.items[TargetItemNumber[row * FUSION_COLUMNS + col]])) {
                WINE_DrawImage24Fastest(&I_MainUI24[108], x + m_scale * 41 + col * SLOT_SIZE * m_scale, y + m_scale * 50 + row * SLOT_SIZE * m_scale, getOffScreen());
                if (PopupState.values[0] - page * FUSION_COLUMNS == row * FUSION_COLUMNS + col) {
                    WINE_DrawImage24Fastest(&I_MainUI24[109], x + m_scale * 38 + col * SLOT_SIZE * m_scale - 1, y + m_scale * 46 + row * SLOT_SIZE * m_scale - 1, getOffScreen());
                    WINESetCursorTarget(x + m_scale * 62 + col * SLOT_SIZE * m_scale, y + m_scale * 71 + row * SLOT_SIZE * m_scale, 170);
                }
                DrawItemIcon(&I_Icon[row * FUSION_COLUMNS + col], x + m_scale * 51 + col * SLOT_SIZE * m_scale, y + m_scale * 60 + row * SLOT_SIZE * m_scale, 1);
            }
        }
    }

    x += m_scale * 25;
    y -= m_scale * 65;
    if (IsExistItem(&Xion.record.items[TargetItemNumber[PopupState.values[0] - page * FUSION_COLUMNS]])) {
        if (Xion.record.showDescription == 0) {
            width = DrawItemName(pSelectedItem.items[1], x + m_scale * 9 + RelPos.values[0], y + m_scale * 218 + RelPos.values[1], 999, 17, 17, 0, 0, 1);
            DrawUIBox24(&I_Default24[23], x + m_scale * 7, y + m_scale * 214, m_scale * 55 + width, m_scale * 20, 0);
            width = DrawItemName(pSelectedItem.items[1], x + m_scale * 9 + RelPos.values[0], y + m_scale * 218 + RelPos.values[1], 999, 17, 0, 0, 0, 0);
            /* frame height, then the source offset of frame 1 (frame * height / frames) */
            WINE_DrawImageFaster(&I_Default[3], x + m_scale * 15 + width, y + m_scale * 220, I_Default[3].width, I_Default[3].height / ICON_FRAMES, 0, 1 * I_Default[3].height / ICON_FRAMES, 0, ClearVal, getOffScreen());
            SetTouchAreaNewEx(x + m_scale * 25 + width, y + m_scale * 218, 40, 15, m_scale * 3, 0);
        } else {
            DrawItemDescript(pSelectedItem.items[1], x + m_scale * 42 + PopupState.values[0] % FUSION_COLUMNS * SLOT_SIZE * m_scale,
                             y + m_scale * 136 + (PopupState.values[0] / FUSION_COLUMNS - page) * SLOT_SIZE * m_scale, 0, 0);
        }
    }
}
