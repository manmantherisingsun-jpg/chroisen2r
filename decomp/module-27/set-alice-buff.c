#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/player.h"
#include "../include/item.h"
/* setAliceBuff -- move an inventory item into the first vacant buff slot. */



extern Item AliceItem[];
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned);
#endif
extern void TrashItem(Item *, int);

/* setAliceBuff 0x935f4, 104 bytes */
int setAliceBuff(int index) {
    int slot;
    if (AliceItem[1].kind == 0) {
        slot = 1;
    } else if (AliceItem[2].kind == 0) {
        slot = 2;
    } else if (AliceItem[3].kind == 0) {
        slot = 3;
    } else {
        return 0;
    }
    memcpy(&AliceItem[slot], &Xion.record.items[index], sizeof(Item));
    TrashItem(&Xion.record.items[index], 1);
    return 1;
}
