#ifdef C2R_PORT
#include <stdio.h>
#endif

#include "../include/file-state.h"
#include "../include/file.h"
#include "../include/text.h"
#include "../include/item-globals.h"
#include "../include/image.h"
/* Helpers below 0x58000:
   EffectLoadall 0x161d0,
   LoadimgData 0x450d0, IndexedImageLoad 0x45110,
   (GetCashEquipKindNumber 0x4f9c4 and LoadSetItemEff 0x4f018 live in their own units). */


extern Image24 I_Effect[];
#ifndef C2R_PORT
extern int sprintf(char *, const char *, ...);
#endif
extern void ImageLoad(Image24 *, char *);

/* EffectLoadall 0x161d0, 60 bytes */
void EffectLoadall(void) {
    int index = 0;
    do {
        sprintf(TEMPchar.text, "effect/%03d.dat", index);
        ImageLoad(&I_Effect[index], TEMPchar.text);
        index++;
    } while (index != 30);
}

extern int FileOpen(const char *, int);
extern void FileClose(void);


extern void WMI_Decode(unsigned char *, int, void *, void *, void *, void *);

/* LoadimgData 0x450d0, 64 bytes */
void LoadimgData(Image24 *image, char *path) {
    if (FileOpen(path, 1) > 0) {
        WMI_Decode(FilePoint.data, FileSize, &image->pixels, &image->palette, &image->unsignedWidth, &image->unsignedHeight);
        FileClose();
    }
}

extern void WMI_Decode_indexed(unsigned char *, int, void *, void *, void *, int, void *, void *);

/* IndexedImageLoad 0x45110, 80 bytes */
void IndexedImageLoad(PartImage *image, char *path, int flag) {
    if (FileOpen(path, 1) > 0) {
        WMI_Decode_indexed(FilePoint.data, FileSize, &image->partCount, &image->frames, &image->palette, flag & 255,
                           &image->widths, &image->heights);
        FileClose();
    }
}
