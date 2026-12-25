#ifdef C2R_PORT
#include <stdio.h>
#endif

#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"




extern void DrawUIBox24(struct Image24 *,int,int,int,int,int), SetTouchArea(int,int,int,int,int,int);
extern void TextDraw_F(const char *,int,int,int,int,int,int);
#ifndef C2R_PORT
extern int sprintf(char *,const char *,...);
#endif
/* DrawDigitPad */
void DrawDigitPad(int x,int y,int mode) {
    char buffer[256];
    int scale=m_scale;
    int width=scale*50,height=scale*25;
    int cellWidth=width+scale*5,cellHeight=height+scale*2;
    int row,column;
    SetTouchArea(x+cellWidth-scale*2,y+cellHeight*3-scale*2,cellWidth,cellHeight,0,0);
    for(row=0;row<4;row++) {
        for(column=0;column<3;column++) {
            DrawUIBox24(&I_Default24[8],x+column*cellWidth,y+row*cellHeight,width,height,2);
            if(row!=3) {
                int number=row*3+column+1;
                sprintf(buffer,"%d",number);
                TextDraw_F(buffer,x+RelPos.values[0]+column*cellWidth+m_scale*5,
                    y+RelPos.values[1]+row*cellHeight+m_scale*6,1,10,m_scale,0);
                SetTouchArea(x+column*cellWidth-m_scale*2,y+row*cellHeight-m_scale*2,cellWidth,cellHeight,0,number);
            }
        }
    }
    TextDraw_F("CLR",x+RelPos.values[0]+m_scale*5,y+m_scale*6+cellHeight*3+RelPos.values[1],1,10,m_scale,0);
    TextDraw_F("0",x+RelPos.values[0]+cellWidth+m_scale*5,y+RelPos.values[1]+cellHeight*3+m_scale*6,1,10,m_scale,0);
    SetTouchArea(x-m_scale*2,y+cellHeight*3-m_scale*2,cellWidth,cellHeight,0,10);
    if(mode==1) {
        TextDraw_F(ppStr.rows[504],x+RelPos.values[0]+cellWidth*2+m_scale*5,
            y+m_scale*6+cellHeight*3+RelPos.values[1],1,10,m_scale,0);
        SetTouchArea(x+cellWidth+cellWidth-m_scale*2,y+cellHeight*3-m_scale*2,cellWidth,cellHeight,0,11);
    }
}
