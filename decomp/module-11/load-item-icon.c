#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/file-state.h"
#include "../include/file.h"
#include "../include/item.h"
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

/* LoadItemIcon 0x4a938, 260 bytes: decode icons for a window of item rows. */
void LoadItemIcon(const Item *items, int count, int first) {
    int entryCount;
    int size;
    int offset;
    int slot;
    int iconIndex;
    for (iconIndex = 0; iconIndex < 25; iconIndex++) {
        ImageFree(&I_Icon[iconIndex]);
    }
    FileOpen("image/icon.dat", 1);
    FileRead(&entryCount, 4);
    InData = MC_knlAlloc(entryCount * 8);
    FileRead(getDPtr(InData), entryCount * 8);
    for (slot = 0; slot < count; slot++) {
        Image24 *image = &I_Icon[slot];
        const Item *item = &items[first + slot];
        if (item->icon <= 1100 && item->kind != 0) {
            memcpy(&size, (unsigned char *)getDPtr(InData) + item->icon * 8, 4);
            memcpy(&offset, (unsigned char *)getDPtr(InData) + item->icon * 8 + 4, 4);
            if (size > 0) {
                WMI_Decode(FilePoint.data + (offset + FilePos), size, &image->pixels,
                           &image->palette, &image->width, &image->height);
            }
        }
    }
    MC_knlFree(InData);
    FileClose();
}
