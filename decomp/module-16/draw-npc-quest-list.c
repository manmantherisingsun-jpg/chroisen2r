#include "../include/wine-drawing.h"
#include "../include/world-state.h"
#include "../include/geometry.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"
#include "../include/sub-quest.h"



extern int GetHScreenSizeX(void), GetHScreenSizeY(void), GetMenuStateVal(int), GetMenuStateDepth(void);
extern void DrawUIBox24WidthAlpha2(void *,int,int,int,int,int,int),DrawUIBox24Width(void *,int,int,int);
extern void WINESetCursorTarget(int,int,int);
extern void TextDraw(char *,int,int,int,int,int,int),SetTouchArea(int,int,int,int,int,int);
/* DrawNPCQuestList */
void DrawNPCQuestList(void) {
    int x=GetHScreenSizeX()-m_scale*120;
    int y=GetHScreenSizeY()-m_scale*123;
    int i,offset=0;
    int step,extra;
    if(NPCSubQuestcount<=6) {step=m_scale*31;extra=5;}
    else {if(NPCSubQuestcount!=7)step=m_scale*22;else step=m_scale*26;extra=0;}
    for(i=0;i<NPCSubQuestcount;i++,offset+=step) {
        DrawUIBox24WidthAlpha2(&I_MainUI24[22],x-m_scale*4,y+m_scale*52+extra+offset-1,m_scale*26,10,255,0);
        DrawUIBox24Width(&I_MainUI24[52],x+m_scale*23,y+m_scale*51+extra+offset,m_scale*220);
        if(GetMenuStateVal(2)==i && GetMenuStateDepth()==2)
            WINESetCursorTarget(x+m_scale*10,y+m_scale*66+extra+offset,170);
        int ix=x+m_scale*5;
        int iy=y+m_scale*57+extra+offset;
        ScreenImage *screen=getOffScreen();
        WINE_DrawImage24Fastest(&I_MainUI24[57],ix,iy,screen);
        TextDraw(NPCSubQuest[i].name,x+m_scale*30+RelPos.values[0],y+m_scale*56+extra+offset+RelPos.values[1],0,0xf81f,m_scale,0);
        SetTouchArea(x,y+m_scale*52+extra+offset,m_scale*240,m_scale*20,m_scale*5,i);
    }
}
