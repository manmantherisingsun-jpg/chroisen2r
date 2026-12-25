#include "../include/item.h"
#include "../include/player.h"
#include "../include/popup.h"

extern void ClosePopup(void), CallPopup(int, int, int);
extern void TrashItem(Item *, int), QuestValCheck_UseItem(int, int);

/* KeyUseBag 0x55890: popup keys for using a bag item. Left/right pick one of the five bag slots;
   OK (-5) widens that slot to the bag item's size when the item is bigger, then consumes the item. */
void KeyUseBag(int key)
{
    int bag;
    int slot;

    switch (key) {
    case -16:
        ClosePopup();
        break;
    case -4:
        if (++PopupState.values[0] > 4)
            PopupState.values[0] = 0;
        break;
    case -3:
        if (PopupState.values[0] < 1)
            PopupState.values[0] = 4;
        else
            PopupState.values[0]--;
        break;
    case -5:
        bag = PopupState.values[0];
        slot = PopupState.values[1];
        if (Xion.record.bagCapacity[bag] >= Xion.record.items[slot].stats.values[ITEM_STAT_SECONDARY]) {
            ClosePopup();
            CallPopup(29, 0, 0);
        } else {
            ClosePopup();
            CallPopup(30, Xion.record.bagCapacity[bag], Xion.record.items[slot].stats.values[ITEM_STAT_SECONDARY]);
            Xion.record.bagCapacity[bag] = Xion.record.items[slot].stats.values[ITEM_STAT_SECONDARY];
            TrashItem(&Xion.record.items[slot], 1);
            QuestValCheck_UseItem(Xion.record.items[slot].kind, Xion.record.items[slot].number);
        }
        break;
    }
}
