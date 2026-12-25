#include "../include/wine-drawing.h"
#include "../include/graphics-globals.h"


extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern void DrawUIBox24alpha(void *,int,int,int,int,int,int);
void DrawMainBase(int kind) {
    int scale=m_scale;
    int x=GetHScreenSizeX()+m_scale*-131;
    int y=GetHScreenSizeY();
    int oldScale=m_scale;
    y-=oldScale*120;
    getOffScreen();
    Image24 *image=I_Default24;
    if(kind==5) {
        x=GetHScreenSizeX()+m_scale*-130;
        y=GetHScreenSizeY()+m_scale*-130;
    }
    if(kind==5 || (kind>=10 && (kind-=10)==5)) {
        DrawUIBox24alpha(image+10,x,y,m_scale*260,m_scale*260,225,0);
        return;
    }
    image+=10;
    DrawUIBox24alpha(image,x,y,m_scale*260,m_scale*240,225,0);
    if(kind==1) {
        int s=m_scale;
        DrawUIBox24alpha(image,x+s*6,y+s*35,s*248,s*103,130,2);
    } else if(kind==2) {
        int height=oldScale*240;
        int s;
        ScreenImage *screen;
        int yy;
        s=m_scale;
        screen=getOffScreen();
        WINE_FillRect(x,y+s*10+3,s*240,s*130-4,0xad55,255,screen);
        s=m_scale;
        WINE_FillRect(x,y+s*140,height,height-(scale*10<<1)-s*130,0xffff,128,getOffScreen());
        s=m_scale;
        WINE_DrawLine(x,y+s*10+2,x+s*239,y+s*10+2,0xffdf,255,getOffScreen());
        s=m_scale;
        yy=y+s*140-1;
        screen=getOffScreen();
        WINE_DrawLine(x,yy,x+s*240-1,yy,0xffdf,255,screen);
    }
}
