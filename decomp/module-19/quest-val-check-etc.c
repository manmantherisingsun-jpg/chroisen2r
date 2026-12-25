#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <stdio.h>
#endif

#include "../include/quest.h"
#include "../include/text.h"
#include "../include/player.h"
#include "../include/language.h"



#ifndef C2R_PORT
extern int sprintf(char *,const char *,...);
#endif
extern void FormalMessage2(const char *text, int unused, int color);
extern int CheckQuest(void);
/* QuestValCheck_ETC 0x7fd14, 476 bytes */
void QuestValCheck_ETC(unsigned kind) {
    unsigned char *q=(unsigned char *)((intptr_t)Quest.rows+23);
    int slot=0;
    do {
        if(*(unsigned short *)(q-11)!=65535 && q[-1]==8 && q[0]==kind && q[16]>q[18]) {
            *(unsigned char *)((uintptr_t)q+18)=q[18]+1;
            switch(kind) {
            case 1: sprintf(TEMPchar.text,"%s %d/%d",ppStr.text+0x9df58,(unsigned)q[18],(unsigned)q[16]); break;
            case 2: sprintf(TEMPchar.text,"%s %d/%d",ppStr.text+0x9e340,(unsigned)q[18],(unsigned)q[16]); break;
            case 4: sprintf(TEMPchar.text,"%s %d/%d",ppStr.text+0x9e728,(unsigned)q[18],(unsigned)q[16]); break;
            case 7: sprintf(TEMPchar.text,"%s %d/%d",ppStr.text+0x9eb10,(unsigned)q[18],(unsigned)q[16]); break;
            case 8: sprintf(TEMPchar.text,"%s %d/%d",ppStr.text+0x9eef8,(unsigned)q[18],(unsigned)q[16]); break;
            case 9: sprintf(TEMPchar.text,"%s %d/%d",ppStr.text+0x9f2e0,(unsigned)q[18],(unsigned)q[16]); break;
            case 10:
                if(nLanguage==0) sprintf(TEMPchar.text,"%s%s %d/%d",ppStr.text+0x9f6c8,q+99,(unsigned)q[18],(unsigned)q[16]);
                else sprintf(TEMPchar.text,"%s%s %d/%d",q+99,ppStr.text+0x9f6c8,(unsigned)q[18],(unsigned)q[16]);
                break;
            default: sprintf(TEMPchar.text,"%d/%d",(unsigned)q[18],(unsigned)q[16]); break;
            }
            FormalMessage2(TEMPchar.text,0,5);
            if(q[18]>=q[16]) {
                CheckQuest();
                if(q[14]==255 && q[15]==255 && slot==0) *(unsigned short *)(Xion.bytes+0x8706)=36;
            }
        }
        slot++;q+=528;
    } while(slot!=8);
}
