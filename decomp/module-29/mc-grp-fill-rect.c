#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/frame-buffer.h"
#ifndef C2R_PORT
extern void *memcpy(void *,const void *,unsigned);
#endif


void MC_grpFillRect(FrameBuffer *frame,int x,int y,int width,int height,GraphicContext *context) {
    int row,col;
    int red,green,blue;
    unsigned short input[2000],output[2000];
    int color=context->values[5];
    int alpha=context->values[8];
    red=(color>>16)&255;
    green=(color>>8)&255;
    blue=color&255;

    if(alpha>128)alpha++;
    int inverse=256-alpha;
    if(x<0){width+=x;x=0;}
    if(y<0){height+=y;y=0;}
    unsigned short *pixels=frame->pixels;
    unsigned bytes=width*2;
    red=(red>>3)*alpha>>8;
    green=(green>>3)*alpha>>8;
    for(row=y;row<y+height;row++) {
        unsigned short *destination=pixels+(row*context->values[3]+x);
        memcpy(input,destination,bytes);
        int i=0;
        for(col=x;col<x+width;col++) {
            int pixel=input[i];
            /* blue is scaled at its only use site, red and green before the loops */
            unsigned short blend=((blue>>3)*alpha>>8)+((inverse*(pixel&31))>>8);
            blend|=(((inverse*((unsigned short)pixel>>11))>>8)+red)<<11;
            output[i]=blend|((((inverse*((pixel>>6)&31))>>8)+green)<<6);
            i++;
        }
        memcpy(destination,output,bytes);
    }
}
