#include "../include/player.h"
#include "../include/item.h"
/* Guest inventory records; unknown ranges retain their byte offsets. */
#define ITEM_SLOTS_PER_BAG 25
#define INVENTORY_BAGS 5



extern int IsExistItem(const struct Item *item);
/* Descriptive helper name; the original inline name is unknown. */
static struct Item *GetInventoryItem(int bag, int slot) {
    return &Xion.record.items[bag * ITEM_SLOTS_PER_BAG + slot];
}
/* GetIdleSlotNum 0x51340, 88 bytes */
/* first free slot across unlocked bag capacities. */
int GetIdleSlotNum(void) {
    int bag;
    for (bag = 0; bag < INVENTORY_BAGS; bag++) {
        int slot;
        for (slot = 0; slot < Xion.record.bagCapacity[bag]; slot++) {
            if (!IsExistItem(GetInventoryItem(bag, slot)))
                return bag * ITEM_SLOTS_PER_BAG + slot;
        }
    }
    return -1;
}

extern int GetItCount(const struct Item *item);
/* GetItemCount 0x50318, 120 bytes */
/* sum matching stacks across unlocked bag slots. */
int GetItemCount(unsigned kind, unsigned number) {
    int total = 0;
    int bag;
    for (bag = 0; bag < INVENTORY_BAGS; bag++) {
        int slot;
        for (slot = 0; slot < Xion.record.bagCapacity[bag]; slot++) {
            struct Item *item = GetInventoryItem(bag, slot);
            if (item->kind == kind && item->number == number)
                total += GetItCount(item);
        }
    }
    return total;
}
