#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/player.h"
#include "../include/language.h"
#include "../include/graphics-globals.h"
extern unsigned char *pTitleStr,*ptitleval;


extern int GetTitlenameIndex(unsigned title);
extern int getTitleNameLevel(unsigned title);
#ifndef C2R_PORT
extern void *memset(void *,int,unsigned),*memcpy(void *,const void *,unsigned);
extern char *strcpy(char *,const char *);
extern int sprintf(char *,const char *,...);
#endif
extern void getItemOptionval(int,char *,int,int,int),TextDraw_F(char *,int,int,int,int,int,int);
/* DrawSelectedTitleName 0x5f5b4, 496 bytes */
void DrawSelectedTitleName(int x,int y,int color,int mode) {
    unsigned length,offset,count;
    char name[256],option[256];
    int index=GetTitlenameIndex(Xion.record.selectedTitle);
    int level=getTitleNameLevel(Xion.record.selectedTitle);
    index+=level-1;
    if(nLanguage==0) {
        unsigned char *p=pTitleStr;
        p+=p[index*4+1]+p[index*4+2]*256;
        length=p[0]+p[1]*256;
        memset(name,0,256);memcpy(name,p+2,length);
    }else {
        unsigned char *p=pTitleStr;
        int stride,payload;
        memcpy(&count,p,4);stride=(p[4]+1)*4;payload=stride*count;
        memcpy(&length,p+index*stride+9,4);
        memcpy(&offset,p+index*stride+5,4);
        payload+=5;payload+=offset;
        memset(name,0,256);memcpy(name,p+payload,length);
    }
    if(mode==1) {
        if(!Xion.record.selectedTitle)strcpy(TEMPchar.text,ppStr.text+0x75eb8);
        else sprintf(TEMPchar.text,"%d.%s",Xion.record.selectedTitle,name);
        TextDraw_F(TEMPchar.text,x+RelPos.values[0],y+RelPos.values[1]+2,9,10,m_scale,color);
    }else {
        if(!Xion.record.selectedTitle)strcpy(TEMPchar.text,ppStr.text+0x76688);
        else {
            unsigned char *p=ptitleval+index*8;
            getItemOptionval(5,option,p[6],p[7],15);
            if(level>7)level=7;
            sprintf(TEMPchar.text,"|%02d%s|:%s",level,name,option);
        }
        TextDraw_F(TEMPchar.text,x+RelPos.values[0],y+RelPos.values[1]+2,1,10,m_scale,color);
    }
}
