#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/primitive.h"
#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/graphics-globals.h"
#include "../include/popup.h"
#include "../include/default-images.h"

/* DrawAlzzaPopup 0x240d0, 776 bytes */
extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
#ifndef C2R_PORT
extern char *strcpy(char *, const char *);
#endif
extern void DrawUIBox24(Image24 *, int, int, int, int, int);
extern void DrawSelectBox(int x, int y, int width, int height, signed char border, unsigned char shade, unsigned char alpha);
extern void TextDraw_F(const char *, int, int, int, int, int, int);
extern void WINESetCursorTarget(int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);

void DrawAlzzaPopup(void)
{
  int i;
  int boxHeight;
  int x;
  int y;
  int lineStep;
  char *str1;
  char *str2;
  char *str3;
  int *rel;
  int *popup;
  char text[3][TEXT_ROW_LENGTH];

  boxHeight = m_scale * 0xdc;
  x = GetHScreenSizeX() - m_scale * 100;
  y = GetHScreenSizeY() - (boxHeight >> 1);
  lineStep = m_scale * 0x11;
  strcpy(text[0],ppStr.rows[281]);
  strcpy(text[1],ppStr1.rows[281]);
  strcpy(text[2],ppStr2.rows[281]);
  DrawUIBox24(&I_Default24[10],x,y,m_scale * 200,boxHeight,0);
  rel = RelPos.values;
  TextDraw_F(ppStr.rows[282],x + rel[0] + m_scale * 10,
             y + rel[1] + m_scale * 0xf,0xffff,0xf81f,m_scale,0);
  str2 = ppStr1.rows[282];
  TextDraw_F(str2,x + rel[0] + m_scale * 10,
             y + rel[1] + m_scale * 0xf + lineStep,0xffff,0xf81f,m_scale,0);
  str3 = ppStr.rows[283];
  TextDraw_F(str3,x + rel[0] + m_scale * 10,
             y + rel[1] + m_scale * 0xf + lineStep * 2,0xffff,0xf81f,m_scale,0);
  str1 = ppStr1.rows[283];
  TextDraw_F(str1,x + rel[0] + m_scale * 10,
             y + rel[1] + m_scale * 0xf + lineStep * 3,0xffff,0xf81f,m_scale,0);
  i = 0;
  popup = PopupState.values;
  do {
    if (*popup == i) {
      lineStep = i * 0x28;
      DrawSelectBox(x + m_scale * 0xe,y + m_scale * 0x5f + i * 0x28 * m_scale,m_scale * 0xab,
                    m_scale * 0x1e,0,0x20,0xff);
      WINESetCursorTarget(x + m_scale * 0x1b,y + m_scale * 0x6e + m_scale * lineStep,0xaa);
    }
    else {
      DrawUIBox24(&I_Default24[8],x + m_scale * 0xc,y + m_scale * 0x5f + 0x28 * i * m_scale,
                  m_scale * 0xaf,m_scale * 0x1e,0);
    }
    lineStep = i * 0x28;
    SetTouchArea(x + m_scale * 0xc,y + m_scale * 0x5f + lineStep * m_scale,m_scale * 0xaf,
                 m_scale * 0x1e,5,i);
    TextDraw_F(text[i],x + m_scale * 0x19 + rel[0],
               y + m_scale * 0x68 + m_scale * lineStep + rel[1],1,10,m_scale,0);
    i = i + 1;
  } while (i != 3);
  return;
}
