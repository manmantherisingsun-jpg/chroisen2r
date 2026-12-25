#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/item-banks.h"
#include "../include/event.h"
#include "../include/map.h"
#include "../include/event-state.h"
#include "../include/menu-state.h"
#include "../include/text.h"
#include "../include/player.h"
/* More PLT callers. Callees stay in other units. */
#ifndef C2R_PORT
extern void *memcpy(void *dst, const void *src, unsigned size);
extern void *memset(void *dst, int value, unsigned size);
extern char *strcpy(char *dst, const char *src);
#endif



extern int GetIdleSlotNum(void);
extern void SaveExInvenData(void);
extern void QuestValCheck_GetItemTotal(void);
extern void NPChasCompletingQuest(void);
extern int SaveData(int slot);

int FromExInven(int index) {
    int slot = GetIdleSlotNum();
    int stride = 138 << 1;
    int slot_bytes = slot * stride;
    int index_bytes = index * stride;
    memcpy(Xion.bytes + slot_bytes + 0x30, (unsigned char *)ExinvenData.records + index_bytes, (unsigned)stride);
    memset((unsigned char *)ExinvenData.records + index_bytes, 0, (unsigned)stride);
    SaveExInvenData();
    QuestValCheck_GetItemTotal();
    NPChasCompletingQuest();
    SaveData(SelectedSaveSlot);
    return 1;
}



void GetItemGradeName(char *dst, int grade) {
    const char *src;
    /* GCC 4.8 moves the second case to the end of the jump table. */
    switch (grade) {
    case 1:
        src = ppStr.text + 0x518b0;
        break;
    case 7:
        src = ppStr.text + 0x53020;
        break;
    case 2:
        src = ppStr.text + 0x51c98;
        break;
    case 3:
        src = ppStr.text + 0x52080;
        break;
    case 4:
        src = ppStr.text + 0x52468;
        break;
    case 5:
        src = ppStr.text + 0x52850;
        break;
    case 6:
        src = ppStr.text + 0x52c38;
        break;
    default:
        return;
    }
    strcpy(dst, src);
}

struct DialogSlot {
    int words[3];
};
extern struct DialogSlot pDialog[50];
/* ARMv5 splits the 32-bit store below into four byte stores unless the
   object is known to be 4-aligned. */

extern unsigned char DialogLine;

extern void Free(void *block);
extern void *Alloc(int size, void *owner);
extern int GetScreenSizeY(void);
extern void InitEventDialog(int index);

void resetEvent(int flag) {
    intptr_t base = (intptr_t)pDialog;
    int span = 151 << 2;
    intptr_t cursor = base + 4;
    intptr_t end = base + span;
    int zero = 0;
    do {
        if (*(void **)cursor) Free((void *)(cursor - 4));
        cursor += 12;
    } while (cursor != end);
    DESet.bytes[0x584] = (unsigned char)zero;
    DialogLine = (unsigned char)zero;
    Alloc(120, (void *)base);
    memset(*(void **)base, zero, 120);
    dialogpos = (unsigned char)zero;
    *(int *)DESet.bytes = GetScreenSizeY();
    if (flag == zero) {
        for (; zero != 85; zero++) InitEventDialog(zero);
    }
}



extern unsigned char DropItem[];
extern int WINE_RAND(int limit);

void AddDropItem(unsigned char *item, int x, int y) {
    int index = 0;
    int limit;
    int scaled;
    if (x <= 9) x = 10;
    scaled = cumap.width;
    scaled *= 20;
    limit = scaled - 9;
    if (limit <= x) x = scaled - 10;
    if (y <= 9) y = 10;
    scaled = cumap.height;
    scaled *= 20;
    limit = scaled - 9;
    if (limit <= y) y = scaled - 10;
    while (index != 15) {
        int offset = 54 * index;
        unsigned char *entry = DropItem + offset;
        if (entry[46] == 0) {
            entry[46] = item[46];
            entry[49] = item[49];
            entry[48] = item[48];
            memcpy(entry + 6, item + 6, 40);
            *(unsigned short *)(entry + 4) = (unsigned short)((250 << 1) - WINE_RAND(10));
            *(unsigned short *)(DropItem + offset) = (unsigned short)x;
            *(unsigned short *)(entry + 2) = (unsigned short)y;
            return;
        }
        index++;
    }
}
