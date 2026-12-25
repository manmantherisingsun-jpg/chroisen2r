#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/item-state.h"
#include "../include/options.h"
#include "../include/player.h"
#include "../include/item.h"
/* Item queue and input leaves, original ELF symbols below; called by gameplay services. */

extern struct Item AliceItem[4];

extern int alicebufftime;
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned), *memset(void *, int, unsigned);
#endif
extern void TrashItem(void *, int);
extern int GetItemCount(int, int);
extern signed char DpadReaction[];


/* setAliceBuff (0x935f4), called when queuing a consumable buff. */
int setAliceBuff(int slot) {
    int next;
    if (!AliceItem[1].kind) {
        next = 1;
    } else if (!AliceItem[2].kind) {
        next = 2;
    } else if (!AliceItem[3].kind) {
        next = 3;
    } else {
        return 0;
    }
    memcpy(&AliceItem[next], Xion.bytes + 48 + slot * 276, 276);
    TrashItem(Xion.bytes + 48 + slot * 276, 1);
    return 1;
}

/* setNextAliceBuff (0x9365c), called when the current buff expires. */
void setNextAliceBuff(void) {
    if (alicebufftime != 0 || AliceItem[1].kind == 0) {
        return;
    }
    int slot;
    for (slot = 0; slot < 3; slot++) {
        memcpy(&AliceItem[slot], &AliceItem[slot + 1], sizeof(struct Item));
    }
    memset(AliceItem + 3, 0, sizeof(AliceItem[3]));
    alicebufftime = AliceItem[0].stats.values[ITEM_STAT_DURATION] * 720;
    alicebuffboost = 0;
    if (GetItemCount(32, 67) > 0) {
        alicebuffboost = 1;
    }
}

/* SetReadyDirect (0x96df0), called when priming repeated directional input. */
void SetReadyDirect(unsigned direction) {
    int i;
    for (i = 0; i < 4; i++) {
        if (DpadReaction[i] == 3) {
            DpadReaction[i] = 2;
        }
    }
    DpadReaction[direction] = 3;
    switch (direction) {
    case 0:
        if (MyOption.record.rotatedInput == 0) {
            Xion.bytes[0x8840] = 0;
        }
        else {
            Xion.bytes[0x8840] = 1;
        }
        break;
    case 1:
        if (MyOption.record.rotatedInput == 0) {
            Xion.bytes[0x8840] = 1;
        }
        else {
            Xion.bytes[0x8840] = 2;
        }
        break;
    case 2:
        if (MyOption.record.rotatedInput == 0) {
            Xion.bytes[0x8840] = 2;
        }
        else {
            Xion.bytes[0x8840] = 3;
        }
        break;
    case 3:
        if (MyOption.record.rotatedInput == 0) {
            Xion.bytes[0x8840] = 3;
        }
        else {
            Xion.bytes[0x8840] = 0;
        }
        break;
    }
}

/* GetItemSlotNum (0x4b068), called by inventory item lookup. */
int GetItemSlotNum(int kind, int index) {
    int page;
    for (page = 0; page < 5; page++) {
        int first = page * 25;
        int slot;
        for (slot = first; slot - first < Xion.bytes[0x87fd + page]; slot++) {
            unsigned char *item = Xion.bytes + 48 + slot * 276;
            if (item[260] == kind && item[262] == index) {
                return slot;
            }
        }
    }
    return -1;
}
