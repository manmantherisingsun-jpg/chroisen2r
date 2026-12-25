#include "../include/wine-drawing.h"
#include "../include/dungeon.h"
#include "../include/primitive.h"
#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/graphics-globals.h"
#include "../include/popup.h"
#include "../include/image.h"
#include "../include/default-images.h"

/* I_Dungeon24 bound from the retail .dynsym size (160 / 16). A complete array type keeps the
   MEM_EXPR of element loads, so the scheduler can separate them from spill slots; I_Default24's
   bound comes from default-images.h. */
extern Image24 I_Dungeon24[10];

extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern void DrawDigit24(Image24 *, int, int, int, int, int, int, int);
extern void DrawUIBox24(Image24 *, int, int, int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);
extern void TextDrawBold(char *, int, int, int, int, int);
extern void WINESetCursor(int, int, int);


/* DrawDungeonInfo -- : dungeon result popup with the kill counters. */
void DrawDungeonInfo(void)

{
  int width;
  int height;
  int x;
  int y;
  int digits;
  int digitShift;
  int value; /* kill total, divided down to count its digits */

  width = m_scale * 0xa0;
  height = m_scale * 0x96;
  x = GetHScreenSizeX() - (width >> 1);
  y = GetHScreenSizeY() - (height >> 1);
  DrawUIBox24(&I_Default24[10],x,y,width,height,0);
  WINE_DrawImage24(&I_Dungeon24[8],x + m_scale * 0x17,y + m_scale * 0xc,I_Dungeon24[8].width,
                   I_Dungeon24[8].height / 4,0,0,0,0x20,getOffScreen());
  WINE_DrawImage24(&I_Dungeon24[8],x + m_scale * 0x61,y + m_scale * 0xc,I_Dungeon24[8].width,
                   I_Dungeon24[8].height / 4,0,I_Dungeon24[8].height / 2,0,0x20,getOffScreen());
  DrawUIBox24(&I_Default24[44],x + m_scale * 0xf,y + m_scale * 0x1e,m_scale * 0x82,
              m_scale * 0x46,0);
  TextDrawBold(ppStr.rows[306],x + m_scale * 0x1c + RelPos.values[0],
               y + m_scale * 0x25 + RelPos.values[1],0xffff,m_scale,0);
  TextDrawBold(ppStr.rows[307],x + m_scale * 0x1c + RelPos.values[0],
               y + m_scale * 0x34 + RelPos.values[1],0xffff,m_scale,0);
  TextDrawBold(ppStr.rows[308],x + m_scale * 0x1c + RelPos.values[0],
               y + m_scale * 0x43 + RelPos.values[1],0xffff,m_scale,0);
  TextDrawBold(ppStr.rows[309],x + m_scale * 0x1c + RelPos.values[0],
               y + m_scale * 0x52 + RelPos.values[1],0xffff,m_scale,0);
  DrawDigit24(&I_Default24[63],x + m_scale * 0x87,y + m_scale * 0x25,
              MyDungeon.kind12Total,m_scale << 3,0xd,0,2);
  DrawDigit24(&I_Default24[63],x + m_scale * 0x87,y + m_scale * 0x34,
              MyDungeon.kind3Total,m_scale << 3,0xd,0,2);
  DrawDigit24(&I_Default24[63],x + m_scale * 0x87,y + m_scale * 0x43,
              MyDungeon.kind5Total,m_scale << 3,0xd,0,2);
  DrawDigit24(&I_Default24[63],x + m_scale * 0x87,y + m_scale * 0x52,
              MyDungeon.bossTotal,m_scale << 3,0xd,0,2);
  value = MyDungeon.kind12Total;
  digits = 0;
  while (value != 0) {
    value = value / 10;
    digits = digits + 1;
  }
  digitShift = digits * -8;
  WINE_DrawImage24(&I_Default24[63],x + m_scale * 0x81 + digitShift * m_scale,y + m_scale * 0x25,
                   I_Default24[63].width / 0xd,I_Default24[63].height,
                   (I_Default24[63].width * 0xb) / 0xd,0,0,0x20,getOffScreen());
  WINE_DrawImage24(&I_Default24[63],x + m_scale * 0x81 + digitShift * m_scale,y + m_scale * 0x34,
                   I_Default24[63].width / 0xd,I_Default24[63].height,
                   (I_Default24[63].width * 0xb) / 0xd,0,0,0x20,getOffScreen());
  WINE_DrawImage24(&I_Default24[63],x + m_scale * 0x81 + digitShift * m_scale,y + m_scale * 0x43,
                   I_Default24[63].width / 0xd,I_Default24[63].height,
                   (I_Default24[63].width * 0xb) / 0xd,0,0,0x20,getOffScreen());
  WINE_DrawImage24(&I_Default24[63],x + m_scale * 0x81 + digitShift * m_scale,y + m_scale * 0x52,
                   I_Default24[63].width / 0xd,I_Default24[63].height,
                   (I_Default24[63].width * 0xb) / 0xd,0,0,0x20,getOffScreen());
  if (PopupState.values[0] == 2) {
    WINESetCursor(x + m_scale * 0x9e,y + m_scale * 3,0xaa);
  }
  else {
    WINESetCursor(x + m_scale * 0x2d + m_scale * 0x46 * PopupState.values[0],y + m_scale * 0x7b,0xaa);
  }
  DrawDigit24(&I_Default24[63],x + m_scale * 0x82 + digitShift * m_scale,y + m_scale * 0x25,
              MyDungeon.kind12Dead,m_scale << 3,0xd,0,2);
  DrawDigit24(&I_Default24[63],x + m_scale * 0x82 + digitShift * m_scale,y + m_scale * 0x34,
              MyDungeon.kind3Dead,m_scale << 3,0xd,0,2);
  DrawDigit24(&I_Default24[63],x + m_scale * 0x82 + digitShift * m_scale,y + m_scale * 0x43,
              MyDungeon.kind5Dead,m_scale << 3,0xd,0,2);
  DrawDigit24(&I_Default24[63],x + m_scale * 0x82 + digitShift * m_scale,y + m_scale * 0x52,
              MyDungeon.bossesDead,m_scale << 3,0xd,0,2);
  DrawUIBox24(&I_Default24[44],x + m_scale * 0xf,y + m_scale * 0x6e,m_scale * 0x3c,
              m_scale * 0x1e,0);
  DrawUIBox24(&I_Default24[44],x + m_scale * 0x55,y + m_scale * 0x6e,m_scale * 0x3c,
              m_scale * 0x1e,0);
  TextDrawBold(ppStr.rows[310],x + m_scale * 0x2d + RelPos.values[0],
               y + m_scale * 0x77 + RelPos.values[1],0xffff,m_scale,1);
  TextDrawBold(ppStr.rows[311],x + m_scale * 0x73 + RelPos.values[0],
               y + m_scale * 0x77 + RelPos.values[1],0xffff,m_scale,1);
  SetTouchArea(x + m_scale * 0xf,y + m_scale * 0x6e,m_scale * 0x3c,m_scale * 0x1e,0,0);
  SetTouchArea(x + m_scale * 0x55,y + m_scale * 0x6e,m_scale * 0x3c,m_scale * 0x1e,0,1);
}
