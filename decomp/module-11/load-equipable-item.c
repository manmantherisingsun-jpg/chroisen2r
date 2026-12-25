#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/item-tables.h"
#include "../include/player.h"
#include "../include/item.h"
/* LoadEquipableItem (0x4a498), called by equipment inventory panels. */




extern int LoadAliceItem(int), getItemEquipKind(unsigned char), getItemEquipKind2(unsigned char);
extern int CanEquipable(unsigned char, unsigned char);
#ifndef C2R_PORT
extern void *memset(void *, int, unsigned);
#endif
int LoadEquipableItem(int kind, int start) {
    int count = 0;
    int bag;
    if (kind == 10) {
        return LoadAliceItem(start);
    }
    memset(TargetItemNumber, 255, 25);
    for (bag = 0; bag < 5; bag++) {
        int slot;
        for (slot = 0; slot < Xion.record.bagCapacity[bag]; slot++) {
            if (getItemEquipKind(Xion.record.items[bag * 25 + slot].kind) != kind &&
                getItemEquipKind2(Xion.record.items[bag * 25 + slot].kind) != kind) {
                continue;
            }
            if (!CanEquipable(Xion.record.items[bag * 25 + slot].kind, Xion.record.job)) {
                continue;
            }
            if (count >= start && start + 4 >= count)
                TargetItemNumber[count - start] = bag * 25 + slot;
            count++;
        }
    }
    return count;
}
