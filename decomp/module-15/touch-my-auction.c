#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/item-banks.h"
#include "../include/selected-items.h"
#include "../include/item-globals.h"
#include "../include/network-globals.h"
extern int GetMenuStateVal(int), GetIdleSlotCount(void);
extern void CallPopup(int kind, int first, int second);
extern void SetMenuStateVal(int,int), NetRequest(int,int,int), ClosePopup(void);
extern unsigned char gNetData[];


#ifndef C2R_PORT
extern unsigned strlen(const char *);
extern char *strcpy(char *,const char *);
#endif
extern unsigned char NetProcStep, NetProcessing;

extern long long NetStepTime[];
extern unsigned char receivepacket[], sendpacket[];
extern int MC_netSocket(int,int);
extern long long MC_knlCurrentTime(void);
extern void Free(void *);
#ifndef C2R_PORT
extern void *memset(void *,int,unsigned);
#endif
/* TouchMyAuction 0x703e8, 156 bytes */
void TouchMyAuction(int slot) {
    if (slot == GetMenuStateVal(3)) {
        switch (slot) {
        case 0: case 1: case 2: case 3: case 4:
        case 5: case 6: case 7: case 8: case 9:
            if (GetIdleSlotCount() == 0) CallPopup(10,0,0);
            else CallPopup(90,0,0);
            return;
        case 10: gNetData[0xe7]--; break;
        case 11: gNetData[0xe7]++; break;
        default: return;
        }
        NetRequest(10,0,0);
        return;
    }
    SetMenuStateVal(slot,3);
    if (slot < 10) pSelectedItem.items[0] = &MartItem.records[slot];
}
struct TailByte { unsigned char pad[6], value; };
/* KeyCellAuctionSetGold 0x6fa1c, 160 bytes */
void KeyCellAuctionSetGold(int key) {
    switch (key) {
    case 48: case 49: case 50: case 51: case 52:
    case 53: case 54: case 55: case 56: case 57: {
        char *base = (char *)gNetData;
        if (!*(unsigned char *)(base + 0xd6) && key == 48) return;
        char *text = (char *)gNetData + 0xd6;
        intptr_t tail = (intptr_t)(base + strlen(text));
        tail += 0xd0;
        ((struct TailByte *)tail)->value = key;
        if (strlen(text) < 10) return;
        strcpy(text, "1000000000");
    }
    case -5:
        if (gNetData[0xd6]) { ClosePopup(); CallPopup(83,0,0); }
        return;
    case -16: {
        char *base = (char *)gNetData;
        char *text = (char *)(base + 0xd6);
        if (*text) {
            intptr_t tail = (intptr_t)(base + strlen(text));
            tail += 0xcf;
            ((struct TailByte *)tail)->value = 0;
            return;
        }
        ClosePopup();
        return;
    }
    default: return;
    }
}
/* TouchAutionSearchResult 0x70a3c, 164 bytes */
void TouchAutionSearchResult(int slot) {
    if (slot == GetMenuStateVal(4)) {
        switch (slot) {
        case 0: case 1: case 2: case 3: case 4:
        case 5: case 6: case 7: case 8: case 9:
            if (slot < LoadItemCount) {
                if (GetIdleSlotCount() == 0) CallPopup(10,0,0);
                else CallPopup(93,0,0);
            }
            return;
        case 10: gNetData[0xe7]--; break;
        case 11: gNetData[0xe7]++; break;
        default: return;
        }
        NetRequest(9,0,0);
        return;
    }
    SetMenuStateVal(slot,4);
    pSelectedItem.items[0] = &MartItem.records[slot];
}
/* NetConnectCB 0x68564, 188 bytes */
void *NetConnectCB(void *ctx) {
    if (NetProcStep >= 3) return ctx;
    int result = MC_netSocket(2, 1);
    sockFD = result;
    if (result >= 0) {
        NetProcStep = 3;
        NetStepTime[2] = MC_knlCurrentTime();
        return ctx;
    }
    if (result == -14 || result == -7 || result < -99) return ctx;
    /* The fail path is spelled out in both branches: the duplicate is what makes
       GCC keep the result == -1 body inline, matching the original block layout. */
    if (result == -1) {
        if (MC_knlCurrentTime() - NetStepTime[NetProcStep - 1] <= 9999) return ctx;
        NetProcessing = 0;
        Free(receivepacket);
        Free(sendpacket);
        memset(NetStepTime, 0, 64);
        return ctx;
    }
    NetProcessing = 0;
    Free(receivepacket);
    Free(sendpacket);
    memset(NetStepTime, 0, 64);
    return ctx;
}
