#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/file-state.h"
#include "../include/file.h"
#include "../include/player.h"
#include "../include/image.h"

extern void *InData;
extern _Bool FileOpen(const char *path, int mode);
extern int FileRead(void *, unsigned);
extern void FileClose(void), ImageFree(void *), MC_knlFree(void *);
#ifdef C2R_PORT
extern void *MC_knlAlloc(unsigned), *getDPtr(void *);
#else
extern void *MC_knlAlloc(unsigned), *getDPtr(void *), *memcpy(void *, const void *, unsigned);
#endif
extern int WMI_Decode(unsigned char *, int, void *, void *, void *, void *);

/* LoadEquipIcon 0x4aa3c, 288 bytes. */
void LoadEquipIcon(void) {
    int count;
    int size;
    int offset;
    int index;
    Image24 *image;
    Player *character;
    for (index = 0; index < 9; index++) {
        ImageFree(&I_SelectedIcon[index]);
    }
    FileOpen("image/icon.dat", 1);
    FileRead(&count, 4);
    InData = MC_knlAlloc(count * 8);
    FileRead(getDPtr(InData), count * 8);
    character = &Xion.record;
    /* Retail clears nine images but decodes ten equipment slots. */
    for (index = 0; index < 10; index++) {
        image = &I_SelectedIcon[index];
        unsigned char *equipped = &character->equipment[index];
        if (*equipped != 255 && character->items[*equipped].icon <= 1100) {
            memcpy(&size, (unsigned char *)getDPtr(InData) + character->items[*equipped].icon * 8, 4);
            memcpy(&offset, (unsigned char *)getDPtr(InData) + character->items[*equipped].icon * 8 + 4, 4);
            if (size > 0) {
                WMI_Decode(FilePoint.data + (offset + FilePos), size, &image->pixels,
                           &image->palette, &image->width, &image->height);
            }
        }
    }
    MC_knlFree(InData);
    FileClose();
}
