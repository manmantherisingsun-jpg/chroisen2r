#include "../include/wine-drawing.h"
#include "../include/graphics-globals.h"
#include "../include/frame-buffer.h"

extern int GetHScreenSizeX(void),GetHScreenSizeY(void);

extern void DrawUIBox24alpha(void *,int,int,int,int,int,int);

/* DrawSmallBase 0x885b0, 308 bytes */
void DrawSmallBase(int kind,int height,int wide) {
    int scale=m_scale;
    height*=scale;
    int x=GetHScreenSizeX(),y=GetHScreenSizeY()-height/2;
    getOffScreen();
    int width;
    if(wide==0) { width=210*scale;x-=width>>1; }
    else { width=240*m_scale;x=GetHScreenSizeX()-(width>>1); }
    DrawUIBox24alpha(&I_Default24[10],x,y,width,height,200,2);
    if(kind==1) {
        WINE_DrawLine(x,y+12,x+239,y+12,0,255,getOffScreen());
        WINE_DrawLine(x,y+124,x+239,y+124,0,255,getOffScreen());
        WINE_FillRect(x,y+13,240,111,0xad55,255,getOffScreen());
    } else if(kind==2) {
        WINE_DrawLine(x,y+12,x+239,y+12,0xffdf,255,getOffScreen());
        WINE_DrawLine(x,y+139,x+239,y+139,0xffdf,255,getOffScreen());
        WINE_FillRect(x,y+13,240,126,0xad55,255,getOffScreen());
    }
}
