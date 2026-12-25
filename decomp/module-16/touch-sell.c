#ifdef C2R_PORT
#include <stdio.h>
#endif

#include "../include/map.h"
#include "../include/input-state.h"
#include "../include/menu.h"
#include "../include/quest.h"
#include "../include/options.h"
#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/player.h"
#include "../include/runtime-globals.h"

/* The original addresses Xion.bytes with halfword access, so its alignment is known. */

extern short TouchArea[];



extern unsigned char NetProcessing;
extern short TouchPointer[];
extern int GetMenuStateDepth(void),GetMenuStateVal(int), GetTouchArea(int,int);
extern void SetMenuStateVal(int,int),SetMenuStateVal2(int,int),KeySell(int),SetpSelectedItem(void *),LoadItemIcon(void *,int,int);
extern void keyOptions(int),ChangeScope(unsigned char),Touch_Release(int,int),Touch_Drag(int,int),Touch_Press(int,int,int);
#ifdef C2R_PORT
extern int CheckQuest(void);
#else
extern int sprintf(char *, const char *, ...),CheckQuest(void);
#endif
extern void FormalMessage2(const char *text, int unused, int color);
void QuestValCheck_MapClear(void) {
    int slot=0;
    unsigned char *q=Quest.rows[0]+22;
    do {
        if (*(unsigned short *)(q-10)!=65535 && *q==6 && *(unsigned short *)(q-14)==cumap.id && q[19]<q[17]) {
            q[19]++;
            sprintf(TEMPchar.text,"%s%s %d/%d",q+100,ppStr.text+0x9d788,(unsigned)q[19],(unsigned)q[17]);
            FormalMessage2(TEMPchar.text,0,5);
            if(q[19]==q[17]) {
                CheckQuest();
                if(q[15]==255 && q[16]==255 && slot==0) *(short *)(Xion.bytes+0x8706)=36;
            }
        }
        slot++; q+=528;
    } while(slot!=8);
}
void TouchSell(int area) {
    int depth=GetMenuStateDepth();
    int page, slot;
    /* The two menu depths are a switch in the original; both arms end in the
       same LoadItemIcon tail, which GCC cross-jumps after the argument setup. */
    switch(depth) {
    case 2:
        if((unsigned)(area-6)<=4) {
            SetMenuStateVal(area-6,depth);
            page=GetMenuStateVal(depth);
            LoadItemIcon(Xion.bytes+48,25,page*25);
        } else {
            if((unsigned)(area-11)>24) return;
            KeySell(-5);
            SetMenuStateVal(area-11,3);
            page=GetMenuStateVal(depth);
            slot=GetMenuStateVal(3);
            SetpSelectedItem(Xion.bytes+48+(page*25+slot)*276);
        }
        break;
    case 3:
        if((unsigned)(area-6)<=4) {
            KeySell(-16);
            SetMenuStateVal(area-6,2);
            page=GetMenuStateVal(2);
            LoadItemIcon(Xion.bytes+48,25,page*25);
        } else {
            if((unsigned)(area-11)>24) return;
            if(GetMenuStateVal(depth)==area-11) { KeySell(-5); return; }
            SetMenuStateVal(area-11,depth);
            page=GetMenuStateVal(2);
            slot=GetMenuStateVal(depth);
            SetpSelectedItem(Xion.bytes+48+(page*25+slot)*276);
        }
        break;
    }
}
/* TouchOptions 0x84e94, 232 bytes */
void TouchOptions(int x,int y) {
    int area=GetTouchArea(x,y);
    if(area==0) {
        SetMenuStateVal(0,1); SetMenuStateVal2(area,1);
    } else if(area==1) {
        SetMenuStateVal(0,area); SetMenuStateVal2(area,area);
    } else if(area==2) {
        SetMenuStateVal(1,1);
        int left=TouchArea[8];
        int value=(x-left)*7/(TouchArea[10]-left);
        SetMenuStateVal(1,1); MyOption.bytes[90]=value; return;
    } else if(area==3) SetMenuStateVal(2,1);
    else if(area==4) SetMenuStateVal(3,1);
    else if(area==5) SetMenuStateVal(4,1);
    else if((unsigned)(area-6)<2) {
        SetMenuStateVal(5,1); MyOption.bytes[106]=area-6; return;
    } else if((unsigned)(area-8)<3) {
        SetMenuStateVal(6,1);
        MyOption.bytes[107]=(area-8)&0xff; ChangeScope(MyOption.bytes[107]); return;
    } else if(area==11) SetMenuStateVal(7,1);
    else if(area==12) SetMenuStateVal(8,1);
    else return;
    keyOptions(-5);
}
void TouchProc(int event,int x,int y) {
    if(MyOption.bytes[103]==1) { int old=x; x=y; y=FullScreenSize.values[1]-old; }
    if(NetProcessing==0 && NextState.ticks<0) {
        switch(event) {
        case 24:
            TouchState=2; Touch_Release(x,y);
            touchTx=x; touchTy=y;
            TouchPointer[0]=x; TouchPointer[1]=y; TouchPointer[2]=2;
            return;
        case 25:
            touchTx=x; touchTy=y; TouchState=1; Touch_Drag(x,y);
            break;
        case 23:
            touchSx=x; touchSy=y; IOProcessing=1;
            Touch_Press(x,y,0); IOProcessing=0;
            break;
        default:
            return;
        }
        TouchPointer[0]=x; TouchPointer[1]=y; TouchPointer[2]=3;
    }
}
