#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/item-banks.h"
#include "../include/skill.h"
#include "../include/selected-items.h"
#include "../include/network-state.h"
#include "../include/menu-state.h"
#include "../include/quest.h"
#include "../include/player.h"
#include "../include/popup.h"
#include "../include/network-globals.h"
extern int GetMenuStateVal(int);
extern void SetMenuStateVal(int,int), KeyPresentBox(int), NetRequest(int,int,int);
extern int SaveData(int slot);
extern void ClosePopup(void), XionNotIn(void), MapMoveCheck(int);
extern int SetExtreamSkill(int);
extern void CallPopup(int kind, int first, int second);
extern void LoadExtSkill(void), LoadSkillIcon(int);
extern unsigned char gNetData[];






struct Packet { unsigned char *data; int key; int size; };
extern struct Packet receivepacket;
extern unsigned char NetProcStep, NetRequestKind;
extern long long NetStepTime[];
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned);
#endif
extern long long MC_knlCurrentTime(void);
extern void MakePacketSmart(int), NetHeaderCheck(void);
/* TouchPresentBox 0x69470, 136 bytes */
void TouchPresentBox(int slot) {
    if (slot == GetMenuStateVal(3)) {
        switch(slot) {
        case 0: case 1: case 2: case 3: case 4:
        case 5: case 6: case 7: case 8: case 9:
            KeyPresentBox(-5); return;
        case 10: gNetData[0xe7]--; break;
        case 11: gNetData[0xe7]++; break;
        default: return;
        }
        NetRequest(7,0,0);
        return;
    }
    SetMenuStateVal(slot,3);
    pSelectedItem.items[0] = &MartItem.records[slot];
}
/* CallBackLitsen 0x6ca80, 144 bytes */
void CallBackLitsen(unsigned char *data, int size) {
    if (RsvPacketSize == 0) {
        memcpy(receivepacket.data,data,size);
        recvsize = data[2] + data[3] * 256;
    } else memcpy(receivepacket.data + recvsize,data,size);
    RsvPacketSize += size;
    if (NetProcStep == 8) {
        NetStepTime[4] = MC_knlCurrentTime();
        NetProcStep = 5;
        MakePacketSmart(NetRequestKind);
    } else NetHeaderCheck();
}
/* KeyBossAlert 0x7dcb4, 144 bytes */
void KeyBossAlert(int key) {
    switch(key) {
    case -1: {
        int value=PopupState.values[0]-1;
        if(value<0)value=2;
        PopupState.values[0]=value;break;
    }
    case -2: {
        int value=PopupState.values[0]+1;
        if(value>2)value=0;
        PopupState.values[0]=value;break;
    }
    case -5:
        if(PopupState.values[0]==1) {
            *(short *)(Quest.bytes+18)=0;ClosePopup();
        } else if(PopupState.values[0]==2) {
            ClosePopup();XionNotIn();return;
        } else if(PopupState.values[0]==0) {
            *(short *)(Quest.bytes+18)=0;ClosePopup();SaveData(SelectedSaveSlot);
        } else return;
        MapMoveCheck(1);break;
    }
}
/* KeyExtreamSkillSelect2 0x96958, 148 bytes */
void KeyExtreamSkillSelect2(int key) {
    if (key == -5) {
        if (PopupState.values[0] == 0) {
            if (SetExtreamSkill(pSkill.groups[4][PopupState.values[1]&15].family) != 1) return;
            Xion.bytes[0x880b]--;
            LoadExtSkill(); ClosePopup(); ClosePopup();
            CallPopup(95,33,0); LoadSkillIcon(3); return;
        }
        ClosePopup();
    } else if (key > -5) {
        if (key > -4) return;
        PopupState.values[0] ^= 1; return;
    } else if (key != -16) return;
    ClosePopup();
}
