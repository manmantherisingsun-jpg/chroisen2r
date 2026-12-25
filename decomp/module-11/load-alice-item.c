#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/item-tables.h"
#include "../include/player.h"

extern int getItemEquipKind(int);
extern int getItemEquipKind2(unsigned kind);
extern int CanEquipable(int,int);
#ifndef C2R_PORT
extern void *memset(void *,int,unsigned);
#endif

int LoadAliceItem(int first) {
    int count = 0, bag, slot;
    memset(TargetItemNumber, 255, 25);
    for (bag = 0; bag < 5; bag++) {
        for (slot = 0; slot < Xion.record.bagCapacity[bag]; slot++) {
            if (getItemEquipKind(Xion.record.items[bag * 25 + slot].kind) != 10 && getItemEquipKind2(Xion.record.items[bag * 25 + slot].kind) != 10)
                continue;
            if (!CanEquipable(Xion.record.items[bag * 25 + slot].kind, Xion.record.job))
                continue;
            if (!Xion.record.items[bag * 25 + slot].stats.values[ITEM_STAT_PRIMARY])
                continue;
            if (count >= first && count < first + 5)
                TargetItemNumber[count - first] = bag * 25 + slot;
            count++;
        }
    }
    return count;
}
