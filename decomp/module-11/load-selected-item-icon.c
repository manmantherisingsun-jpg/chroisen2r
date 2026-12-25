#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/file-state.h"
#include "../include/file.h"
#include "../include/item.h"
#include "../include/image.h"

extern void *InData;
extern _Bool FileOpen(const char *path, int mode);
extern int FileRead(void *, unsigned);
extern void FileClose(void);
extern void ImageFree(Image24 *);
extern void MC_knlFree(void *);
extern void *MC_knlAlloc(unsigned);
extern void *getDPtr(void *);
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned);
#endif
extern int WMI_Decode(unsigned char *, int, unsigned short **, unsigned short **, short *, short *);

/* LoadSelectedItemIcon (0x4ac68): icon.dat starts with a count of size/offset word pairs. */
void LoadSelectedItemIcon(Item **items, int maximum) {
    int count;
    int size;
    int offset;
    int index;
    int *table;
    for (index = 0; index < 9; index++) {
        ImageFree(&I_SelectedIcon[index]);
    }
    FileOpen("image/icon.dat", 1);
    FileRead(&count, 4);
    InData = MC_knlAlloc(count * 8);
    FileRead(getDPtr(InData), count * 8);
    for (index = 0; index < maximum; index++) {
        if (items[index] != 0) {
            table = getDPtr(InData);
            memcpy(&size, &table[items[index]->icon * 2], 4);
            table = getDPtr(InData);
            memcpy(&offset, &table[items[index]->icon * 2 + 1], 4);
            if (size > 0) {
                WMI_Decode(FilePoint.data + (offset + FilePos), size, &I_SelectedIcon[index].pixels,
                           &I_SelectedIcon[index].palette, &I_SelectedIcon[index].width,
                           &I_SelectedIcon[index].height);
            }
        }
    }
    MC_knlFree(InData);
    FileClose();
}
