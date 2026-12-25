#include "../include/wine-drawing.h"
#include "../include/primitive.h"
#include "../include/text.h"
#include "../include/geometry.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"
#include "../include/item.h"
#include "../include/item-icon-state.h"
#include "../include/item-tables.h"
#include "../include/popup.h"
#include "../include/selected-items.h"
#include "../include/skill.h"
#include "../include/frame-buffer.h"

enum {
    SHORTCUT_COLUMNS = 5,
    SHORTCUT_ROWS = 2,
    SHORTCUT_SOURCE_ITEM = 1,   /* GetMenuStateVal(1): the entry being bound is an item, not a skill */
    SHORTCUT_BUTTON_LEFT = 10,  /* PopupState.values[0] past the ten slots: the two buttons below */
    SHORTCUT_BUTTON_RIGHT = 11
};

extern Image24 I_SHORTCUT[10];  /* 0x4c6d0c [160]: icons of the ten bound shortcuts */

extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern int GetMenuStateVal(int);
extern void DrawUIBox24alpha(Image24 *, int, int, int, int, int, int);
extern void DrawUIBox24Width(Image24 *, int, int, int);
extern void TextDrawBold(const char *, int, int, int, int, int);
extern int TextDrawSentence(const char *, int, int, int, int, int, int, int, int, int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);
extern void WINESetCursorTarget(int, int, int);

extern void DrawItemIcon(Image24 *, int, int, int);

/* DrawShortCut 0x5a518, 1344 bytes: bind the selected item or skill to one of ten shortcut slots. */
void DrawShortCut(void)
{
    int x = GetHScreenSizeX() - m_scale * 120;
    int y = GetHScreenSizeY() - m_scale * 120;
    int slot;
    int row;
    int col;

    DrawUIBox24alpha(&I_Default24[10], x + m_scale * 19, y + m_scale * 22, m_scale * 210, m_scale * 193, 200, 0);
    TextDrawBold(ppStr.text + 440000, x + m_scale * 120 + RelPos.values[0], y + m_scale * 30 + RelPos.values[1], 0xffdf, m_scale, 1);
    WINE_DrawImage24Fastest(&I_MainUI24[135], x + m_scale * 23, y + m_scale * 39, getOffScreen());
    DrawItemIcon(&I_Icon[GetMenuStateVal(3)], x + m_scale * 34, y + m_scale * 50, 0);
    slot = GetMenuStateVal(3);
    if (GetMenuStateVal(1) == SHORTCUT_SOURCE_ITEM)
        TextDrawBold(pSelectedItem.items[0]->name, x + m_scale * 70 + RelPos.values[0], y + m_scale * 55 + RelPos.values[1], 0xffdf, m_scale, 0);
    else
        TextDrawBold(pSkill.groups[GetMenuStateVal(2)][slot].name, x + m_scale * 70 + RelPos.values[0], y + m_scale * 55 + RelPos.values[1], 0xffdf, m_scale, 0);

    for (row = 0; row < SHORTCUT_ROWS; row++) {
        for (col = 0; col < SHORTCUT_COLUMNS; col++) {
            WINE_DrawImage24Fastest(&I_MainUI24[135], x + m_scale * 23 + col * 40 * m_scale, y + m_scale * 79 + row * 40 * m_scale, getOffScreen());
            SetTouchArea(x + m_scale * 27 + col * 40 * m_scale, y + m_scale * 83 + row * 40 * m_scale, I_MainUI24[36].width, I_MainUI24[36].height, m_scale * 4, row * SHORTCUT_COLUMNS + col + 6);
            if (PopupState.values[0] == row * SHORTCUT_COLUMNS + col)
                WINESetCursorTarget(x + m_scale * 42 + col * 40 * m_scale, y + m_scale * 100 + row * 40 * m_scale, 170);
            if (ShortCutInfoKind[row * SHORTCUT_COLUMNS + col] != 0)
                DrawItemIcon(&I_SHORTCUT[row * SHORTCUT_COLUMNS + col], x + m_scale * 34 + col * 40 * m_scale, y + m_scale * 90 + row * 40 * m_scale, 0);
        }
    }

    DrawUIBox24Width(&I_Default24[9], x + m_scale * 37, y + m_scale * 165, m_scale * 75);
    DrawUIBox24Width(&I_Default24[9], x + m_scale * 132, y + m_scale * 165, m_scale * 75);
    SetTouchArea(x + m_scale * 37, y + m_scale * 165, m_scale * 75, I_Default24[9].height, m_scale * 4, 16);
    SetTouchArea(x + m_scale * 132, y + m_scale * 165, m_scale * 75, I_Default24[9].height, m_scale * 4, 17);
    if (PopupState.values[0] == SHORTCUT_BUTTON_LEFT) {
        TextDrawSentence(ppStr.text + 441000, x + m_scale * 75 + RelPos.values[0], y + m_scale * 182 + RelPos.values[1], 150, 22, 2, 10, 2, 255, 255, m_scale, 1);
        TextDrawSentence(ppStr.text + 442000, x + m_scale * 170 + RelPos.values[0], y + m_scale * 182 + RelPos.values[1], 150, 22, 1, 10, 2, 255, 255, m_scale, 1);
        WINESetCursorTarget(x + m_scale * 75, y + m_scale * 185, 170);
    } else if (PopupState.values[0] == SHORTCUT_BUTTON_RIGHT) {
        TextDrawSentence(ppStr.text + 441000, x + m_scale * 75 + RelPos.values[0], y + m_scale * 182 + RelPos.values[1], 150, 22, 1, 10, 2, 255, 255, m_scale, 1);
        TextDrawSentence(ppStr.text + 442000, x + m_scale * 170 + RelPos.values[0], y + m_scale * 182 + RelPos.values[1], 150, 22, 2, 10, 2, 255, 255, m_scale, 1);
        WINESetCursorTarget(x + m_scale * 170, y + m_scale * 185, 170);
    } else {
        TextDrawSentence(ppStr.text + 441000, x + m_scale * 75 + RelPos.values[0], y + m_scale * 182 + RelPos.values[1], 150, 22, 1, 10, 2, 255, 255, m_scale, 1);
        TextDrawSentence(ppStr.text + 442000, x + m_scale * 170 + RelPos.values[0], y + m_scale * 182 + RelPos.values[1], 150, 22, 1, 10, 2, 255, 255, m_scale, 1);
    }
}
