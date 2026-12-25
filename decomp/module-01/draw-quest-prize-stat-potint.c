#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"
#ifndef C2R_PORT
_Static_assert(sizeof(int) == 4 && sizeof(long) == 4 && sizeof(void *) == 4, "ARM32 matching widths");
#endif
/* Quest reward panels (0x1bb1c/0x1bcc4), called by the reward menu renderer. */

extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern void DrawUIBox24(void *, int, int, int, int, int);
extern void TextDrawBold(void *, int, int, int, int, int);
extern void DrawSelectBox(int x, int y, int width, int height, signed char border, unsigned char shade, unsigned char alpha);
extern void WINESetCursorTarget(int, int, int);
extern void TextDraw_F(void *, int, int, int, int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);
/* DrawQuestPrizeStatPotint 0x1bb1c, 372 bytes */
void DrawQuestPrizeStatPotint(void) {
    int height = m_scale * 90;
    int x= GetHScreenSizeX() - m_scale * 110;
    int y= GetHScreenSizeY() - (height >> 1);
    DrawUIBox24(&I_Default24[10], x, y, m_scale * 220, height, 0);
    TextDrawBold(ppStr.bytes + 0x3efd0, x + RelPos.values[0] + m_scale * 110, RelPos.values[1] + y + m_scale * 15, 65535, m_scale, 1);
    y += height;
    DrawSelectBox(x + m_scale * 110 - m_scale * 35, y - m_scale * 45, m_scale * 70, m_scale * 30, 0, 32, 255);
    WINESetCursorTarget(x + m_scale * 110, y - m_scale * 30, 170);
    TextDraw_F(ppStr.bytes + 0x320c8, x + m_scale * 110 + RelPos.values[0], y - m_scale * 36 + RelPos.values[1], 1, 9, m_scale, 1);
    SetTouchArea(x + m_scale * 110 - m_scale * 35, y - m_scale * 45, m_scale * 70, m_scale * 30, m_scale * 3, 0);
}
