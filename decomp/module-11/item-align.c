#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/player.h"
#include "../include/item.h"
#define ITEM_SLOTS_PER_BAG 25
#define INVENTORY_BAGS 5

extern int IsExistItem(const Item *);
extern int GetMenuStateVal(int);
extern void LoadItemIcon(Item *, unsigned, int);
extern void SetCompareXion(int);
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned);
#endif
/* ItemAlign 0x51398, 384 bytes */
void ItemAlign(void)
{
    int i;
    Item temporary;
    for (i = 0; i < INVENTORY_BAGS * ITEM_SLOTS_PER_BAG - 1; i++) {
        Item *item = &Xion.record.items[i];
        if (Xion.record.bagCapacity[i / ITEM_SLOTS_PER_BAG] > i % ITEM_SLOTS_PER_BAG) {
            int j;
            for (j = i + 1; j < INVENTORY_BAGS * ITEM_SLOTS_PER_BAG; j++) {
                if (Xion.record.bagCapacity[j / ITEM_SLOTS_PER_BAG] > j % ITEM_SLOTS_PER_BAG) {
                    Item *other = &Xion.record.items[j];
                    if (IsExistItem(item) == 0 && IsExistItem(other) == 0) {
                        continue;
                    }
                    if (!IsExistItem(item) || (IsExistItem(other) && item->kind > other->kind) ||
                        (IsExistItem(other) && item->kind == other->kind && item->number > other->number)) {
                        int k = 0;
                        do {
                            unsigned char *shortcut = &Xion.record.equipment[k];
                            if (*shortcut == i) {
                                *shortcut = j;
                            } else if (*shortcut == j) {
                                *shortcut = i;
                            }
                            k++;
                        } while (k != 10);
                        memcpy(&temporary, item, sizeof(temporary));
                        memcpy(item, other, sizeof(*item));
                        memcpy(other, &temporary, sizeof(*other));
                    }
                }
            }
        }
    }
    int page = GetMenuStateVal(2);
    unsigned count = Xion.record.bagCapacity[page];
    page = GetMenuStateVal(2);
    LoadItemIcon(Xion.record.items, count, page * ITEM_SLOTS_PER_BAG);
    SetCompareXion(0);
}
