#include "../include/port-integer.h"
#include "../include/options.h"
/* File and packed-image loaders below 0x58000:
   SaveOption 0x20ea4, LoadDefaultUI 0x298a8, LoadDungeonUI 0x2a9b8. */

extern intptr_t MC_fsOpen(const char *path, int mode, int extra);
extern void MC_fsClose(intptr_t file);
extern void MC_fsWrite(intptr_t file, const void *src, unsigned size);
extern int IsCorrectFilePointer(intptr_t file);

extern void PackedImageLoad(unsigned char *image, char *path, int limit);
extern unsigned char I_Default[];
extern unsigned char I_Default24[];
extern unsigned char I_Dungeon24[];
extern unsigned char I_Dungeon[];

/* SaveOption 0x20ea4, 56 bytes */
void SaveOption(void) {
    intptr_t file = MC_fsOpen("option.dat", 8, 1);
    if (IsCorrectFilePointer(file) != 0) {
        MC_fsWrite(file, MyOption.bytes, 0x96);
        MC_fsClose(file);
    }
}

/* LoadDefaultUI 0x298a8, 52 bytes */
void LoadDefaultUI(void) {
    PackedImageLoad(I_Default, "image/dfault.dat", 0x36);
    PackedImageLoad(I_Default24, "image/dfault24.dat", 100);
}

/* LoadDungeonUI 0x2a9b8, 52 bytes */
void LoadDungeonUI(void) {
    PackedImageLoad(I_Dungeon24, "image/dun24.dat", 10);
    PackedImageLoad(I_Dungeon, "image/DunBomul.dat", 3);
}
