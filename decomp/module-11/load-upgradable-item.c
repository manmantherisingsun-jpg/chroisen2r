#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/item-tables.h"
#include "../include/player.h"
/* LoadUpgradableItem (0x4a7f4), called by upgrade inventory selection. */

#ifndef C2R_PORT
extern void *memset(void *, int, unsigned);
#endif
int LoadUpgradableItem(unsigned grade, int page) {
    int worn0, worn1, worn2, worn3, worn4, worn5, worn6, worn7, worn8;

    memset(TargetItemNumber, 255, 25);
    worn0 = Xion.record.equipment[0];
    worn1 = Xion.record.equipment[1];
    worn2 = Xion.record.equipment[2];
    worn3 = Xion.record.equipment[3];
    worn4 = Xion.record.equipment[4];
    worn5 = Xion.record.equipment[5];
    worn6 = Xion.record.equipment[6];
    worn7 = Xion.record.equipment[7];
    worn8 = Xion.record.equipment[8];
    int bag;
    int count = 0;
    for (bag = 0; bag < 5; bag++) {
        int used;
        for (used = 0; used < Xion.record.bagCapacity[bag]; used++) {
            int slot = bag * 25 + used;
            if (worn0 != slot && worn1 != slot && worn2 != slot && worn3 != slot &&
                worn4 != slot && worn5 != slot && worn6 != slot && worn7 != slot &&
                worn8 != slot &&
                (unsigned)(Xion.record.items[slot].kind - 1) < 31 &&
                Xion.record.items[slot].grade == grade) {
                if (count >= page * 5 && page * 5 + 9 >= count) {
                    TargetItemNumber[count - page * 5] = slot;
                }
                count++;
            }
        }
    }
    return count;
}
