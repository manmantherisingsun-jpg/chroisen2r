#include "../include/image.h"
#ifdef C2R_PORT
#include <stdio.h>
#endif

#include "../include/event.h"
#include "../include/text.h"
/* Illustration/face loaders. LoadIllust 0x407f8, LoadFace 0x4079c. */

extern Image24 I_Illust[];


extern void ImageFree(void *);
#ifndef C2R_PORT
extern int sprintf(char *, const char *, ...);
#endif
extern void LoadimgData(void *, char *);

/* LoadIllust 0x407f8, 60 bytes */
void LoadIllust(int id, int index) {
    Image24 *slot = &I_Illust[index];
    ImageFree(slot);
    sprintf(TEMPchar.text, "image/illust%02d.dat", id);
    LoadimgData(slot, TEMPchar.text);
}

/* LoadFace 0x4079c, 92 bytes */
void LoadFace(void) {
    if ((unsigned)(DESet.record.face - 1) <= 3) {
        ImageFree(&I_Illust[2]);
        sprintf(TEMPchar.text, "image/face%02d.dat", DESet.record.face);
        LoadimgData(&I_Illust[2], TEMPchar.text);
        DESet.record.previousFace = DESet.record.face;
    }
}
