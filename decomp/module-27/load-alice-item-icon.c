#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/file-state.h"
#include "../include/file.h"
#include "../include/item.h"
#include "../include/image.h"
#include "../include/item-icon-state.h"

extern Item AliceItem[4];
extern Image24 I_AliceBuffItem[4];

extern _Bool FileOpen(const char *path, int mode);
extern int FileRead(void *, unsigned);
extern void FileClose(void), ImageFree(void *), MC_knlFree(intptr_t);
extern intptr_t MC_knlAlloc(unsigned);
#ifdef C2R_PORT
extern void *getDPtr(intptr_t);
#else
extern void *getDPtr(intptr_t), *memcpy(void *, const void *, unsigned);
#endif
extern int WMI_Decode(unsigned char *, int, void *, void *, void *, void *);

/* LoadAliceItemIcon 0x936d8, 272 bytes: decode the four Alice buff item icons. */
void LoadAliceItemIcon(void) {
    int size;
    int offset;
    int entryCount;
    int slot;
    for (slot = 0; slot < 4; slot++) {
        ImageFree(&I_AliceBuffItem[slot]);
    }
    FileOpen("image/icon.dat", 1);
    FileRead(&entryCount, 4);
    InData = MC_knlAlloc(entryCount * 8);
    FileRead(getDPtr(InData), entryCount * 8);
    for (slot = 0; slot < 4; slot++) {
        Image24 *image = &I_AliceBuffItem[slot];
        if (AliceItem[slot].kind != 0 && AliceItem[slot].icon <= 1100) {
            memcpy(&size, (unsigned char *)getDPtr(InData) + AliceItem[slot].icon * 8, 4);
            memcpy(&offset, (unsigned char *)getDPtr(InData) + AliceItem[slot].icon * 8 + 4, 4);
            if (size > 0) {
                WMI_Decode(FilePoint.data + (offset + FilePos), size, &image->pixels,
                           &image->palette, &image->width, &image->height);
            }
        }
    }
    MC_knlFree(InData);
    FileClose();
}
