#include "../include/wine-drawing.h"
#include "../include/graphics-globals.h"



/* DrawRotateRect 0x1ccb4, 460 bytes */
void DrawRotateRect(int frame,int total,int x,int y,ScreenImage *screen) {
    int size=m_scale;
    if(total<=0 || frame==0) return;
    int val=60-(frame%total)*60/total;
    if(val==0) return;
    size*=10;
    int part=val%15;
    if(val<15) {
        WINE_DrawImage24(&I_Default24[42],x,y,size,size,0,0,2,32,screen);
        WINE_DrawImage24(&I_Default24[42],x,y+size,size,size,0,0,1,32,screen);
        WINE_DrawImage24(&I_Default24[42],x+size,y+size,size,size,0,0,0,32,screen);
        WINE_DrawImage24(&I_Default24[42],x+size,y,size,size,part*size,0,3,32,screen);
    } else if(val<30) {
        WINE_DrawImage24(&I_Default24[42],x,y,size,size,0,0,2,32,screen);
        WINE_DrawImage24(&I_Default24[42],x,y+size,size,size,0,0,1,32,screen);
        WINE_DrawImage24(&I_Default24[42],x+size,y+size,size,size,part*size,0,0,32,screen);
    } else if(val<45) {
        WINE_DrawImage24(&I_Default24[42],x,y,size,size,0,0,2,32,screen);
        WINE_DrawImage24(&I_Default24[42],x,y+size,size,size,part*size,0,1,32,screen);
    } else if(val<60) {
        WINE_DrawImage24(&I_Default24[42],x,y,size,size,part*size,0,2,32,screen);
    }
}
