#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/wine-drawing.h"
#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"
#include "../include/selected-items.h"

/* Item action popup: the item header, then one button per bit set in
   SelectedItemFunc, two per row. */
enum {
    ITEM_FUNCTIONS = 10
};

extern int SelectedItemFunc;            /* bit i: action i is offered */
extern Image24 I_Default24[100];
extern Image24 I_MainUI24[139];
extern Image24 I_Icon[30];

extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern int GetMenuStateVal(int), GetMenuStateDepth(void);
extern int getFunctionCount(int);
extern int IsEquipedpItem(Item *);

extern void DrawSmallBase(int, int, int);
extern int DrawItemName(Item *, int, int, int, int, int, int, int, int);
extern void DrawItemIcon(Image24 *, int, int, int);
extern void DrawUIBox24alpha(Image24 *, int, int, int, int, int, int);
extern void DrawUIBox24Width(Image24 *, int, int, int);

extern int TextDrawSentence(const char *, int, int, int, int, int, int, int, int, int, int, int);
extern void WINESetCursorTarget(int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);
#ifndef C2R_PORT
extern char *strcpy(char *, const char *);
#endif

/* DrawItemPopup 0x5806c, 1152 bytes */
void DrawItemPopup(void)
{
    int x = GetHScreenSizeX();
    int y = GetHScreenSizeY();
    char names[ITEM_FUNCTIONS][100];
    int height;
    int nameWidth;
    int i;
    int count;

    strcpy(names[0], ppStr.rows[423]);
    strcpy(names[1], ppStr1.rows[423]);
    strcpy(names[2], ppStr2.rows[423]);
    strcpy(names[3], ppStr3.rows[423]);
    strcpy(names[4], ppStr1.rows[424]);
    strcpy(names[5], ppStr2.rows[424]);
    strcpy(names[6], ppStr3.rows[424]);
    strcpy(names[7], ppStr3.rows[422]);
    strcpy(names[8], ppStr1.rows[422]);
    strcpy(names[9], ppStr2.rows[422]);
    height = ((getFunctionCount(SelectedItemFunc) + 1) / 2 + 1) * 45;
    y -= height * m_scale / 2;
    DrawSmallBase(0, height + 5, 0);
    nameWidth = DrawItemName(pSelectedItem.items[0], x + RelPos.values[0] + m_scale * 15, y + RelPos.values[1] + m_scale * 22, 999, 17, 0, 0, 14, 1);
    DrawUIBox24alpha(&I_Default24[10], x - m_scale * 100, y + m_scale * 3, m_scale * 200, m_scale * 41, 120, 2);
    WINE_DrawImage24Fastest(&I_MainUI24[108], x - m_scale * 95, y + m_scale * 4, getOffScreen());
    DrawItemIcon(&I_Icon[GetMenuStateVal(3)], x - m_scale * 85, y + m_scale * 13, 1);
    if (nameWidth > 280)
        DrawItemName(pSelectedItem.items[0], x + RelPos.values[0] - m_scale * 52, y + RelPos.values[1] + m_scale * 12, 280, 17, 0, 0, 14, 0);
    else
        DrawItemName(pSelectedItem.items[0], x + RelPos.values[0] - m_scale * 52, y + RelPos.values[1] + m_scale * 17, 999, 17, 0, 0, 14, 0);
    if (IsEquipedpItem(pSelectedItem.items[0]) == 1)
        strcpy(names[0], ppStr.rows[424]);
    count = 0;
    for (i = 0; i < ITEM_FUNCTIONS; i++) {
        if (SelectedItemFunc >> i & 1) {
            SetTouchArea(x - m_scale * 87 + count % 2 * 100 * m_scale, y + m_scale * 50 + count / 2 * 45 * m_scale, m_scale * 75, I_Default24[9].height, m_scale * 4, count + 6);
            if (GetMenuStateVal(4) == count && GetMenuStateDepth() == 4) {
                DrawUIBox24Width(&I_MainUI24[123], x - m_scale * 89 + count % 2 * 100 * m_scale, y + m_scale * 48 + count / 2 * 45 * m_scale - 1, m_scale * 79);
                TextDrawSentence(names[i], x - m_scale * 50 + count % 2 * 100 * m_scale + RelPos.values[0], y + m_scale * 66 + count / 2 * 45 * m_scale + RelPos.values[1], 140, 22, 15, 10, 0, 255, 255, m_scale, 1);
                WINESetCursorTarget(x - m_scale * 50 + count % 2 * 100 * m_scale, y + m_scale * 71 + count / 2 * 45 * m_scale, 170);
            } else {
                DrawUIBox24Width(&I_Default24[9], x - m_scale * 87 + count % 2 * 100 * m_scale, y + m_scale * 50 + count / 2 * 45 * m_scale, m_scale * 75);
                TextDrawSentence(names[i], x - m_scale * 50 + count % 2 * 100 * m_scale + RelPos.values[0], y + m_scale * 66 + count / 2 * 45 * m_scale + RelPos.values[1], 140, 22, 1, 10, 2, 255, 255, m_scale, 1);
            }
            count++;
        }
    }
}
