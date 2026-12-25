#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif


typedef struct SaveLevel {
    unsigned char bytes[2];
} SaveLevel;

typedef struct SaveSlot {
    unsigned long long timestamp;
    unsigned char job;
    unsigned char unk_9;
    SaveLevel level;
    unsigned unk_c;
} SaveSlot;

typedef struct SavePrefix {
    unsigned char sizeBytes[4];
    unsigned char timestampBytes[8];
    unsigned char info[3]; /* job, weapon kind, unk_e */
    SaveLevel level;
    unsigned char payload[83];
} SavePrefix;

_Static_assert(sizeof(SaveSlot) == 16, "save index stride");
_Static_assert(__builtin_offsetof(SaveSlot, level) == 10, "save index level");
_Static_assert(sizeof(SavePrefix) == 100, "save prefix read");
_Static_assert(__builtin_offsetof(SavePrefix, level) == 15, "serialized level");

extern SaveSlot GameData[6];
#ifndef C2R_PORT
extern void *memset(void *, int, unsigned);
extern void *memcpy(void *, const void *, unsigned);
extern int sprintf(char *, const char *, ...);
#endif
extern intptr_t MC_fsOpen(const char *, int, int);
extern _Bool IsCorrectFilePointer(intptr_t value);
extern int MC_fsRead(intptr_t , void *, unsigned);
extern int MC_fsClose(intptr_t );
extern int GetMaxSaveDataSlot(void);

/* setSaveDataindex 0x20d70: collect save previews and choose a vacant or newest slot. */
int setSaveDataindex(int latest)
{
    SaveSlot *slot;
    int i;              /* scan counter; the slot-count API is signed */
    unsigned index;     /* save-slot number, unsigned like the two results */
    unsigned newest;
    unsigned long long newestTime;
    unsigned first;
    slot = GameData;
    memset(GameData, 0, sizeof(GameData));
    newestTime = 0;
    newest = 0;
    first = 10000;
    index = 0;
    for (i = 0; i < GetMaxSaveDataSlot(); i++, index++, slot++) {
        char path[20];
        SavePrefix header;
        unsigned char *info;
        memset(&header, 0, sizeof(header));
        sprintf(path, "save%d.dat", index);
        intptr_t file = MC_fsOpen(path, 1, 1);
        if (!IsCorrectFilePointer(file)) {
            if (first == 10000)
                first = index;
        } else {
            MC_fsRead(file, &header, sizeof(header));
            MC_fsClose(file);
            memcpy(&slot->timestamp, header.timestampBytes, 8);
            info = header.info;
            slot->job = info[0];
            slot->unk_9 = info[2];
            slot->level = header.level;
            if (slot->timestamp > newestTime) {
                newestTime = slot->timestamp;
                newest = index;
            }
        }
    }
    int selected;
    int maximum;
    if (latest == 0) {
        maximum = GetMaxSaveDataSlot();
        selected = first;
    } else {
        maximum = GetMaxSaveDataSlot();
        selected = newest;
    }
    if (maximum <= selected)
        selected = GetMaxSaveDataSlot() - 1;
    return selected;
}
