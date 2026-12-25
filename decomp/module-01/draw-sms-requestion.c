#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/graphics-globals.h"
#include "../include/popup.h"
#include "../include/image.h"






extern int GetHScreenSizeX(void);
extern int GetHScreenSizeY(void);
extern void DrawUIBox24(Image24 *image, int x, int y, int width, int height, int flag);
extern void TextDraw_F(const char *text, int x, int y, int mode, int color, int scale, int flag);
extern void WINESetCursor(int x, int y, int alpha);
extern void SetTouchArea(int x, int y, int width, int height, int padding, int index);

/* DrawSMSRequestion 0x16d64, 788 bytes */
void DrawSMSRequestion(void)
{
    int width = m_scale * 160;
    int height = m_scale * 150;
    int x, y;
    x = GetHScreenSizeX() + -(width / 2);
    y = GetHScreenSizeY() + -(height / 2);
    DrawUIBox24(&I_Default24[10], x, y, width, height, 0);

    x = GetHScreenSizeX() + -(width / 2) + m_scale * 10 + RelPos.values[0];
    y = GetHScreenSizeY() + -(height / 2) + m_scale * 10 + RelPos.values[1];
    TextDraw_F(ppStr.rows[211], x, y, 1, 9, m_scale, 0);
    x = GetHScreenSizeX() + -(width / 2) + m_scale * 10 + RelPos.values[0];
    y = GetHScreenSizeY() + -(height / 2) + m_scale * 30 + RelPos.values[1];
    TextDraw_F(ppStr1.rows[211], x, y, 1, 9, m_scale, 0);
    x = GetHScreenSizeX() + -(width / 2) + m_scale * 10 + RelPos.values[0];
    y = GetHScreenSizeY() + -(height / 2) + m_scale * 50 + RelPos.values[1];
    TextDraw_F(ppStr2.rows[212], x, y, 1, 9, m_scale, 0);

    x = GetHScreenSizeX() + -(width / 2) + m_scale * 10;
    y = GetHScreenSizeY() + -(height / 2) + m_scale * 71;
    DrawUIBox24(&I_Default24[8], x, y, m_scale * 140, m_scale * 30, 0);
    x = GetHScreenSizeX() + -(width / 2) + m_scale * 20 + RelPos.values[0];
    y = GetHScreenSizeY() + -(height / 2) + m_scale * 80 + RelPos.values[1];
    TextDraw_F(ppStr.rows[213], x, y, 1, 9, m_scale, 0);
    x = GetHScreenSizeX() + -(width / 2) + m_scale * 10;
    y = GetHScreenSizeY() + -(height / 2) + m_scale * 111;
    DrawUIBox24(&I_Default24[8], x, y, m_scale * 140, m_scale * 30, 0);
    x = GetHScreenSizeX() + -(width / 2) + m_scale * 20 + RelPos.values[0];
    y = GetHScreenSizeY() + -(height / 2) + m_scale * 120 + RelPos.values[1];
    TextDraw_F(ppStr.rows[214], x, y, 1, 9, m_scale, 0);

    x = GetHScreenSizeX();
    y = GetHScreenSizeY() + -(height / 2) + m_scale * 85 + PopupState.values[0] * 40 * m_scale;
    WINESetCursor(x, y, 170);
    x = GetHScreenSizeX() + -(width / 2) + m_scale * 10;
    y = GetHScreenSizeY() + -(height / 2) + m_scale * 71;
    SetTouchArea(x, y, m_scale * 140, m_scale * 30, m_scale * 5, 0);
    x = GetHScreenSizeX() + -(width / 2) + m_scale * 10;
    y = GetHScreenSizeY() + -(height / 2) + m_scale * 111;
    SetTouchArea(x, y, m_scale * 140, m_scale * 30, m_scale * 5, 1);
}
