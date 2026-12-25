#ifdef C2R_PORT
#include <stdlib.h>
#endif

#include "../include/entity.h"
#include "../include/player.h"
/* CheckDropItem (0x537c0), called from the frame drop pass. */

/* Dropped item records retain the timer and reward metadata until pickup succeeds. */
struct DropRow {
    unsigned short x;
    unsigned short y;
    unsigned short timer;
    unsigned char body[40];
    unsigned char kind;
    unsigned char unk_2f;
    unsigned char number;
    unsigned char unk_31;
    unsigned char strengthen;
    unsigned char unk_33;
    unsigned char unk_34;
    unsigned char unk_35;
};
extern struct DropRow DropItem[];
extern int getItemKind(int kind,unsigned number,int count);
extern void FormalMessage2(const char *text, int unused, int color);
#ifndef C2R_PORT
extern int abs(int);
#endif

int CheckDropItem(void) {
    int x = gEntity.entities[0].x;
    int y = gEntity.entities[0].y;
    int index;
    for (index = 0; index < 15; index++) {
        int slot;
        if (DropItem[index].kind == 0) {
            continue;
        }
#ifdef C2R_PORT
        extern unsigned port_pickup_radius;
        if (port_pickup_radius) {
            long long dx = x - DropItem[index].x, dy = y - DropItem[index].y;
            if (dx * dx + dy * dy > port_pickup_radius * port_pickup_radius) continue;
        } else {
#endif
        if (abs(x - DropItem[index].x) > 24) {
            continue;
        }
        if (abs(y - DropItem[index].y) > 24) {
            continue;
        }
#ifdef C2R_PORT
        }
#endif
        slot = getItemKind(DropItem[index].kind, DropItem[index].number, 1);
        if (slot < 0) {
            return 0;
        }
        Xion.record.items[slot].strengthen = DropItem[index].strengthen;
        Xion.record.items[slot].prefix = DropItem[index].unk_33;
        Xion.record.items[slot].prefixValue = DropItem[index].unk_34;
        FormalMessage2((char *)DropItem[index].body, 0, DropItem[index].unk_31);
        DropItem[index].kind = 0;
        DropItem[index].timer = 0;
        return 1;
    }
    return 0;
}
