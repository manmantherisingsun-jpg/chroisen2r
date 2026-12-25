#include "../include/item-banks.h"
#include "../include/selected-items.h"
#include "../include/item-globals.h"
extern int GetMenuStateVal(int), GetIdleSlotCount(void);
extern void CallPopup(int kind, int first, int second);
extern void SetMenuStateVal(int,int), NetRequest(int,int,int);
/* Auction/present list paging bytes; the shared NetData header still covers them
   with unk_d6. */
struct NetworkData {
    unsigned char unk_0[231];
    unsigned char page;
    unsigned char pages;
};
extern struct NetworkData gNetData __attribute__((aligned(4)));

/* KeyAutionSearchResult 0x70484, 420 bytes */
/* grid navigation over ten items plus previous/next page buttons. */
void KeyAutionSearchResult(int key) {
    int selected=GetMenuStateVal(4), next;
    switch(key) {
    case -3:
        if(selected>=10) {
            if(gNetData.page<gNetData.pages-1 && gNetData.page!=0) selected^=1;
        } else {
            selected=(selected+4)%5+selected/5*5;
        }
        SetMenuStateVal(selected,4);
        pSelectedItem.items[0]=&MartItem.records[selected];
        break;
    case -4:
        if(selected>=10) {
            if(gNetData.page<gNetData.pages-1 && gNetData.page!=0) selected^=1;
        } else {
            selected=(selected+1)%5+selected/5*5;
        }
        SetMenuStateVal(selected,4);
        pSelectedItem.items[0]=&MartItem.records[selected];
        break;
    case -2:
        if((unsigned)(selected-5)<2 && gNetData.page) next=10;
        else if((unsigned)(selected-8)<2) { if(gNetData.page<gNetData.pages-1) next=11; else next=(selected+5)%10; }
        else if(selected==10) next=0;
        else if(selected==11) next=3;
        else next=(selected+5)%10;
        SetMenuStateVal(next,4);
        pSelectedItem.items[0]=&MartItem.records[next];
        break;
    case -1:
        if((unsigned)selected<2 && gNetData.page) next=10;
        else if((unsigned)(selected-3)<2) { if(gNetData.page<gNetData.pages-1) next=11; else next=(selected+5)%10; }
        else if(selected==10) next=5;
        else if(selected==11) next=8;
        else next=(selected+5)%10;
        SetMenuStateVal(next,4);
        pSelectedItem.items[0]=&MartItem.records[next];
        break;
    case -5:
        if(selected<LoadItemCount || selected>9) {
            if(selected==10){gNetData.page--;NetRequest(9,0,0);}
            else if(selected==11){gNetData.page++;NetRequest(9,0,0);}
            else if(GetIdleSlotCount()==0)CallPopup(10,0,0);
            else CallPopup(93,0,0);
        }
        break;
    case -16:SetMenuStateVal(-1,3);SetMenuStateVal(-1,2);break;
    }
}
