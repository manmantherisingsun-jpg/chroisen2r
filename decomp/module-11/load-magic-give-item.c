#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/item-tables.h"
#include "../include/player.h"
/* Item scans that memset a target list, then walk the five player bags. */
#ifndef C2R_PORT
extern void *memset(void *dst, int value, unsigned size);
#endif

int LoadMagicGiveItem(int start) {
    int written = 0;
    int group;
    memset(TargetItemNumber, 255, 25);
    for (group = 0; group < 5; group++) {
        int index;
        for (index = 0; index < Xion.record.bagCapacity[group]; index++) {
            if (Xion.record.items[group * 25 + index].kind >= 1 && Xion.record.items[group * 25 + index].kind <= 26) {
                if (written >= start && start + 4 >= written)
                    TargetItemNumber[written - start] = group * 25 + index;
                written++;
            }
        }
    }
    return written;
}

int LoadStrenthenItem(int start) {
    int written = 0;
    int group;
    memset(TargetItemNumber, 255, 25);
    for (group = 0; group < 5; group++) {
        int index;
        for (index = 0; index < Xion.record.bagCapacity[group]; index++) {
            if (Xion.record.items[group * 25 + index].kind >= 1 && Xion.record.items[group * 25 + index].kind <= 26) {
                if (written >= start && start + 4 >= written)
                    TargetItemNumber[written - start] = group * 25 + index;
                written++;
            }
        }
    }
    return written;
}

int LoadETCItem(int start) {
    int written = 0;
    int group;
    memset(TargetItemNumber2, 255, 6);
    for (group = 0; group < 5; group++) {
        int index;
        for (index = 0; index < Xion.record.bagCapacity[group]; index++) {
            if (Xion.record.items[group * 25 + index].kind == 33) {
                if (written >= start && start + 4 >= written)
                    TargetItemNumber2[written - start] = group * 25 + index;
                written++;
            }
        }
    }
    return written;
}
