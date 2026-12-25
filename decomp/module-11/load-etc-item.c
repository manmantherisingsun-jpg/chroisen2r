#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/item-tables.h"
#include "../include/player.h"
#ifndef C2R_PORT
extern void *memset(void *dst, int value, unsigned size);
#endif

/* LoadETCItem 0x4a758, 156 bytes: list kind-33 items from the five bags. */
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
