#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/frame-buffer.h"
#include "../include/geometry.h"
extern int GetScreenSizeX(void),GetScreenSizeY(void);
#ifndef C2R_PORT
extern void *memcpy(void *,const void *,unsigned),*memset(void *,int,unsigned);
#endif
/* FillRectShiftWhite 0x1570c, 440 bytes: FillRectShift's row loop with left-shifted
 * high terms; the clamps use the sign-mask form. */
void FillRectShiftWhite(int x,int y,int width,int height,unsigned char alpha) {
    unsigned short input[2000],output[2000];
    unsigned short *pixels;
    int row,col,index;
    alpha=(unsigned char)(256-alpha)>>4;
    x-=RelPos.values[0];y-=RelPos.values[1];
    if(x>GetScreenSizeX())x=GetScreenSizeX();else x&=~x>>31;
    if(y>GetScreenSizeY())y=GetScreenSizeY();else y&=~y>>31;
    if(width>GetScreenSizeX()-x)width=GetScreenSizeX()-x;else width&=~width>>31;
    if(height>GetScreenSizeY()-y)height=GetScreenSizeY()-y;else height&=~height>>31;
    pixels=offScreenBuffer.buffer->pixels;
    for(row=y;row<y+height;row++) {
        memcpy(input,pixels+row*GetScreenSizeX()+x,width*2);
        memset(output,0,4000);
        index=0;
        for(col=x;col<x+width;col++) {
            if((alpha>>3)&1)output[index]+=(input[index]<<1)&0x7bef;
            if((alpha>>2)&1)output[index]+=(input[index]<<2)&0x39e7;
            if((alpha>>1)&1)output[index]+=(input[index]>>3)&0x18e3;
            if(alpha&1)output[index]+=(input[index]>>4)&0x0861;
            index++;
        }
        memcpy(pixels+row*GetScreenSizeX()+x,output,width*2);
    }
}
