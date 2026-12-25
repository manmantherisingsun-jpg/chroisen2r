#include "../include/item-banks.h"
#include "../include/menu-state.h"
#include "../include/options.h"


extern int GetTouchArea(int x, int y);
extern unsigned GetMenuStateVal(int);
extern int GetMenuStateDepth(void),getSealedSlotCount(void),GetItemCount(int,int);
extern void CallPopup(int kind, int first, int second);
extern void SetMenuStateVal(unsigned,int), FreeChroShop(void), LoadChroShop(unsigned), SetChroShopItemDetailData(unsigned), UnityAdsView(void);
void TouchChroShop(int x, int y) {
    unsigned touch=GetTouchArea(x, y);
    int depth=GetMenuStateDepth();
    unsigned selected;
    switch(depth) {
    case 1:
        if(touch<5) {
            SetMenuStateVal(touch,1);FreeChroShop();LoadChroShop(touch);
            SetMenuStateVal(0,2);
            SetChroShopItemDetailData(0);
            return;
        }
        touch-=11;
        if(touch>15)return;
        SetMenuStateVal(touch,2);
        SetChroShopItemDetailData(touch);
        return;
    case 2:
        if(touch<5) {
            SetMenuStateVal(touch,1);FreeChroShop();LoadChroShop(touch);
            SetMenuStateVal(0,2);
            SetChroShopItemDetailData(0);
            return;
        }
        selected=touch-11;
        if(selected>15)return;
        if(selected==GetMenuStateVal(2)) {
            if(getSealedSlotCount()==0&&MartItem.records[0].kind==0x23&&MartItem.records[0].number==0x1)CallPopup(95,40,0);
            else if(MyOption.record.extraBags==5&&MartItem.records[0].kind==0x23&&MartItem.records[0].number==0x2)CallPopup(95,55,0);
            else if(MartItem.records[0].kind==0x21&&MartItem.records[0].number==0xe0&&GetItemCount(33,224)>0)CallPopup(95,62,0);
            else {
                if(GetMenuStateVal(1)==0) {
                    if(touch==17) {nAdColonyFlag=1;nAdColonyRtVal=0;UnityAdsView();return;}
                    if(touch==22&&!MyOption.record.adViewEnabled) {CallPopup(95,67,0);return;}
                }
                CallPopup(220,0,0);
            }
        }
        else {
            SetMenuStateVal(selected,2);
            SetChroShopItemDetailData(selected);
        }
        return;
    default:
        return;
    }
}
