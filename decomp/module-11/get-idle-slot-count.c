#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/item-tables.h"
#include "../include/player.h"
#include "../include/menu-globals.h"
/* Guest ARM layouts used only by the isolated matcher. */

extern unsigned char *ptitleval;

extern int IsExistItem(const struct Item *item), GetItCount(const unsigned char *item);
#ifndef C2R_PORT
extern void *memset(void *, int, unsigned);
#endif

/* GetIdleSlotCount 0x51044, 88 bytes */
int GetIdleSlotCount(void) {
    int count = 0;
    int group = 0;
    do {
        int slot = 0;
        int base = group * 25;
        unsigned char *limit = &Xion.record.bagCapacity[group];
        /* The original reloads capacity after each item check. */
        while (slot < *limit) {
            struct Item *item = &Xion.record.items[base + slot];
            count += IsExistItem(item) == 0;
            slot++;
        }
        group++;
    } while (group != 5);
    return count;
}

/* GetItemCount 0x50318, 120 bytes */
int GetItemCount(unsigned kind, unsigned number) {
    int total = 0;
    int group = 0;
    do {
        int slot = 0;
        unsigned char *item = Xion.bytes + 0x30 + group * 0x114 * 25;

        while (slot < Xion.bytes[0x87fd + group]) {
            if (item[0x104] == kind && item[0x106] == number) total += GetItCount(item);
            item += 0x114;
            slot++;
        }
        group++;
    } while (group != 5);
    return total;
}

/* getTitleNameLevel 0x5f530, 80 bytes */
int getTitleNameLevel(unsigned title) {
    int limit = TitleCount;
    int index = 0;
    int level = 0;
    unsigned char *row = ptitleval;
    unsigned offset = (title + 0x4384) << 1;
    while (index < limit) {
        if (row[0] == title) {
            unsigned have = *(unsigned short *)(row + 2);
            unsigned need = *(unsigned short *)(Xion.bytes + offset);
            if (have > need) break;
            level += 1;
        }
        index += 1;
        row += 8;
    }
    return level;
}

/* LoadMagicGiveItem 0x4a56c, 156 bytes */
int LoadMagicGiveItem(int start) {
    int written = 0;
    int group = 0;
    memset(TargetItemNumber, 255, 25);
    do {
        unsigned char base = (unsigned char)(25 * group);
        unsigned char count = Xion.bytes[group + 0x87fd];
        int index = 0;
        while (index < count) {
            unsigned char kind = Xion.bytes[group * 0x1af4 + index * 0x114 + 0x134];
            if ((unsigned)(kind - 1) <= 25) {
                if (written >= start && written <= start + 4)
                    TargetItemNumber[written - start] = (unsigned char)(base + index);
                written++;
            }
            index++;
        }
        group++;
    } while (group != 5);
    return written;
}

/* LoadStrenthenItem 0x4a608, 156 bytes */
int LoadStrenthenItem(int start) {
    int written = 0;
    int group = 0;
    memset(TargetItemNumber, 255, 25);
    do {
        unsigned char base = (unsigned char)(25 * group);
        unsigned char count = Xion.bytes[group + 0x87fd];
        int index = 0;
        while (index < count) {
            unsigned char kind = Xion.bytes[group * 0x1af4 + index * 0x114 + 0x134];
            if ((unsigned)(kind - 1) <= 25) {
                if (written >= start && written <= start + 4)
                    TargetItemNumber[written - start] = (unsigned char)(base + index);
                written++;
            }
            index++;
        }
        group++;
    } while (group != 5);
    return written;
}

/* GetItemSlotNum 0x4b068, 116 bytes */
int GetItemSlotNum(unsigned kind, unsigned number) {
    int page = 0;
    do {
        unsigned char *item = Xion.bytes + 0x136 + page * 6900;
        int first = page * 25;
        int reverse = page * -25;
        int slot;
        for (slot = first; slot + reverse < Xion.bytes[0x87fd + page]; slot++) {
            if (item[-2] == kind && item[0] == number) return slot;
            item += 276;
        }
        page++;
    } while (page != 5);
    return -1;
}
