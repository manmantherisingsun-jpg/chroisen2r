#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/item-tables.h"
#include "../include/selected-items.h"
#include "../include/network-state.h"
#include "../include/player.h"
#include "../include/item-globals.h"
/* Original menu controllers from the v5 export. */
extern int GetMenuStateDepth(void), GetMenuStateVal(int), GetMenuStateVal2(int);
extern void SetMenuStateVal(int,int), SetMenuStateVal2(int,int);
extern void CallPopup(int kind, int first, int second);
extern void NetRequest(int,int,int);

extern unsigned char gNetData[] __attribute__((aligned(4)));


#ifndef C2R_PORT
extern void *memset(void *,int,unsigned int);
#endif
extern int LoadSellAuctionItem(int);
extern void LoadTargetItemIcon(void *,int);

/* KeySellAuction 0x6f564, 360 bytes */
void KeySellAuction(int key) {
    int selected=GetMenuStateVal(3);
    int page=GetMenuStateVal2(3);
    switch(key) {
    case -5:
        SetMenuStateVal(-1,2);
        CallPopup(145,0,0);
        memset(gNetData+214,0,11);
        break;
    case -16: SetMenuStateVal(-1,2); break;
    case -2: {
        int next=selected+5;
        if(LoadItemCount<=next) next=(selected+30)%5;
        SetMenuStateVal(next,3); selected=next; break;
    }
    case -1: {
        int next=selected-5;
        if(next<0) {
            next=selected+495;
            while(next>=LoadItemCount) next-=5;
        }
        SetMenuStateVal(next,3); selected=next; break;
    }
    case -4:
        selected++;
        if(LoadItemCount<=selected) selected=0;
        SetMenuStateVal(selected,3); break;
    case -3:
        selected--;
        if(selected<0) selected=LoadItemCount-1;
        SetMenuStateVal(selected,3); break;
    }
    int row=selected/5;
    Player *player=&Xion.record;
    if(page+2<row) {
        page=row-2;
        SetMenuStateVal2(page,3);
        int count=LoadSellAuctionItem(page);
        LoadItemCount=count;
        if(count>15) count=15;
        LoadTargetItemIcon(player->items,count);
    }
    if(row<page) {
        SetMenuStateVal2(row,3);
        int count=LoadSellAuctionItem(row);
        LoadItemCount=count;
        if(count>15) count=15;
        LoadTargetItemIcon(player->items,count);
        page=row;
    }
    pSelectedItem.items[0]=&player->items[TargetItemNumber[selected-page*5]];
}
