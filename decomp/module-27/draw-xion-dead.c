#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/menu-state.h"
#include "../include/event-state.h"
#include "../include/primitive.h"
#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/entity.h"
#include "../include/player.h"
#include "../include/graphics-globals.h"
#include "../include/default-images.h"

extern int CallEffectSet();
extern void CallPopup(int kind, int first, int second);
extern void CheckTitleName(unsigned kind, unsigned variant, int amount);
extern int ClosePopup();
extern int DrawUIBox24Width();
extern int DrawUIBox24WidthAlpha2();
extern int DrawUIBox24alpha();
extern int GetHScreenSizeX();
extern int GetHScreenSizeY();
extern int GetUnityAds2Point();
extern int SetAIState();
extern void SetAniDigit(int number, int x, int y, int kind, int flag);
extern void SetMenuStateVal(int, int);
extern int SetTouchArea();
extern int TextDraw_F();
extern void TrashItemKind(unsigned kind, unsigned index, int count);
extern int WINESetCursorTarget();
#ifndef C2R_PORT
extern char *strcpy(char *, const char *);
#endif

void DrawXionDead(void)

{
  TempTextStorage labels[4];
  int x;
  int y;
  int i;
  int dy;
  int off;

  dy = m_scale * 0x25;
  x = GetHScreenSizeX() - m_scale * 0x78;
  y = GetHScreenSizeY() - m_scale * 0x5f;
  strcpy(labels[0].text,ppStr3.rows[668]);
  strcpy(labels[1].text,ppStr.rows[668]);
  strcpy(labels[2].text,ppStr1.rows[668]);
  strcpy(labels[3].text,ppStr2.rows[668]);
  DrawUIBox24alpha((intptr_t)&I_Default24[10],x + m_scale * 0x14,y,m_scale * 200,m_scale * 0xc6,
                   200,2);
  for (i = 0,off = 0; i < 4; i++,off = off + dy) {
    DrawUIBox24Width((intptr_t)&I_Default24[9],x + m_scale * 0x18,
                     y + m_scale * 0x2f + off,m_scale * 0xc0);
    if (Xion.record.deathSelection == i) {
      TextDraw_F(labels[i].text,x + m_scale * 0x78 + RelPos.values[0],
                 y + m_scale * 0x3b + off + RelPos.values[1],2,10,m_scale,1);
      WINESetCursorTarget(x + m_scale * 0x78,y + m_scale * 0x45 + off,0xaa);
    }
    else {
      TextDraw_F(labels[i].text,x + m_scale * 0x78 + RelPos.values[0],
                 y + m_scale * 0x3b + off + RelPos.values[1],1,10,m_scale,1);
    }
    SetTouchArea(x + m_scale * 0x1e,y + m_scale * 0x35 + off,m_scale * 0xb6,
                 I_Default24[9].height,m_scale * 3,i);
  }
  DrawUIBox24WidthAlpha2((intptr_t)&I_Default24[72],x + m_scale * 0x18,y + m_scale * 4,
                         m_scale * 0xc0,0x19,0xff,0);
  x = RelPos.values[0];
  TextDraw_F(ppStr.rows[669],x + GetHScreenSizeX(),
             y + RelPos.values[1] + m_scale * 0xf,9,0xb,m_scale,1);
  if (nAdColony2Flag == 1) {
    nAdColony2RtVal = GetUnityAds2Point();
    if (nAdColony2RtVal > 0) {
      ClosePopup();
      SetAIState(0,0);
      SetMenuStateVal(2,0);
      gEntity.entities[0].health = gEntity.entities[0].maximumHealth;
      Xion.record.mana = Xion.record.maxMana;
      CallEffectSet(0x51,(int)gEntity.entities[0].x,(int)gEntity.entities[0].y,0,1);
      SetAniDigit(gEntity.entities[0].health,(int)gEntity.entities[0].x,
                  (int)gEntity.entities[0].y - (int)gEntity.entities[0].height,0,3);
      gEntity.entities[0].hitCooldown = 100;
      CheckTitleName(11,-1,1);
      TrashItemKind(0x21,0xbf,1);
      nEventVal = 0x15;
      nEventVal_D = 0;
      nEventFlag = 1;
      nAdColony2Flag = 2;
      CallPopup(0x5e,0,0);
    }
  }
  return;

}
