#include "../include/wine-drawing.h"
#include "../include/item-banks.h"
#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/graphics-globals.h"
#include "../include/popup.h"


extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern void DrawSmallBase(int,int,int), DrawUIBox24Width(void *,int,int,int), TextDrawBold(char *,int,int,int,int,int), WINESetCursorTarget(int,int,int), SetTouchArea(int,int,int,int,int,int), DrawItemDescript(void *,int,int,int,int);
/* DrawUpgradeItem2 0x4fea0, 592 bytes */
void DrawUpgradeItem2(void) {
 int x=GetHScreenSizeX(),y=GetHScreenSizeY();
 int offset=m_scale*-115,width=m_scale*230,scale;
 int left,inner,innerwidth,fillY;
 y+=offset;
 DrawSmallBase(0,220,1);
 scale=m_scale;
 DrawUIBox24Width(&I_Default24[67],x+scale*-70,y+scale*20,scale*142);
 TextDrawBold(ppStr.text+0x64578,x+RelPos.values[0],y+m_scale*33+RelPos.values[1],0x6152,m_scale,1);
 WINESetCursorTarget(x,y+m_scale*89+m_scale*75*PopupState.values[0],170);
 left=x+offset;scale=m_scale;
 WINE_DrawRectFix(left,y+scale*58,width,scale*70,0xce59,128,getOffScreen());
 scale=m_scale;inner=left+1;fillY=y+scale*59;innerwidth=width-2;
 WINE_FillRect(inner,fillY,innerwidth,scale*68,0,70,getOffScreen());
 SetTouchArea(inner,y+m_scale*59,innerwidth,m_scale*68,0,0);
 DrawItemDescript(&SelectItem.records[0],x+m_scale*-113,y+m_scale*47,1,0);
 scale=m_scale;y+=scale*74;
 WINE_DrawRectFix(left,y+scale*58,width,scale*70,0xce59,128,getOffScreen());
 scale=m_scale;
 WINE_FillRect(inner,y+scale*59,innerwidth,scale*68,0,70,getOffScreen());
 SetTouchArea(inner,y+m_scale*59,innerwidth,m_scale*68,0,1);
 DrawItemDescript(&SelectItem.records[1],x+m_scale*-113,y+m_scale*47,1,0);
 TextDrawBold(ppStr.text+0x64960,x+RelPos.values[0],y+RelPos.values[1]+m_scale*130,65535,m_scale,1);
}
