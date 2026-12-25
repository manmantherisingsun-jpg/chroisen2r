#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/item-tables.h"
#include "../include/player.h"

#ifndef C2R_PORT
extern void * memset(void *, int, unsigned);
#endif

/* LoadPreFixResetItem 0x4a6a4, 180 bytes: list the bag slots whose items can
   have their prefix reset (kinds 1..26 above grade 1). The list window starts at
   entry page * 5 and holds 15 slots; the return value counts every eligible slot. */
int LoadPreFixResetItem(int page) {
    int count = 0, bag, slot;
    memset(TargetItemNumber, 255, 25);
    for (bag = 0; bag < 5; bag++) {
        for (slot = 0; slot < Xion.record.bagCapacity[bag]; slot++) {
            if (Xion.record.items[bag * 25 + slot].grade > 1 && Xion.record.items[bag * 25 + slot].kind >= 1 && Xion.record.items[bag * 25 + slot].kind <= 26) {
                if (count >= page * 5 && page * 5 + 14 >= count)
                    TargetItemNumber[count - page * 5] = bag * 25 + slot;
                count++;
            }
        }
    }
    return count;
}
