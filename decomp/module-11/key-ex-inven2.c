#include "../include/item-banks.h"
#include "../include/selected-items.h"
#include "../include/options.h"
#include "../include/text.h"
#include "../include/player.h"

extern int GetMenuStateDepth(void), GetMenuStateVal(int);
extern int IsExistItem(Item *), GetIdleSlotCount(void), FromExInven(int);
extern void SetMenuStateVal(int, int), LoadItemIcon(void *, int, int);
extern void CallPopup(int kind, int first, int second);
extern void SetpSelectedItem(Item *);
extern void FormalMessage(const char *first, const char *second, int index, int timer, unsigned char color);

/* KeyExInven2 0x56590, 600 bytes */
/* Depth 3 selects a storage bag; depth 4 moves through and withdraws its items. */
void KeyExInven2(int key)
{
    int bag;
    int slot;
    int selected;
    switch (GetMenuStateDepth()) {
    case 3:
        switch (key) {
        case -16:
            SetMenuStateVal(-1, 1);
            break;
        case -2:
            bag = GetMenuStateVal(3) + 1;
            if (bag >= MyOption.record.extraBags) bag = 0;
            SetMenuStateVal(bag, 3);
            LoadItemIcon(&ExinvenData, Xion.record.bagCapacity[bag], bag * 25);
            break;
        case -1:
            bag = GetMenuStateVal(3) - 1;
            if (bag < 0) bag = MyOption.record.extraBags - 1;
            SetMenuStateVal(bag, 3);
            LoadItemIcon(&ExinvenData, Xion.record.bagCapacity[bag], bag * 25);
            break;
        case -5:
        case -4:
            SetMenuStateVal(0, 4);
            SetpSelectedItem(&ExinvenData.records[GetMenuStateVal(3) * 25]);
            break;
        }
        break;
    case 4:
        switch (key) {
        case -16:
            SetMenuStateVal(-1, 3);
            break;
        case 35:
            Xion.record.showDescription ^= 1;
            break;
        case -2:
            selected = GetMenuStateVal(4);
            slot = selected + 5;
            if (Xion.record.bagCapacity[GetMenuStateVal(3)] <= slot) slot = (selected + 30) % 5;
            SetMenuStateVal(slot, 4);
            bag = GetMenuStateVal(3);
            SetpSelectedItem(&ExinvenData.records[bag * 25 + GetMenuStateVal(4)]);
            break;
        case -1:
            slot = GetMenuStateVal(4) - 5;
            if (slot < 0) {
                slot += 25;
                while (slot >= Xion.record.bagCapacity[GetMenuStateVal(3)]) slot -= 5;
            }
            SetMenuStateVal(slot, 4);
            bag = GetMenuStateVal(3);
            SetpSelectedItem(&ExinvenData.records[bag * 25 + GetMenuStateVal(4)]);
            break;
        case -4:
            slot = GetMenuStateVal(4) + 1;
            if (Xion.record.bagCapacity[GetMenuStateVal(3)] <= slot) slot = 0;
            SetMenuStateVal(slot, 4);
            bag = GetMenuStateVal(3);
            SetpSelectedItem(&ExinvenData.records[bag * 25 + GetMenuStateVal(4)]);
            break;
        case -3:
            slot = GetMenuStateVal(4) - 1;
            if (slot < 0) slot = Xion.record.bagCapacity[GetMenuStateVal(3)] - 1;
            SetMenuStateVal(slot, 4);
            bag = GetMenuStateVal(3);
            SetpSelectedItem(&ExinvenData.records[bag * 25 + GetMenuStateVal(4)]);
            break;
        case -5:
            if (IsExistItem(pSelectedItem.items[0])) {
                if (GetIdleSlotCount() == 0) {
                    CallPopup(10, 0, 0);
                } else if (FromExInven(GetMenuStateVal(3) * 25 + GetMenuStateVal(4)) == 1) {
                    FormalMessage(ppStr.rows[421], ppStr1.rows[421], 1, 20, 0);
                } else {
                    CallPopup(10, 0, 0);
                }
            }
            break;
        }
        break;
    }
}
