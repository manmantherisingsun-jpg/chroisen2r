#ifdef C2R_PORT
#include <stdio.h>
#endif

#include "../include/text.h"
#include "../include/player.h"
#include "../include/menu-globals.h"
#include <stddef.h>

struct TitleRecord {
    unsigned char counter;
    unsigned char unk_1;
    unsigned short threshold;
    unsigned char kind;
    unsigned char variant;
    unsigned char unk_6[2];
};



extern struct TitleRecord *ptitleval;

extern void GetTitleNameStr(char *text, int slot);
extern void FormalMessage2(const char *text, int unused, int color);
#ifndef C2R_PORT
extern int sprintf(char *destination, const char *format, ...);
#endif

_Static_assert(sizeof(struct TitleRecord) == 8, "title record stride");
_Static_assert(offsetof(struct Player, titleCounts) == 0x8708, "title counter offset");
_Static_assert(sizeof(struct Player) == 34884, "player allocation");

/* CheckTitleName 0x5f408, 276 bytes */
void CheckTitleName(unsigned kind, unsigned variant, int amount)
{
    char name[256];
    int slot;
    for (slot = 0; slot < TitleCount; slot++) {
        struct TitleRecord *row = &ptitleval[slot];
        if (kind == row->kind && (variant == ~0U || variant == row->variant)) {
            Xion.record.titleCounts[row->counter] += amount;
            break;
        }
    }
    for (slot = 0; slot < TitleCount; slot++) {
        struct TitleRecord *row = &ptitleval[slot];
        if (kind == row->kind && (variant == ~0U || variant == row->variant)) {
            unsigned value = Xion.record.titleCounts[row->counter];
            if (value >= row->threshold && (int)value - amount < row->threshold) {
                GetTitleNameStr(name, slot);
                sprintf(TEMPchar.text, "%s %s", name, ppStr.rows[482]);
                FormalMessage2(TEMPchar.text, 0, 6);
            }
        }
    }
}
