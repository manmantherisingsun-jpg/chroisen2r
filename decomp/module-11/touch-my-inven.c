#include "../include/player.h"
#include "../include/item.h"
#define ITEM_SLOTS_PER_BAG 25



extern int GetMenuStateDepth(void);
extern int GetMenuStateVal(int depth);
extern void KeyMainMenuInven(int key);
extern void KeyMyInven(int key);
extern void LoadItemIcon(struct Item *items, int count, int first);
extern void SetMenuStateVal(int value, int depth);
extern void SetpSelectedItem(struct Item *item);
/* Descriptive helper name for the shared inventory bag/slot lookup. */
static struct Item *GetInventoryItem(int bag, int slot) {
    return &Xion.record.items[bag * ITEM_SLOTS_PER_BAG + slot];
}
/* TouchMyInven (0x5648c): select player inventory bags and items. */
void TouchMyInven(int area) {
    int depth = GetMenuStateDepth();
    switch (depth) {
    case 3:
        if ((unsigned)(area - 6) <= 4) {
            int bag = area - 6;
            if (!Xion.record.bagCapacity[bag]) return;
            SetMenuStateVal(bag, 3);
            LoadItemIcon(Xion.record.items, Xion.record.bagCapacity[bag], bag * ITEM_SLOTS_PER_BAG);
        } else if ((unsigned)(area - 11) <= 24) {
            int page, slot;
            KeyMyInven(-5);
            SetMenuStateVal(area - 11, 4);
            page = GetMenuStateVal(3);
            slot = GetMenuStateVal(4);
            SetpSelectedItem(GetInventoryItem(page, slot));
        } else if (area == 36) KeyMainMenuInven(35);
        break;
    case 4:
        if ((unsigned)(area - 6) <= 4) {
            int bag = area - 6;
            if (!Xion.record.bagCapacity[bag]) return;
            KeyMyInven(-16);
            SetMenuStateVal(bag, 3);
            LoadItemIcon(Xion.record.items, Xion.record.bagCapacity[bag], bag * ITEM_SLOTS_PER_BAG);
        } else if ((unsigned)(area - 11) <= 24) {
            if ((unsigned)GetMenuStateVal(4) == area - 11) KeyMyInven(-5);
            else {
                int page, slot;
                SetMenuStateVal(area - 11, 4);
                page = GetMenuStateVal(3);
                slot = GetMenuStateVal(4);
                SetpSelectedItem(GetInventoryItem(page, slot));
            }
        }
    }
}
