#include "../include/item-tables.h"
#include "../include/selected-items.h"
#include "../include/player.h"
#include "../include/item-globals.h"
/* TouchSellAuction (0x6f6cc), dispatches auction inventory selection. */



extern int GetMenuStateVal(int), GetMenuStateVal2(int);
extern void SetMenuStateVal(int, int), KeySellAuction(int);
/* TouchSellAuction 0x6f6cc, 140 bytes */
void TouchSellAuction(int selected) {
    if (LoadItemCount + 5 < selected) {
        return;
    }
    {
        int value = GetMenuStateVal(3);
        int page = GetMenuStateVal2(3);
        if (value + page * -5 == selected - 6) {
            KeySellAuction(-5);
        } else {
            page = GetMenuStateVal2(3);
            SetMenuStateVal(selected - 6 + page * 5, 3);
            value = GetMenuStateVal(3);
            page = GetMenuStateVal2(3);
            pSelectedItem.items[0] = &Xion.record.items[TargetItemNumber[page * -5 + value]];
        }
    }
}
