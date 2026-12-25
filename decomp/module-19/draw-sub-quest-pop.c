#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/quest.h"
#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"
#include "../include/popup.h"



extern int str_width(const void *input, int scale);
extern int GetHScreenSizeX(void),GetHScreenSizeY(void);
#ifndef C2R_PORT
extern int sprintf(char *,const char *,...);
extern char *strcpy(char *,const char *);
#endif
extern void ClosePopup(void),DrawUIBox24(void *,int,int,int,int,int),TextDraw_F(const char *,int,int,int,int,int,int),SetTouchArea(int,int,int,int,int,int),WINESetCursorTarget(int,int,int);
/* DrawSubQuestPop 0x7f4d4, 560 bytes */
void DrawSubQuestPop(void) {
 int scale=m_scale,height=scale*95,pad=scale*10;
 int width=str_width(Quest.records[PopupState.values[0]].name,scale)+50,x,y;
 if(width<300)width=300;
 x=GetHScreenSizeX()-width/2;y=GetHScreenSizeY()-height/2;
 DrawUIBox24(&I_Default24[10],x,y,width,height,2);
 sprintf(TEMPchar.text,"- %s -",ppStr.text+0x9cfb8);
 x=GetHScreenSizeX()+RelPos.values[0];y=GetHScreenSizeY()-height/2+5+pad+RelPos.values[1];
 TextDraw_F(TEMPchar.text,x,y,2,9,m_scale,1);
 strcpy(TEMPchar.text,Quest.records[PopupState.values[0]].name);
 x=GetHScreenSizeX()+RelPos.values[0];y=GetHScreenSizeY()-height/2+5+m_scale*20+pad+RelPos.values[1];
 TextDraw_F(TEMPchar.text,x,y,1,9,m_scale,1);
 x=GetHScreenSizeX()-m_scale*36;y=GetHScreenSizeY()+height/2-m_scale*30-pad;
 DrawUIBox24(&I_Default24[8],x,y,m_scale*73,m_scale*30,0);
 x=GetHScreenSizeX()+RelPos.values[0];y=GetHScreenSizeY()+height/2-m_scale*21-pad+RelPos.values[1];
 TextDraw_F(ppStr.text+0x320c8,x,y,1,9,m_scale,1);
 x=GetHScreenSizeX()-m_scale*36;y=GetHScreenSizeY()+height/2-m_scale*30-pad;
 SetTouchArea(x,y,m_scale*73,m_scale*30,5,0);
 x=GetHScreenSizeX();y=GetHScreenSizeY()+height/2-m_scale*10-pad;
 WINESetCursorTarget(x,y,170);
}
