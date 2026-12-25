#include "../include/wine-drawing.h"
#include "../include/image.h"
#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/player.h"
#include "../include/popup.h"
#include "../include/frame-buffer.h"
extern int m_scale;
extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern void DrawUIBox24(), DrawUIBox24Width(), DrawUIBox24WidthAlpha();
extern void DrawJobName(), DrawSkillDescrib(), DrawItemIcon();
extern void TextDraw(), TextDrawBold(), TextDraw_F(), SetTouchArea();
extern void WINESetCursor(), WINESetCursorTarget();

extern void DrawSelectBox(int x, int y, int width, int height, signed char border, unsigned char shade, unsigned char alpha);
/* DrawREBIRTH -- rebirth explanation and confirmation. */
void DrawREBIRTH(void)
{
    int height = m_scale * 230;
    int x = GetHScreenSizeX() + m_scale * -110;
    int y = GetHScreenSizeY() - height / 2;
    int scale;
    int lineHeight = m_scale * 17;
    DrawUIBox24(&I_Default24[10],x,y,m_scale * 220,height,0);
    TextDrawBold(
        ppStr.rows[260], x + RelPos.values[0] + m_scale * 110, y + RelPos.values[1] + m_scale * 10, 65535,
        m_scale, 1);
    TextDraw_F(
        ppStr.rows[261], x + RelPos.values[0] + m_scale * 10, y + RelPos.values[1] + m_scale * 40, 65535,
        63519, m_scale, 0);
    TextDraw_F(
        ppStr.rows[262], x + RelPos.values[0] + m_scale * 10,
        y + RelPos.values[1] + m_scale * 40 + lineHeight, 65535, 63519, m_scale, 0);
    TextDraw_F(
        ppStr.rows[263], x + RelPos.values[0] + m_scale * 10,
        y + RelPos.values[1] + m_scale * 40 + lineHeight * 2, 65535, 63519, m_scale, 0);
    TextDraw_F(
        ppStr.rows[264], x + RelPos.values[0] + m_scale * 10,
        y + RelPos.values[1] + m_scale * 40 + lineHeight * 3, 65535, 63519, m_scale, 0);
    TextDraw_F(
        ppStr.rows[265], x + RelPos.values[0] + m_scale * 10,
        y + RelPos.values[1] + m_scale * 40 + lineHeight * 4, 65535, 63519, m_scale, 0);
    TextDraw_F(
        ppStr.rows[266], x + RelPos.values[0] + m_scale * 10,
        y + RelPos.values[1] + m_scale * 40 + lineHeight * 5, 65535, 63519, m_scale, 0);
    TextDraw_F(
        ppStr.rows[267], x + RelPos.values[0] + m_scale * 10,
        y + RelPos.values[1] + m_scale * 40 + lineHeight * 6, 65535, 63519, m_scale, 0);
    TextDraw_F(
        ppStr.rows[269], x + RelPos.values[0] + m_scale * 10,
        y + RelPos.values[1] + m_scale * 40 + lineHeight * 7, 65535, 63519, m_scale, 0);
    scale = m_scale;
    y += height;
    DrawSelectBox(x + scale * 110 + scale * -35,y + scale * -45,scale * 70,scale * 30,0,32,255);
    WINESetCursorTarget(x + m_scale * 110,y + m_scale * -30,170);
    TextDraw_F(
        ppStr.rows[205], x + m_scale * 110 + RelPos.values[0], y + m_scale * -36 + RelPos.values[1], 1, 9,
        m_scale, 1);
    /* The retail hit area multiplies by scale twice. */
    SetTouchArea(x + m_scale * 110 + m_scale * -35,y + m_scale * -45,m_scale * 70,m_scale * m_scale * 30,3,0);
}
