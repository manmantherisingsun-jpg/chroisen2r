#include "../include/default-images.h"
#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/graphics-globals.h"

extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern void DrawUIBox24(Image24 *, int, int, int, int, int);
extern void DrawUIBox24WidthAlpha2(Image24 *, int, int, int, int, int, int);
extern void TextDraw_F(const char *, int, int, int, int, int, int);
extern void DrawSelectBox(int x, int y, int width, int height, signed char border, unsigned char shade, unsigned char alpha);
extern void DrawDescript(int, int);
extern void SetTouchArea(int, int, int, int, int, int), WINESetCursor(int, int, int);

/* DrawDungeonDescript 0x2cbe4, 372 bytes */
void DrawDungeonDescript(void)
{
    int size = m_scale * 240;
    int offset = size / -2;
    int x = GetHScreenSizeX() + offset;
    int y = GetHScreenSizeY() + offset;

    DrawUIBox24(&I_Default24[10], x, y, size, size, 0);
    int margin = m_scale * 4;
    DrawUIBox24WidthAlpha2(&I_Default24[72], x + margin, y + margin,
                          m_scale * 232, 25, 255, 0);
    int relativeX = RelPos.values[0];
    int centerX = GetHScreenSizeX();
    TextDraw_F(ppStr.text + 0x4d260, relativeX + centerX,
               y + RelPos.values[1] + m_scale * 14, 9, 11, m_scale, 1);
    DrawDescript(1, 2);
    int scale = m_scale;
    DrawSelectBox(x + scale * 65, y + scale * 198, scale * 90, scale * 35, 0, 32, 255);
    scale = m_scale;
    TextDraw_F(ppStr.text + 0x320c8, x + scale * 110 + RelPos.values[0],
               y + scale * 209 + RelPos.values[1], 1, 10, scale, 1);
    scale = m_scale;
    SetTouchArea(x + scale * 65, y + scale * 198, scale * 90, scale * 35, 0, 0);
    WINESetCursor(x + m_scale * 110, y + m_scale * 218, 170);
}
