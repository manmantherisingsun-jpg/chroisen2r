#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <stdio.h>
#endif

#include "../include/wine-drawing.h"
#include "../include/menu-state.h"
#include "../include/map.h"
#include "../include/quest.h"
#include "../include/text.h"
#include "../include/player.h"
#include "../include/language.h"
#include "../include/graphics-globals.h"



extern unsigned char Blend[];




extern void DrawDigit24(void *,int,int,int,int,int,int,int);
#ifndef C2R_PORT
extern int sprintf(char *,const char *,...);
#endif
extern void FormalMessage2(const char *text, int unused, int color);
extern int CheckQuest(void);
/* DrawCoolDigit 0x5a420, 248 bytes */
void DrawCoolDigit(int frame,int x,int y,int partial) {
    int remainder=frame%12;
    int quotient=frame/12;
    if(remainder>8 && partial==1) {
        short width=I_Default[15].width;
        int height=I_Default[15].height;
        int clear=ClearVal;
        ScreenImage *screen=getOffScreen();
        WINE_DrawImageEffect(&I_Default[15],x,y,(short)(width/3),height,(11-remainder)*width/3,
                            0,0,Blend+3072,32,0,clear,screen);
    }
    int scale=m_scale;
    DrawDigit24(&I_Default24[43],x+scale*10,y+scale*6,quotient+1,scale*5,10,0,1);
}
/* QuestValCheck_EnemyDead 0x7fa48, 248 bytes */
void QuestValCheck_EnemyDead(unsigned kind,unsigned variant) {
    unsigned char *q=Quest.rows[0]+23;
    int slot=0;
    do {
        if(*(unsigned short *)(q-11)!=65535 && q[-1]==4 && q[0]==kind && q[1]==variant &&
           *(unsigned short *)(q-15)==cumap.id) {
            unsigned char have=q[18],need=q[16];
            if(have<=need) {
                q[18]=have+1;
                if(need<(unsigned char)(have+1)) q[18]=need;
                unsigned char *player=Xion.bytes;
                if(!*(unsigned short *)(player+0x8706))
                    sprintf(TEMPchar.text,"%s%s %d/%d",q+99,ppStr.text+0x9d3a0,(unsigned)q[18],(unsigned)q[16]);
                FormalMessage2(TEMPchar.text,0,5);
                if(q[18]==q[16]) {
                    CheckQuest();
                    if(q[14]==255 && q[15]==255 && slot==0) *(unsigned short *)(player+0x8706)=36;
                }
            }
        }
        slot++;q+=528;
    } while(slot!=8);
}
/* QuestValCheck_UseItem 0x7fc18, 252 bytes */
void QuestValCheck_UseItem(unsigned kind,unsigned variant) {
    unsigned char *q=Quest.rows[0]+23;
    int slot=0;
    do {
        if(*(unsigned short *)(q-11)!=65535 && q[-1]==7 && q[0]==kind && q[1]==variant && q[18]<q[16]) {
            /* Integer addressing preserves the q[16] reload after this store. */
            *(unsigned char *)((uintptr_t)q+18) = q[18]+1;
            if(nLanguage==0)
                sprintf(TEMPchar.text,"%s %s %d/%d",ppStr.text+0x9db70,q+99,(unsigned)q[18],(unsigned)q[16]);
            else sprintf(TEMPchar.text,"%s%s %d/%d",q+99,ppStr.text+0x9db70,(unsigned)q[18],(unsigned)q[16]);
            FormalMessage2(TEMPchar.text,0,5);
            if(q[18]==q[16]) {
                CheckQuest();
                if(q[14]==255 && q[15]==255 && slot==0) *(unsigned short *)(Xion.bytes+0x8706)=36;
            }
        }
        slot++;q+=528;
    } while(slot!=8);
}
