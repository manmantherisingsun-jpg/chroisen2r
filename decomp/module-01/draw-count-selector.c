#include "../include/wine-drawing.h"
#include "../include/primitive.h"
#include "../include/text.h"
#include "../include/geometry.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"
#include "../include/popup.h"
#include "../include/frame-buffer.h"

enum {
    POPUP_COUNT_130 = 130,    /* popup kinds with their own title row (purpose not yet named) */
    POPUP_COUNT_131 = 131,
    COUNT_UNITS = 0,          /* PopupState.values[1]: the digit column the cursor is on */
    COUNT_TENS = 1
};

extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern int GetPopup(void);
extern void DrawUIBox24(Image24 *, int, int, int, int, int);
extern void TextDraw_F(const char *, int, int, int, int, int, int);
extern void DrawDigit24(Image24 *, int, int, int, int, int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);
extern void WINESetCursor(int, int, int);


/* DrawCountSelector 0x19978, 1072 bytes: two-digit drum (tens, units) for PopupState.values[0]. */
void DrawCountSelector(void)
{
    int x = GetHScreenSizeX();
    int y = GetHScreenSizeY();

    DrawUIBox24(&I_Default24[23], x - m_scale * 65, y - m_scale * 85, m_scale * 130, m_scale * 170, 2);
    if (GetPopup() == POPUP_COUNT_130)
        TextDraw_F(ppStr.text + 246000, x + RelPos.values[0], y + RelPos.values[1] - m_scale * 75, 1, 9, m_scale, 1);
    else if (GetPopup() == POPUP_COUNT_131)
        TextDraw_F(ppStr.text + 247000, x + RelPos.values[0], y + RelPos.values[1] - m_scale * 75, 1, 9, m_scale, 1);
    else
        TextDraw_F(ppStr.text + 248000, x + RelPos.values[0], y + RelPos.values[1] - m_scale * 75, 1, 9, m_scale, 1);
    WINE_DrawImage24Fastest(&I_MainUI24[69], x - m_scale * 40, y - m_scale * 52, getOffScreen());

    DrawDigit24(&I_MainUI24[71], x - m_scale * 24, y - m_scale * 47, (PopupState.values[0] / 10 + 8) % 10, 10, 10, 0, 0);
    DrawDigit24(&I_MainUI24[71], x - m_scale * 24, y - m_scale * 27, (PopupState.values[0] / 10 + 9) % 10, 10, 10, 0, 0);
    DrawDigit24(&I_MainUI24[71], x - m_scale * 24, y - m_scale * 7, PopupState.values[0] / 10, 10, 10, 0, 0);
    DrawDigit24(&I_MainUI24[71], x - m_scale * 24, y + m_scale * 13, (PopupState.values[0] / 10 + 1) % 10, 10, 10, 0, 0);
    DrawDigit24(&I_MainUI24[71], x - m_scale * 24, y + m_scale * 33, (PopupState.values[0] / 10 + 2) % 10, 10, 10, 0, 0);
    DrawDigit24(&I_MainUI24[71], x + m_scale * 14, y - m_scale * 47, (PopupState.values[0] + 8) % 10, 10, 10, 0, 0);
    DrawDigit24(&I_MainUI24[71], x + m_scale * 14, y - m_scale * 27, (PopupState.values[0] + 9) % 10, 10, 10, 0, 0);
    DrawDigit24(&I_MainUI24[71], x + m_scale * 14, y - m_scale * 7, PopupState.values[0] % 10, 10, 10, 0, 0);
    DrawDigit24(&I_MainUI24[71], x + m_scale * 14, y + m_scale * 13, (PopupState.values[0] + 1) % 10, 10, 10, 0, 0);
    DrawDigit24(&I_MainUI24[71], x + m_scale * 14, y + m_scale * 33, (PopupState.values[0] + 2) % 10, 10, 10, 0, 0);

    if (PopupState.values[1] == COUNT_UNITS)
        WINESetCursor(x + m_scale * 18, y, 170);
    else if (PopupState.values[1] == COUNT_TENS)
        WINESetCursor(x - m_scale * 19, y, 170);
    WINE_DrawImage24Fastest(&I_MainUI24[70], x - m_scale * 41, y - m_scale * 15, getOffScreen());

    SetTouchArea(x - m_scale * 40, y - m_scale * 60, m_scale * 40, m_scale * 50, 0, 0);
    SetTouchArea(x - m_scale * 40, y + m_scale * 10, m_scale * 40, m_scale * 50, 0, 1);
    SetTouchArea(x, y - m_scale * 60, m_scale * 40, m_scale * 50, 0, 2);
    SetTouchArea(x, y + m_scale * 10, m_scale * 40, m_scale * 50, 0, 3);
}
