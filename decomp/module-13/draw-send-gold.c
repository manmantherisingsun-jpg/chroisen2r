#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/wine-drawing.h"
#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/graphics-globals.h"
#include "../include/popup.h"
#include "../include/image.h"

struct NetworkData {
    unsigned char unk_0[202];
    char recipient[12];
    char goldInput[16];
};

extern struct NetworkData gNetData;

extern int   frame;
extern int GetHScreenSizeX(void), GetHScreenSizeY(void), GetGold(void);
#ifndef C2R_PORT
extern unsigned strlen(const char *);
extern int strcmp(const char *, const char *);
#endif
extern void DrawUIBox24alpha(struct Image24 *, int, int, int, int, int, int);
extern void DrawUIBox24WidthAlpha2(struct Image24 *, int, int, int, int, int, int);
extern void DrawUIBox24(struct Image24 *, int, int, int, int, int);
extern void DrawUIBox24Width(struct Image24 *, int, int, int);

extern void DrawDigit24(struct Image24 *, int, int, int, int, int, int, int);
extern void TextDraw_F(const char *, int, int, int, int, int, int);
extern void TextDrawBold(const char *, int, int, int, int, int);

extern void WINESetCursor(int, int, int), DrawDigitPad(int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);

/* DrawSendGold 0x639e8, 1404 bytes */
void DrawSendGold(void)
{
    int x = GetHScreenSizeX();
    int y = GetHScreenSizeY();
    int height = m_scale * 180;
    if (PopupState.values[0] < 2) {
        y -= m_scale * 25;
        height += m_scale * 53;
    }
    DrawUIBox24alpha(&I_Default24[10], x - m_scale * 100, y - m_scale * 90, m_scale * 200, height, 225, 0);
    DrawUIBox24WidthAlpha2(&I_MainUI24[137], x - m_scale * 95, y - m_scale * 84, m_scale * 190, 25, 255, 0);
    TextDraw_F(ppStr.rows[505], x + RelPos.values[0], y + RelPos.values[1] - m_scale * 74, 9, 1, m_scale, 1);
    DrawUIBox24(&I_MainUI24[129], x - m_scale * 66, y - m_scale * 46, m_scale * 132, m_scale * 20, 0);
    WINE_DrawImage24Fastest(&I_MainUI24[41], x - m_scale * 60, y - m_scale * 41, getOffScreen());
    DrawDigit24(&I_Default24[63], x + m_scale * 59, y - m_scale * 43, GetGold(), m_scale * 7, 13, 0, 2);
    DrawUIBox24Width(&I_MainUI24[59], x - m_scale * 70, y - m_scale * 25, m_scale * 142);
    if (gNetData.goldInput[0] == 0)
        TextDrawBold(ppStr.rows[506], x + RelPos.values[0] - m_scale * 60, y + RelPos.values[1] - m_scale * 18, 0x9492, m_scale, 0);
    else
        TextDrawBold(gNetData.goldInput, x + RelPos.values[0] - m_scale * 60, y + RelPos.values[1] - m_scale * 18, 0, m_scale, 0);
    DrawUIBox24Width(&I_MainUI24[59], x - m_scale * 70, y + m_scale * 4, m_scale * 142);
    if (gNetData.recipient[0] == 0)
        TextDrawBold(ppStr.rows[507], x + RelPos.values[0] - m_scale * 60, y + RelPos.values[1] + m_scale * 11, 0x9492, m_scale, 0);
    else
        TextDrawBold(gNetData.recipient, x + RelPos.values[0] - m_scale * 60, y + RelPos.values[1] + m_scale * 11, 0, m_scale, 0);
    if (PopupState.values[0] == 0) {
        if (frame % 10 > -5 && frame % 10 < 5) {
            unsigned length = strlen(gNetData.goldInput);
            WINE_FillRect(x - m_scale * 60 + m_scale * 6 * length, y - m_scale * 19,
                m_scale * 3, m_scale * 14, 0x2959, 255, getOffScreen());
        }
        WINESetCursor(0, 0, 0);
    } else if (PopupState.values[0] == 1) {
        if (frame % 10 > -5 && frame % 10 < 5) {
            unsigned length = strlen(gNetData.recipient);
            WINE_FillRect(x - m_scale * 60 + m_scale * 6 * length, y + m_scale * 10,
                m_scale * 3, m_scale * 14, 0x2959, 255, getOffScreen());
        }
        WINESetCursor(0, 0, 0);
    }
    if (PopupState.values[0] > 0 && strcmp(gNetData.goldInput, "100000") == 0)
        TextDrawBold("[MAX]", x + RelPos.values[0] - m_scale * 22, y + RelPos.values[1] - m_scale * 18, 0xfa80, m_scale, 0);
    if (PopupState.values[0] < 2) {
        DrawDigitPad(x - m_scale * 80, y + m_scale * 32, 0);
    } else {
        /* Two buttons, the second one 96-pixel step right of the first (states 2 and 3). */
        DrawUIBox24(&I_Default24[8], GetHScreenSizeX() - m_scale * 85, GetHScreenSizeY() + m_scale * 40, m_scale * 73, m_scale * 36, 0);
        DrawUIBox24(&I_Default24[8], GetHScreenSizeX() - m_scale * 85 + m_scale * 96, GetHScreenSizeY() + m_scale * 40, m_scale * 73, m_scale * 36, 0);
        TextDraw_F(ppStr.rows[508], GetHScreenSizeX() - m_scale * 49 + RelPos.values[0], GetHScreenSizeY() + RelPos.values[1] + m_scale * 52, 1, 9, m_scale, 1);
        TextDraw_F(ppStr.rows[509], GetHScreenSizeX() + m_scale * 48 + RelPos.values[0], GetHScreenSizeY() + RelPos.values[1] + m_scale * 52, 1, 9, m_scale, 1);
        WINESetCursor(GetHScreenSizeX() - m_scale * 49 + (PopupState.values[0] - 2) * 96 * m_scale, GetHScreenSizeY() + m_scale * 58, 170);
        SetTouchArea(GetHScreenSizeX() - m_scale * 85, GetHScreenSizeY() + m_scale * 40, m_scale * 73, m_scale * 36, 5, 0);
        SetTouchArea(GetHScreenSizeX() - m_scale * 85 + m_scale * 96, GetHScreenSizeY() + m_scale * 40, m_scale * 73, m_scale * 36, 5, 1);
    }
}
