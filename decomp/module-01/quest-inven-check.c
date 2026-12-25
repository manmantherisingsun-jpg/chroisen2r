#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/npc-kind.h"
#include "../include/quest.h"
#include "../include/text.h"
#include "../include/player.h"
/* Inventory, quest and drawing helpers called by their gameplay menus.
 * Original symbols: GetItemSlotPos 0x4b794, QuestInvenCheck 0x7f978,
 * SquestShift 0x80704, getNPCJobName 0x6d62c, DeleteData 0x20e74. */




extern int GetIdleSlotCount(void), getNPCIndex(int, int);
#ifndef C2R_PORT
extern char *strcpy(char *, const char *);
extern void *memcpy(void *, const void *, unsigned), *memset(void *, int, unsigned);
#endif
#ifdef C2R_PORT
extern int MC_fsRemove(const char *, int);
#else
extern int sprintf(char *, const char *, ...), MC_fsRemove(const char *, int);
#endif
extern void setSaveDataindex(int);
int GetItemSlotPos(int item) {
    int bag = 0;
    int index;
    do {
        int count = Xion.bytes[0x87fd + bag];
        int slot;
        for (slot = 0; slot < count; slot++) {
            index = slot + bag * 25;
            if (item == index * 276 + (intptr_t)Xion.bytes + 48) {
                goto found;
            }
        }
        bag++;
    } while (bag != 5);
    index = -1;
found:
    return index;
}
int QuestInvenCheck(int slot) {
    int idle = GetIdleSlotCount();
    unsigned kind = Quest.bytes[slot * 528 + 32];
    if (kind - 1 < 33 || kind - 50 < 2) {
        return idle > 0;
    }
    if (kind == 52) {
        if (idle > 2) {
            return 1;
        }
    } else {
        if (kind != 53) {
            return 1;
        }
        if (idle > 3) {
            return 1;
        }
    }
    return 0;
}
void SquestShift(void) {
    intptr_t row = (intptr_t)Quest.bytes + 1056;
    intptr_t end = (intptr_t)Quest.bytes + 4224;
    do {
        if (*(unsigned short *)(row - 516) == 65535) {
            memcpy((void *)(row - 528), (void *)row, 528);
            memset((void *)row, 0, 528);
            *(unsigned short *)(row + 12) = 65535;
        }
        row += 528;
    } while (row != end);
}
void getNPCJobName(char *out, int kind, int number) {
    if (getNPCIndex(kind, number) < 0) {
        strcpy(out, "0");
    } else {
        intptr_t base = (intptr_t)NPCkind;
        intptr_t row = base + getNPCIndex(kind, number) * 88;
        strcpy(out, (char *)(row + 47));
    }
}
int DeleteData(int slot) {
    char *path = TEMPchar.text;
    sprintf(path, "save%d.dat", slot);
    MC_fsRemove(path, 1);
    setSaveDataindex(0);
    return 1;
}
