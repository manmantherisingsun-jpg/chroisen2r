#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/wine-drawing.h"
#include "../include/network-state.h"
#include "../include/geometry.h"
#include "../include/image.h"
#include "../include/frame-buffer.h"
#include "../include/text.h"
#include "../include/graphics-globals.h"

struct Point {
    int x;
    int y;
};
extern Image24 I_Default[];
extern unsigned char Blend[];

extern unsigned char NetRequestKind;

extern int GetHScreenSizeX(void);
extern int GetHScreenSizeY(void);
extern int str_width(const void *input, int scale);
extern void DrawUIBox24(Image24 *,int,int,int,int,int);
extern void TextDraw_F(const char *, int, int, int, int, int, int);
extern void WINESetCursor(int, int, int);
extern void RotatePos(int,int,int *,int *,int);

#ifndef C2R_PORT
extern void *memset(void *,int,unsigned);
extern char *strcpy(char *,const char *);
#endif
/* DrawNetWait 0x6afec, 600 bytes */
void DrawNetWait(void)
{
    int x = GetHScreenSizeX();
    int y = GetHScreenSizeY();
    int scale = m_scale;
    int height;
    int width;
    width = scale * 100;
    height = scale * 80;
    int offset = 0;
    char message[256];
    int i;
    memset(message,0,255);
    switch (NetRequestKind) {
    case 1: strcpy(message,ppStr.rows[525]); break;
    case 2: strcpy(message,ppStr.rows[524]); break;
    default: strcpy(message,ppStr.rows[525]); break;
    }
    if (str_width(message,scale) + m_scale*20 >= width) {
        width = str_width(message,m_scale) + m_scale*20;
    }
    if (str_width(message,m_scale) > 10) {
        height += m_scale*20;
        offset = m_scale*10;
    }
    DrawUIBox24(&I_Default24[10],x-width/2,y-height/2,width,height,2);
    if (str_width(message,m_scale) > 10) {
        TextDraw_F(message,x+RelPos.values[0],y+height/2-m_scale*20+RelPos.values[1],1,9,m_scale,1);
    }
    netframe++;
    for (i = 0; i < 12; i++) {
        int frame = (i+netframe)%12;
        Image24 *image;
        struct Point points[2];
        int drawX;
        int drawY;
        int imageWidth;
        int imageHeight;
        if (frame < 1) image = &I_Default[25];
        else if (frame == 1) image = &I_Default[26];
        else if (frame == 2) image = &I_Default[27];
        else image = &I_Default[28];
        points[0].x = 10;
        points[1].x = 20;
        points[0].y = 0;
        points[1].y = 0;
        /* Retail keeps both rotations although drawing uses only the second point. */
        RotatePos(0,0,&points[0].x,&points[0].y,i*30);
        RotatePos(0,0,&points[1].x,&points[1].y,i*30);
        drawX = x+points[1].x;
        imageWidth = image->width;
        drawX -= imageWidth/2;
        drawY = y+points[1].y;
        imageHeight = image->height;
        drawY -= imageHeight/2;
        drawY -= offset;
        WINE_DrawImageEffect(image,drawX,drawY,imageWidth,imageHeight,0,0,0,Blend+3072,32,6,0xf81f,getOffScreen());
    }
    WINESetCursor(0,0,0);
}
