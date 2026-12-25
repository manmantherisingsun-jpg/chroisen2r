#include "../include/player.h"

extern int GetIdleSlotCount(void);
extern int GetItCount(Item *item);

int CanGetItemKind(unsigned kind, unsigned detail, int count) {
    int i;

    if (GetIdleSlotCount() != 0) return 1;
    for (i = 0; i < 125; i++) {
        Item *item = &Xion.record.items[i];
        if (Xion.record.bagCapacity[i / 25] <= i % 25) continue;
        if (item->kind != kind || item->number != detail) continue;
        if (GetItCount(item) > 98) continue;
        if (GetItCount(item) + count <= 99) return 1;
        count = count + GetItCount(item) - 99;
    }
    return 0;
}
