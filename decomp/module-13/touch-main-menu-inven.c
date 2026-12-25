#include "../include/player.h"
#include "../include/item.h"
#define ITEM_SLOTS_PER_BAG 25



extern int GetTouchArea(int x, int y);
extern int GetMenuStateDepth(void), GetMenuStateVal(int depth);
extern void SetMenuStateVal(int value, int depth);
extern void KeyMainMenuInven(int key);
extern void SetpSelectedItem(struct Item *item);
extern void LoadItemIcon(struct Item *items, int count, int first);
/* TouchMainMenuInven (0x618b0): select inventory tabs and their items. */
void TouchMainMenuInven(int x, int y) {
    int area = GetTouchArea(x, y);
    int depth = GetMenuStateDepth();
    int selection;
    switch (depth) {
    case 1:
        selection = area - 6;
        if ((unsigned)selection <= 4) {
            if (!Xion.record.bagCapacity[selection]) return;
            KeyMainMenuInven(-5);
            SetMenuStateVal(selection, 2);
            LoadItemIcon(Xion.record.items, Xion.record.bagCapacity[selection], selection * ITEM_SLOTS_PER_BAG);
        } else {
            area -= 11;
            if ((unsigned)area > 24) return;
            KeyMainMenuInven(-5);
            KeyMainMenuInven(-5);
            SetMenuStateVal(area, 3);
            goto loadSelectedItem;
        }
        break;
    case 2:
        selection = area - 6;
        if ((unsigned)selection <= 4) {
            if (!Xion.record.bagCapacity[selection]) return;
            SetMenuStateVal(selection, 2);
            LoadItemIcon(Xion.record.items, Xion.record.bagCapacity[selection], selection * ITEM_SLOTS_PER_BAG);
        } else {
            selection = area - 11;
            if ((unsigned)selection <= 24) {
                KeyMainMenuInven(-5);
                SetMenuStateVal(selection, 3);
                goto loadSelectedItem;
            } else if (area == 36) KeyMainMenuInven(35);
        }
        break;
    case 3:
        selection = area - 6;
        if ((unsigned)selection <= 4) {
            if (!Xion.record.bagCapacity[selection]) return;
            KeyMainMenuInven(-16);
            SetMenuStateVal(selection, 2);
            LoadItemIcon(Xion.record.items, Xion.record.bagCapacity[selection], selection * ITEM_SLOTS_PER_BAG);
        } else {
            area -= 11;
            if ((unsigned)area > 24) return;
            if (GetMenuStateVal(3) == area) KeyMainMenuInven(-5);
            else {
                SetMenuStateVal(area, 3);
                goto loadSelectedItem;
            }
        }
        break;
    case 4:
        selection = area - 6;
        SetMenuStateVal(selection, 4);
        KeyMainMenuInven(-5);
        break;
    }
    return;
loadSelectedItem: {
    int page, slot;
    page = GetMenuStateVal(2);
    slot = GetMenuStateVal(3);
    SetpSelectedItem(&Xion.record.items[page * ITEM_SLOTS_PER_BAG + slot]);
}
}
