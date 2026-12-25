#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/wine-drawing.h"
#include "../include/geometry.h"
extern int GetScreenSizeX(void),GetScreenSizeY(void);

#ifndef C2R_PORT
extern void *memcpy(void *,const void *,unsigned),*memset(void *,int,unsigned);
#endif
/* FillRectShift 0x15538, 424 bytes */
void FillRectShift(int x,int y,int width,int height,int alpha) {
    unsigned short input[2000],output[2000];
    unsigned short *pixels;
    int row,col,index;
    if(alpha>255)alpha=255;
    alpha=(256-alpha)>>4;
    if(alpha==16)return;
    x-=RelPos.values[0];y-=RelPos.values[1];
    if(x>GetScreenSizeX())x=GetScreenSizeX();else if(x<0)x=0;
    if(y>GetScreenSizeY())y=GetScreenSizeY();else if(y<0)y=0;
    if(width>GetScreenSizeX()-x)width=GetScreenSizeX()-x;else if(width<0)width=0;
    if(height>GetScreenSizeY()-y)height=GetScreenSizeY()-y;else if(height<0)height=0;
    pixels=getOffScreen()->pixels;
    for(row=y;row<y+height;row++) {
        memcpy(input,pixels+row*GetScreenSizeX()+x,width*2);
        memset(output,0,4000);
        index=0;
        for(col=x;col<x+width;col++) {
            if(alpha&8)output[index]+=(input[index]>>1)&0x7bef;
            if(alpha&4)output[index]+=(input[index]>>2)&0x39e7;
            if(alpha&2)output[index]+=(input[index]>>3)&0x18e3;
            if(alpha&1)output[index]+=(input[index]>>4)&0x0861;
            index++;
        }
        memcpy(pixels+row*GetScreenSizeX()+x,output,width*2);
    }
}
