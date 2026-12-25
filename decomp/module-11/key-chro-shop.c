#include "../include/item-banks.h"
#include "../include/menu-state.h"
#include "../include/options.h"
#include "../include/item-globals.h"
#include "../include/item.h"
#define ITEM_IDENTITY_MASK 0x00ff00ffU
#define SEALED_BAG_ITEM 0x00010023U
#define EXTRA_BAG_ITEM 0x00020023U
#define AUTO_PICKUP_ITEM 0x00e00021U






extern int GetMenuStateDepth(void), GetMenuStateVal(int depth);
extern int getSealedSlotCount(void), GetItemCount(int kind, int number);
extern void CallPopup(int kind, int first, int second);
extern void SetMenuStateVal(int value, int depth);
extern void SetChroShopItemDetailData(int index), FreeChroShop(void);
extern void LoadChroShop(unsigned category), UnityAdsView(void);
/* KeyChroShop 0x55ad8, 548 bytes */
/* navigate shop categories and validate purchases. */
void KeyChroShop(int key) {
    int selected;
    if (GetMenuStateDepth() == 1) {
        switch (key) {
        case -16:
            SetMenuStateVal(PrevStateTag, 0);
            return;
        case -4:
            selected = GetMenuStateVal(1) + 1;
            if (selected > 4) selected = 0;
            goto reloadCategory;
        case -3:
            selected = GetMenuStateVal(1) - 1;
            if (selected < 0) selected = 4;
reloadCategory:
            SetMenuStateVal(selected,1);
            FreeChroShop();
            LoadChroShop(selected);
            return;
        case -5:
        case -2:
            SetMenuStateVal(0, 2);
            return;
        default:
            return;
        }
    }
    switch (key) {
    case -16:
        SetMenuStateVal(-1, 1);
        return;
    case -4:
        selected = GetMenuStateVal(2) + 1;
        if (selected >= LoadItemCount) selected = 0;
        if (!GetMenuStateVal(1) && selected == 7) goto selectRow11;
        goto selectShopItem;
    case -3:
        selected = GetMenuStateVal(2) - 1;
        if (selected < 0) selected = LoadItemCount - 1;
        selected = !GetMenuStateVal(1) && selected == 10 ? 6 : selected;
        goto selectShopItem;
    case -1:
        selected = GetMenuStateVal(2) - 6;
        if (selected < 0) {
            selected += 18;
            while (selected >= LoadItemCount) selected -= 6;
        }
        goto selectShopItem;
    case -2:
        selected = GetMenuStateVal(2) + 6;
        if (selected >= LoadItemCount) {
            selected -= 18;
            while (selected < 0) selected += 6;
        }
        if (!GetMenuStateVal(1)) {
            if ((unsigned)(selected - 7) <= 1) goto selectRow6;
            if ((unsigned)(selected - 9) > 1) goto selectShopItem;
            goto selectRow11;
        }
        goto selectShopItem;
selectRow6:
        selected=6;
        goto selectShopItem;
selectRow11:
        selected=11;
selectShopItem:
        SetMenuStateVal(selected,2);
        SetChroShopItemDetailData(selected);
        return;
    case -5: {
        int category, index;
        if (!getSealedSlotCount() &&
            MartItem.records[0].kind == 0x23 && MartItem.records[0].number == 0x1) {
            CallPopup(95, 40, 0);
            return;
        }
        if (MyOption.record.extraBags == 5 &&
            MartItem.records[0].kind == 0x23 && MartItem.records[0].number == 0x2) {
            CallPopup(95, 55, 0);
            return;
        }
        if (MartItem.records[0].kind == 0x21 && MartItem.records[0].number == 0xe0 &&
            GetItemCount(33, 224) > 0) {
            CallPopup(95, 62, 0);
            return;
        }
        category = GetMenuStateVal(1);
        index = GetMenuStateVal(2);
        if (!category) {
            if (index == 6) return;
            if (index == 7) {
                nAdColonyFlag = 1;
                nAdColonyRtVal = 0;
                UnityAdsView();
                return;
            }
            if (index == 11 && !MyOption.record.adViewEnabled) {
                CallPopup(95, 67, 0);
                return;
            }
        }
        CallPopup(220, 0, 0);
        return;
    }
    default:
        return;
    }
}
