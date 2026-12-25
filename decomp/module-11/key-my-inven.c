#include "../include/selected-items.h"
#include "../include/text.h"
#include "../include/player.h"

extern int GetMenuStateDepth(void), GetMenuStateVal(int);
extern int IsExistItem(Item *), IsEquipedItem(int), InToExInven(int);
extern void SetMenuStateVal(int, int), LoadItemIcon(void *, int, int);
extern void CallPopup(int kind, int first, int second);
extern void SetpSelectedItem(Item *);
extern void FormalMessage(const char *first, const char *second, int index, int timer, unsigned char color);

/* KeyMyInven 0x561e0, 684 bytes */
/* Depth 3 selects a non-empty player bag; depth 4 moves through and stores its items. */
void KeyMyInven(int key)
{
    int bag;
    int slot;
    int selected;
    int result;
    switch (GetMenuStateDepth()) {
    case 3:
        switch (key) {
        case -16:
            SetMenuStateVal(-1, 1);
            break;
        case -2:
            bag = GetMenuStateVal(3) + 1;
            if (bag > 4) bag = 0;
            while (Xion.record.bagCapacity[bag] == 0) {
                bag++;
                if (bag > 4) bag = 0;
            }
            SetMenuStateVal(bag, 3);
            LoadItemIcon(Xion.record.items, Xion.record.bagCapacity[bag], bag * 25);
            break;
        case -1:
            bag = GetMenuStateVal(3) - 1;
            if (bag < 0) bag = 4;
            while (Xion.record.bagCapacity[bag] == 0) {
                bag--;
                if (bag < 0) bag = 0;
            }
            SetMenuStateVal(bag, 3);
            LoadItemIcon(Xion.record.items, Xion.record.bagCapacity[bag], bag * 25);
            break;
        case -5:
        case -4:
            SetMenuStateVal(0, 4);
            SetpSelectedItem(&Xion.record.items[GetMenuStateVal(3) * 25]);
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
            SetpSelectedItem(&Xion.record.items[bag * 25 + GetMenuStateVal(4)]);
            break;
        case -1:
            slot = GetMenuStateVal(4) - 5;
            if (slot < 0) {
                slot += 25;
                while (slot >= Xion.record.bagCapacity[GetMenuStateVal(3)]) slot -= 5;
            }
            SetMenuStateVal(slot, 4);
            bag = GetMenuStateVal(3);
            SetpSelectedItem(&Xion.record.items[bag * 25 + GetMenuStateVal(4)]);
            break;
        case -4:
            slot = GetMenuStateVal(4) + 1;
            if (Xion.record.bagCapacity[GetMenuStateVal(3)] <= slot) slot = 0;
            SetMenuStateVal(slot, 4);
            bag = GetMenuStateVal(3);
            SetpSelectedItem(&Xion.record.items[bag * 25 + GetMenuStateVal(4)]);
            break;
        case -3:
            slot = GetMenuStateVal(4) - 1;
            if (slot < 0) slot = Xion.record.bagCapacity[GetMenuStateVal(3)] - 1;
            SetMenuStateVal(slot, 4);
            bag = GetMenuStateVal(3);
            SetpSelectedItem(&Xion.record.items[bag * 25 + GetMenuStateVal(4)]);
            break;
        case -5:
            if (IsExistItem(pSelectedItem.items[0])) {
                if (IsEquipedItem(GetMenuStateVal(3) * 25 + GetMenuStateVal(4)) == 1) {
                    CallPopup(95, 50, 0);
                } else {
                    result = InToExInven(GetMenuStateVal(3) * 25 + GetMenuStateVal(4));
                    if (result == 0) CallPopup(95, 52, 0);
                    else if (result == -1) CallPopup(95, 63, 0);
                    else FormalMessage(ppStr.rows[419], ppStr1.rows[419], 1, 20, 0);
                }
            }
            break;
        }
        break;
    }
}
