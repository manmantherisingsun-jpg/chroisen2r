#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/file.h"
#include "../include/text.h"
#include "../include/runtime-globals.h"
/* LoadEnemyKindA (0x31070), LoadHairStyle (0x96d90): shared asset startup. */
#include "../include/image.h"
/* The barber hairstyles, read as PartImage records by DrawHairStyle and FreeHairStyle. */
extern PartImage I_HairCut[6];



extern _Bool FileOpen(const char *path, int mode);
extern void FileClose(void);
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned);
extern int sprintf(char *, const char *, ...);
#endif
extern void IndexedImageLoad(void *, const char *, int);
/* LoadEnemyKindA 0x31070, 56 bytes */
void LoadEnemyKindA(void) {
    FileOpen("data/enmkinda.dat", 1);
    memcpy(EnemyKindData, FilePoint.data + 3, 1950);
    FileClose();
}
/* LoadHairStyle 0x96d90, 64 bytes */
void LoadHairStyle(void) {
    int i;
    char *path = TEMPchar.text;
    for (i = 0; i < 6; i++) {
        sprintf(path, "image/000%02d.dat", i);
        IndexedImageLoad(I_HairCut + i, path, 0);
    }
}
