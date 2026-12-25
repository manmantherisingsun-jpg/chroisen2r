#include "../include/item-tables.h"
#include "../include/player.h"

/* Producer AddDropItem: x, y, timer, 40-byte name, kind, number, grade.
   CheckDropItem and this frame pass store the three bytes after grade. */
struct DropRecord {
    unsigned short x;
    unsigned short y;
    short timer;
    unsigned char name[40];
    unsigned char kind;
    unsigned char unk_2f;
    unsigned char number;
    unsigned char grade;
    unsigned char strengthen;
    unsigned char unk_33;
    unsigned char unk_34;
    unsigned char unk_35;
};

extern struct DropRecord DropItem[15];

extern int IsGrapable(int, int, int);

extern int getItemKind(int kind,unsigned number,int count);

extern void FormalMessage2(const char *text, int unused, int color);

extern void CallEffectSet(int, int, int, int, int);

void FrameGoDropItem(void) {
    int i;
    for (i = 0; i < 15; i++) {
        struct DropRecord *drop = &DropItem[i];
        if (drop->kind == 0) continue;
        if (drop->timer <= 0) continue;
        if (IsGrapable(drop->kind, drop->number, drop->grade) == 1) {
            int slot = getItemKind(drop->kind, drop->number, 1);
            Xion.record.items[slot].strengthen = drop->strengthen;
            Xion.record.items[slot].prefix = drop->unk_33;
            Xion.record.items[slot].prefixValue = drop->unk_34;
            FormalMessage2((char *)drop->name, 0, drop->grade);
            CallEffectSet(304, drop->x, drop->y, 0, 0);
            drop->kind = 0;
            drop->timer = 0;
        } else {
            unsigned short v = (unsigned short)(drop->timer - 1);
            drop->timer = (short)v;
            if (v == 0) drop->kind = 0;
        }
    }
#ifdef C2R_PORT
    extern int frame;
    extern void port_game_drop_tick(int);
    port_game_drop_tick(frame);
#endif
}
