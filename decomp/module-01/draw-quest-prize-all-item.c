#include "../include/wine-drawing.h"
#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/graphics-globals.h"
#include "../include/popup.h"
#include "../include/image.h"
#include "../include/frame-buffer.h"

extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern void DrawUIBox24(Image24 *, int, int, int, int, int);
extern void TextDraw_F(char *, int, int, int, int, int, int);

extern void WINESetCursorTarget(int, int, int);
extern void DrawItemIcon(Image24 *, int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);

/* DrawQuestPrizeAllItem: the quest-reward popup listing every prize item, with an OK button below. */
void DrawQuestPrizeAllItem(void) {
    int height = m_scale * 120;
    int x = GetHScreenSizeX() - m_scale * 115;
    int y = GetHScreenSizeY() - height / 2;
    int count = PopupState.values[1];
    int offset;
    int i;

    DrawUIBox24(&I_Default24[10], x, y, m_scale * 230, height, 0);
    TextDraw_F(ppStr.text + 257000, x + RelPos.values[0] + m_scale * 115, y + RelPos.values[1] + m_scale * 10, 1, 9,
               m_scale, 1);
    offset = (1 - count) * 25;
    for (i = 0; i < count; i++) {
        WINE_DrawImage24Fastest(&I_Default24[39],
                                x + m_scale * 115 - I_Default24[39].width / 2 + i * 50 * m_scale + offset * m_scale,
                                y + m_scale * 34, getOffScreen());
        if (PopupState.values[0] == i)
            WINESetCursorTarget(x + m_scale * 115 + i * 50 * m_scale + offset * m_scale, y + m_scale * 52, 170);
        DrawItemIcon(&I_SelectedIcon[i], x + m_scale * 106 + i * 50 * m_scale + offset * m_scale, y + m_scale * 43,
                     0);
    }
    DrawUIBox24(&I_Default24[8], GetHScreenSizeX() - m_scale * 36,
                GetHScreenSizeY() + height / 2 + m_scale * -30 + m_scale * -5, m_scale * 73, m_scale * 30, 0);
    TextDraw_F(ppStr.text + 205000, GetHScreenSizeX() + RelPos.values[0],
               GetHScreenSizeY() + height / 2 + m_scale * -21 + m_scale * -5 + RelPos.values[1], 1, 9, m_scale, 1);
    SetTouchArea(GetHScreenSizeX() - m_scale * 36, GetHScreenSizeY() + height / 2 + m_scale * -30 + m_scale * -5,
                 m_scale * 73, m_scale * 30, 5, 0);
    WINESetCursorTarget(GetHScreenSizeX(), GetHScreenSizeY() + height / 2 + m_scale * -15 + m_scale * -5, 170);
}
