#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/buff.h"
#include "../include/file-state.h"
#include "../include/file.h"
#include "../include/image.h"
#include "../include/item-icon-state.h"

extern int FileOpen(const char *, int), FileRead(void *, unsigned);
extern void FileClose(void), ImageFree(void *), MC_knlFree(intptr_t);
extern intptr_t MC_knlAlloc(unsigned);
#ifdef C2R_PORT
extern void *getDPtr(intptr_t);
#else
extern void *getDPtr(intptr_t), *memcpy(void *, const void *, unsigned);
#endif
extern int WMI_Decode(unsigned char *, int, void *, void *, void *, void *);

/* LoadBuffImage 0x92f84, 436 bytes: item icons, then skill icons, for the six buffs. */
void LoadBuffImage(void) {
    int size;
    int offset;
    int entryCount;
    int slot;
    for (slot = 0; slot < 6; slot++) {
        ImageFree(&I_BUFF[slot]);
    }
    FileOpen("image/icon.dat", 1);
    FileRead(&entryCount, 4);
    InData = MC_knlAlloc(entryCount * 8);
    FileRead(getDPtr(InData), entryCount * 8);
    for (slot = 0; slot < 6; slot++) {
        Image24 *image = &I_BUFF[slot];
        if (Buff.records[slot].icon <= 1100 && Buff.records[slot].remaining != 0) {
            memcpy(&size, (unsigned char *)getDPtr(InData) + Buff.records[slot].icon * 8, 4);
            memcpy(&offset, (unsigned char *)getDPtr(InData) + Buff.records[slot].icon * 8 + 4, 4);
            if (size > 0) {
                WMI_Decode(FilePoint.data + (offset + FilePos), size, &image->pixels,
                           &image->palette, &image->width, &image->height);
            }
        }
    }
    MC_knlFree(InData);
    FileClose();
    FileOpen("image/skilicon.dat", 1);
    FileRead(&entryCount, 4);
    InData = MC_knlAlloc(entryCount * 8);
    FileRead(getDPtr(InData), entryCount * 8);
    for (slot = 0; slot < 6; slot++) {
        Image24 *image = &I_BUFF[slot];
        if ((unsigned short)(Buff.records[slot].icon - 10000) <= 1000) {
            memcpy(&size, (unsigned char *)getDPtr(InData) + (Buff.records[slot].icon - 10000) * 8, 4);
            memcpy(&offset, (unsigned char *)getDPtr(InData) + (Buff.records[slot].icon - 10000) * 8 + 4, 4);
            if (size > 0) {
                WMI_Decode(FilePoint.data + (offset + FilePos), size, &image->pixels,
                           &image->palette, &image->width, &image->height);
            }
        }
    }
    MC_knlFree(InData);
    FileClose();
}
