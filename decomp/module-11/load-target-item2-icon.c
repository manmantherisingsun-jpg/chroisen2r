#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/image.h"
#include "../include/item.h"
#include "../include/item-tables.h"
#include "../include/file-state.h"
#include "../include/file.h"
#include "../include/item-icon-state.h"

extern void ImageFree(Image24 *);
extern _Bool FileOpen(const char *path, int mode);
extern void FileRead(void *, int);
extern intptr_t MC_knlAlloc(int);
extern void MC_knlFree(intptr_t);
extern void *getDPtr(intptr_t);
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned);
#endif
extern void FileClose(void);
extern void WMI_Decode(const void *, int, unsigned short **, unsigned short **,
                       short *, short *);

struct IconDataEntry {
    int size;
    int offset;
};

_Static_assert(sizeof(struct IconDataEntry) == 8, "icon index entry");
_Static_assert(__builtin_offsetof(struct IconDataEntry, offset) == 4,
               "icon data offset");

/* LoadTargetItem2Icon (0x4af4c): decode the selected item icons. */
void LoadTargetItem2Icon(const Item *items, int count) {
    int entryCount;
    int size;
    int offset;
    int slot;
    int iconIndex;

    for (iconIndex = 10; iconIndex != 25; iconIndex++) {
        ImageFree(&I_Icon[iconIndex]);
    }
    FileOpen("image/icon.dat", 1);
    FileRead(&entryCount, 4);
    InData = MC_knlAlloc(entryCount * 8);
    FileRead(getDPtr(InData), entryCount * 8);
    for (slot = 0; slot < count; slot++) {
        Image24 *destination = &I_Icon[slot + 10];
        const unsigned char *selected = &TargetItemNumber2[slot];
        if (*selected != 255) {
            /* The handle exposes a byte buffer, so copy its serialized words. */
            unsigned char *entries = getDPtr(InData);
            memcpy(&size, entries + (items[*selected].icon * sizeof(struct IconDataEntry)), 4);
            entries = getDPtr(InData);
            memcpy(&offset, entries + (items[*selected].icon * sizeof(struct IconDataEntry) +
                                      __builtin_offsetof(struct IconDataEntry, offset)), 4);
            if (size > 0) {
                WMI_Decode(FilePoint.data + FilePos + offset, size,
                           &destination->pixels, &destination->palette,
                           &destination->width, &destination->height);
            }
        }
    }
    MC_knlFree(InData);
    FileClose();
}
