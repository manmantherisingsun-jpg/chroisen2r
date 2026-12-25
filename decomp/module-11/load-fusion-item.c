#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/item-tables.h"
#include "../include/selected-items.h"
#include "../include/player.h"

#ifndef C2R_PORT
extern void *memset(void *, int, unsigned);
#endif

/* LoadFusionItem 0x4a138, 472 bytes: list fusion candidates for the selected item. */
int LoadFusionItem(int page) {
    Item *selected;
    unsigned kind;
    unsigned char number;
    int count;
    int bag;
    int last;
    selected = pSelectedItem.items[0];
    kind = selected->kind;
    number = selected->number;
    count = 0;
    memset(TargetItemNumber, 255, 25);
    last = page * 5 + 14;
    for (bag = 0; bag < 5; bag++) {
        int slot;
        for (slot = 0; slot < Xion.record.bagCapacity[bag]; slot++) {
            if (kind - 32 < 2) {
                Item *item = &Xion.record.items[bag * 25 + slot];
                if (item->grade >= 8) continue;
                if (item->flags & 32) continue;
                if (item->kind == kind && item->number == number) continue;
                if ((unsigned)(item->kind - 32) >= 2) continue;
                if (count >= page * 5 && last >= count)
                    TargetItemNumber[count - page * 5] = bag * 25 + slot;
                count++;
            } else if (kind - 1 < 31) {
                Item *item = &Xion.record.items[bag * 25 + slot];
                unsigned index = bag * 25 + slot;
                if (item->grade < 6 &&
                    Xion.record.equipment[0] != index && Xion.record.equipment[1] != index &&
                    Xion.record.equipment[2] != index && Xion.record.equipment[3] != index &&
                    Xion.record.equipment[4] != index && Xion.record.equipment[5] != index &&
                    Xion.record.equipment[6] != index && Xion.record.equipment[7] != index &&
                    Xion.record.equipment[8] != index &&
                    (unsigned)(item->kind - 1) < 31 && selected != item) {
                    if (count >= page * 5 && last >= count)
                        TargetItemNumber[count - page * 5] = bag * 25 + slot;
                    count++;
                }
            }
        }
    }
    return count;
}
