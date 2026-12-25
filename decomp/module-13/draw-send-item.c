#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/wine-drawing.h"
#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/graphics-globals.h"
#include "../include/popup.h"
#include "../include/image.h"
#include "../include/selected-items.h"

/* Same layout as DrawSendGold. */
struct NetworkData {
    unsigned char unk_0[202];
    char recipient[12];
    char goldInput[16];
};

extern struct NetworkData gNetData;

extern Image24 I_Default24[100];
extern Image24 I_MainUI24[139];
extern Image24 I_Icon[30];
extern int frame;
extern int GetHScreenSizeX(void), GetHScreenSizeY(void), GetMenuStateVal(int);

#ifndef C2R_PORT
extern unsigned strlen(const char *);
#endif
extern void DrawUIBox24alpha(Image24 *, int, int, int, int, int, int);
extern void DrawUIBox24WidthAlpha2(Image24 *, int, int, int, int, int, int);
extern void DrawUIBox24(Image24 *, int, int, int, int, int);
extern void DrawUIBox24Width(Image24 *, int, int, int);

extern void DrawItemIcon(Image24 *, int, int, int);
extern int DrawItemName(Item *, int, int, int, int, int, int, int, int);
extern void TextDraw_F(const char *, int, int, int, int, int, int);
extern void TextDrawBold(const char *, int, int, int, int, int);

extern void WINESetCursor(int, int, int), DrawDigitPad(int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);

/* DrawSendItem 0x63508, 1136 bytes */
void DrawSendItem(void)
{
    int x = GetHScreenSizeX();
    int y = GetHScreenSizeY();
    int height = m_scale * 166;
    if (PopupState.values[0] == 0) {
        y -= m_scale * 25;
        height += m_scale * 65;
    }
    DrawUIBox24alpha(&I_Default24[10], x - m_scale * 100, y - m_scale * 90, m_scale * 200, height, 225, 0);
    DrawUIBox24WidthAlpha2(&I_MainUI24[137], x - m_scale * 95, y - m_scale * 84, m_scale * 190, 25, 255, 0);
    TextDraw_F(ppStr.rows[500], x + RelPos.values[0], y + RelPos.values[1] - m_scale * 74, 9, 1, m_scale, 1);
    DrawUIBox24alpha(&I_Default24[10], x - m_scale * 95, y - m_scale * 47, m_scale * 190, m_scale * 44, 120, 0);
    WINE_DrawImage24Fastest(&I_MainUI24[108], x - m_scale * 92, y - m_scale * 45, getOffScreen());
    DrawItemIcon(&I_Icon[GetMenuStateVal(3)], x - m_scale * 82, y - m_scale * 36, 0);
    DrawItemName(pSelectedItem.items[0], x - m_scale * 50 + RelPos.values[0], y + RelPos.values[1] - m_scale * 31, 999, 17, 0, 0, 0, 0);
    DrawUIBox24Width(&I_MainUI24[59], x - m_scale * 70, y + m_scale, m_scale * 142);
    if (gNetData.recipient[0] == 0)
        TextDrawBold(ppStr.rows[501], x + RelPos.values[0] - m_scale * 60, y + RelPos.values[1] + m_scale * 8, 0x9492, m_scale, 0);
    else
        TextDrawBold(gNetData.recipient, x + RelPos.values[0] - m_scale * 60, y + RelPos.values[1] + m_scale * 8, 0, m_scale, 0);
    if (PopupState.values[0] == 0) {
        if (frame % 10 > -5 && frame % 10 < 5) {
            unsigned length = strlen(gNetData.recipient);
            WINE_FillRect(x - m_scale * 60 + m_scale * 6 * length, y + m_scale * 7,
                m_scale * 3, m_scale * 14, 0x2959, 255, getOffScreen());
        }
        DrawDigitPad(x - m_scale * 80, y + m_scale * 30, 0);
    } else {
        /* Two buttons (states 1 and 2), the cursor 96 pixels per step. */
        WINESetCursor(GetHScreenSizeX() - m_scale * 49 + (PopupState.values[0] - 1) * 96 * m_scale, GetHScreenSizeY() + m_scale * 56, 170);
        DrawUIBox24(&I_Default24[8], GetHScreenSizeX() - m_scale * 85, GetHScreenSizeY() + m_scale * 32, m_scale * 73, m_scale * 36, 0);
        DrawUIBox24(&I_Default24[8], GetHScreenSizeX() - m_scale * 85 + m_scale * 96, GetHScreenSizeY() + m_scale * 32, m_scale * 73, m_scale * 36, 0);
        TextDraw_F(ppStr.rows[502], GetHScreenSizeX() - m_scale * 49 + RelPos.values[0], GetHScreenSizeY() + RelPos.values[1] + m_scale * 44, 1, 9, m_scale, 1);
        TextDraw_F(ppStr.rows[503], GetHScreenSizeX() + m_scale * 48 + RelPos.values[0], GetHScreenSizeY() + RelPos.values[1] + m_scale * 44, 1, 9, m_scale, 1);
        SetTouchArea(GetHScreenSizeX() - m_scale * 85, GetHScreenSizeY() + m_scale * 32, m_scale * 73, m_scale * 36, 5, 0);
        SetTouchArea(GetHScreenSizeX() - m_scale * 85 + m_scale * 96, GetHScreenSizeY() + m_scale * 32, m_scale * 73, m_scale * 36, 5, 1);
    }
}
