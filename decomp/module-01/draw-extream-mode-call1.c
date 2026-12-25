#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"

extern int GetHScreenSizeX(void);
extern int GetHScreenSizeY(void);
extern void DrawUIBox24(Image24 *, int, int, int, int, int);
extern void TextDrawBold(const char *, int, int, int, int, int);
extern void TextDraw_F(const char *, int, int, int, int, int, int);
extern void DrawSelectBox(int x, int y, int width, int height, signed char border, unsigned char shade, unsigned char alpha);
extern void WINESetCursorTarget(int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);

void DrawExtreamModeCall1(void)
{
  unsigned color;
  int screenX;
  int panelY;
  int scale;
  int panelHeight;
  int lineHeight;
  int *nudge;

  panelHeight = m_scale * 0xb4;
  screenX = GetHScreenSizeX();
  screenX = screenX + m_scale * -0x6e;
  panelY = GetHScreenSizeY();
  panelY = panelY - (panelHeight >> 1);
  scale = m_scale;
  lineHeight = scale * 17;
  nudge = RelPos.values;
  DrawUIBox24(&I_Default24[10], screenX, panelY, scale * 0xdc, panelHeight, 0);
  color = 65535;
  TextDrawBold(ppStr.rows[270], screenX + nudge[0] + m_scale * 0x6e,
               panelY + nudge[1] + m_scale * 10, 65535, m_scale, 1);
  scale = m_scale;
  TextDraw_F(ppStr.rows[271], screenX + nudge[0] + scale * 10,
             panelY + nudge[1] + scale * 0x23, color, 63519, scale, 0);
  scale = m_scale;
  TextDraw_F(ppStr.rows[272], screenX + nudge[0] + scale * 10,
             panelY + nudge[1] + scale * 0x23 + lineHeight, color, 63519, scale, 0);
  scale = m_scale;
  TextDraw_F(ppStr.rows[273], screenX + nudge[0] + scale * 10,
             panelY + nudge[1] + scale * 0x23 + lineHeight * 2, color, 63519, scale, 0);
  scale = m_scale;
  TextDraw_F(ppStr.rows[274], screenX + nudge[0] + scale * 10,
             panelY + nudge[1] + scale * 0x23 + lineHeight * 3, color, 63519, scale, 0);
  scale = m_scale;
  TextDraw_F(ppStr.rows[275], screenX + nudge[0] + scale * 10,
             panelY + nudge[1] + scale * 0x23 + lineHeight * 4, color, 63519, scale, 0);
  scale = m_scale;
  panelY = panelY + panelHeight;
  DrawSelectBox(screenX + scale * 0x6e + scale * -0x23, panelY + scale * -0x2d, scale * 0x46, scale * 0x1e, 0, 0x20, 0xff);
  WINESetCursorTarget(screenX + m_scale * 0x6e, panelY + m_scale * -0x1e, 0xaa);
  scale = m_scale;
  TextDraw_F(ppStr.rows[205], screenX + scale * 0x6e + nudge[0], panelY + scale * -0x24 + nudge[1],
             1, 9, scale, 1);
  scale = m_scale;
  SetTouchArea((screenX + scale * 0x6e) + scale * -0x23, panelY + scale * -0x2d, scale * 0x46, scale * scale * 0x1e, 3, 0);
  return;
}
