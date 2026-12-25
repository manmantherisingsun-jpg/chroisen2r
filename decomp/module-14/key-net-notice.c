#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/npc-kind.h"
#include "../include/map-move.h"
#include "../include/text.h"
#include "../include/player.h"
#include "../include/network-globals.h"
extern struct { int scroll; int reserved; unsigned char open; } NetNotice;

extern unsigned char receivepacket[], sendpacket[];
extern void SetMenuStateVal(int, int);
extern void NetForword(int, int, int);
extern void Free(void *);





extern int getNPCIndex(int, int);
#ifndef C2R_PORT
extern char *strcpy(char *, const char *);
#endif

/* KeyNetNotice 0x6a45c, 76 bytes */
void KeyNetNotice(int key) {
    switch(key) {
    case -1: NetNotice.scroll--; break;
    case -2: NetNotice.scroll++; break;
    case -5: case -16:
        NetNotice.open=0; SetMenuStateVal(0,2); break;
    }
}
/* NetBackword 0x6c7dc, 80 bytes */
void NetBackword(int kind) {
    NetForword(kind, 2, 0);
    if (kind == 10 || kind == 16 || kind == 9) NetPage[1] = NetPage[0];
    void *volatile block;
    block=receivepacket; Free(receivepacket);
    block=sendpacket; Free(sendpacket);
    (void)block;
}
/* IsMapBlock 0x64c30, 84 bytes */
int IsMapBlock(int index) {
    int lower=gMapMove.records[index].unk_c[0];
    if(lower && lower<=Xion.record.mainQuest) return 1;
    unsigned upper=gMapMove.records[index].unk_c[1];
    if(upper) return (int)upper>=Xion.record.mainQuest;
    return 0;
}
/* getNPCName 0x6d5d4, 88 bytes */
void getNPCName(char *dest, int kind, int variant) {
    if(kind==100) strcpy(dest,(char *)ppStr.bytes+0x89738);
    else if(kind==101) strcpy(dest,(char *)ppStr.bytes+0x89b20);
    else {
        int index=getNPCIndex(kind,variant);
        if(index>=0) strcpy(dest,NPCkind[index].name);
    }
}
