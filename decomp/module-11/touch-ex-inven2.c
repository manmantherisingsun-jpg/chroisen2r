#include "../include/item-banks.h"
#include "../include/options.h"
#include "../include/player.h"
#include "../include/item.h"
extern int GetMenuStateDepth(void),GetMenuStateVal(int);
extern void SetMenuStateVal(int,int),SetpSelectedItem(void *),LoadItemIcon(void *,int,int);
extern void KeyExInven2(int),KeyMainMenuInven(int);
#define ITEM_SLOTS_PER_BAG 25






/* Descriptive helper name for the repeated external bag/slot lookup. */
static struct Item *GetExternalInventoryItem(int page, int slot) {
    return &ExinvenData.records[page * ITEM_SLOTS_PER_BAG + slot];
}
/* TouchExInven2 (0x568f8): select external inventory bags and items. */
void TouchExInven2(int area) {
    int depth=GetMenuStateDepth();
    switch(depth) {
    case 3: {
        if((unsigned)(area-6)<=4) {
            if((int)area-5>MyOption.record.extraBags)return;
            area -= 6; SetMenuStateVal(area,3);
            LoadItemIcon(ExinvenData.records,25,area*25);
        } else if((unsigned)(area-11)<=24) {
            KeyExInven2(-5);SetMenuStateVal(area-11,4);
            int page=GetMenuStateVal(3),slot=GetMenuStateVal(4);
            SetpSelectedItem(GetExternalInventoryItem(page, slot));
        } else if(area==36)KeyMainMenuInven(35);
    break; }
    case 4: {
        if((unsigned)(area-6)<=4) {
            if((int)area-5>MyOption.record.extraBags)return;
            KeyExInven2(-16);area -= 6; SetMenuStateVal(area,3);
            LoadItemIcon(ExinvenData.records,Xion.record.bagCapacity[area],area*25);
        } else if((unsigned)(area-11)<=24) {
            if((unsigned)GetMenuStateVal(4)==area-11)KeyExInven2(-5);
            else {
                SetMenuStateVal(area-11,4);
                int page=GetMenuStateVal(3),slot=GetMenuStateVal(4);
                SetpSelectedItem(GetExternalInventoryItem(page, slot));
            }
        }
    }
    }
}
