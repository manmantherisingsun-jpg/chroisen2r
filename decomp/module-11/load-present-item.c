#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/player.h"
#include "../include/item-tables.h"

extern int IsEquipedItem(int);
#ifndef C2R_PORT
extern void *memset(void *, int, unsigned);
#endif

/* LoadPresentItem (0x4a310): enumerate eligible items from the requested start. */
int LoadPresentItem(int start) {
    int bag, slot, count = 0;
    memset(TargetItemNumber, 255, 25);
    for (bag = 0; bag < 5; bag++) {
        for (slot = 0; slot < Xion.record.bagCapacity[bag]; slot++) {
            if ((Xion.record.items[bag * 25 + slot].flags & 0x20) &&
                Xion.record.items[bag * 25 + slot].kind > 31) {
                continue;
            }
            if (Xion.record.items[bag * 25 + slot].kind <= 31 &&
                Xion.record.items[bag * 25 + slot].grade <= 5) {
                continue;
            }
            if (IsEquipedItem(25 * bag + slot) == 1) {
                continue;
            }
            if (count >= start && start + 14 >= count) {
                TargetItemNumber[count - start] = (unsigned char)(25 * bag + slot);
            }
            count++;
        }
    }
    return count;
}
