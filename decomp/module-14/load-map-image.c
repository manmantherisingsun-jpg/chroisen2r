#include "../include/image.h"
#include "../include/map.h"
#ifdef C2R_PORT
#include <stdio.h>
#endif

/* LoadMapImage (0x64348), refreshes resource banks during map transitions. */
extern Image24 I_BG[], I_OBJ[], I_ALPHAOBJtemp[];
extern void FreePackedImage(void *, int), PackedImageLoad(void *, const char *, int);
extern void PackedAlphaImageLoad(void *, const char *, int);
#ifndef C2R_PORT
extern int sprintf(char *, const char *, ...);
#endif
/* LoadMapImage 0x64348, 524 bytes */
void LoadMapImage(Map *next, Map *previous) {
    char path[100];
    if (previous->imageSets[0] != next->imageSets[0] && next->imageSets[0] != 255) {
        FreePackedImage(I_BG, 120);
        sprintf(path, "image/bg%02d.dat", next->imageSets[0]);
        PackedImageLoad(I_BG, path, 120);
    }
    if (previous->imageSets[1] != next->imageSets[1] && next->imageSets[1] != 255) {
        FreePackedImage(I_BG + 120, 120);
        sprintf(path, "image/bg%02d.dat", next->imageSets[1]);
        PackedImageLoad(I_BG + 120, path, 120);
    }
    if (previous->imageSets[3] != next->imageSets[3] && next->imageSets[3] != 255) {
        FreePackedImage(I_OBJ, 120);
        sprintf(path, "image/obj%02d.dat", next->imageSets[3]);
        PackedImageLoad(I_OBJ, path, 120);
    }
    if (previous->imageSets[4] != next->imageSets[4] && next->imageSets[4] != 255) {
        FreePackedImage(I_OBJ + 120, 80);
        sprintf(path, "image/obj%02d.dat", next->imageSets[4]);
        PackedImageLoad(I_OBJ + 120, path, 80);
    }
    if (previous->imageSets[5] != next->imageSets[5] && next->imageSets[5] != 255) {
        FreePackedImage(I_OBJ + 200, 54);
        sprintf(path, "image/obj%02d.dat", next->imageSets[5]);
        PackedImageLoad(I_OBJ + 200, path, 54);
    }
    if (previous->imageSets[6] != next->imageSets[6] && next->imageSets[6] != 255) {
        FreePackedImage(I_ALPHAOBJtemp, 120);
        sprintf(path, "image/aobj%02d.dat", next->imageSets[6]);
        PackedAlphaImageLoad(I_ALPHAOBJtemp, path, 120);
    }
    if (previous->imageSets[7] != next->imageSets[7] && next->imageSets[7] != 255) {
        FreePackedImage(I_ALPHAOBJtemp + 120, 120);
        sprintf(path, "image/aobj%02d.dat", next->imageSets[7]);
        PackedAlphaImageLoad(I_ALPHAOBJtemp + 120, path, 120);
    }
}
