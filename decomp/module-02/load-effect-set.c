#include "../include/effects.h"
/* LoadEffectSet (0x29530), called while loading shared effect assets. */



extern int FileOpen(const char *, int);
extern void FileClose(void), FileRead(void *, unsigned);
extern void *MC_knlAlloc(unsigned);
/* LoadEffectSet 0x29530, 300 bytes */
void LoadEffectSet(void) {
    int i;
    EffectSetRecord *effects = &EffectSet;
    FileOpen("data/effset.dat", 1);
    FileRead(effects, 2);
    effects->frames = MC_knlAlloc(effects->count);
    effects->parts = MC_knlAlloc(effects->count * sizeof *effects->parts);
    effects->data = MC_knlAlloc(effects->count * sizeof *effects->data);
    for (i = 0; i < effects->count; i++) {
        FileRead(effects->frames + i, 1);
        if (effects->frames[i] == 0) {
            effects->parts[i] = 0;
            effects->data[i] = 0;
        } else {
            int j;
            effects->parts[i] = MC_knlAlloc(effects->frames[i]);
            effects->data[i] = MC_knlAlloc(effects->frames[i] * sizeof *effects->data[i]);
            for (j = 0; j < effects->frames[i]; j++) {
                FileRead(effects->parts[i] + j, 1);
                if (effects->parts[i][j] == 0) {
                    effects->data[i][j] = 0;
                } else {
                    int k;
                    effects->data[i][j] = MC_knlAlloc(effects->parts[i][j] * 7);
                    for (k = 0; k < effects->parts[i][j]; k++) {
                        FileRead(&effects->data[i][j][k].image, 2);
                        FileRead(effects->data[i][j][k].position, 3);
                        FileRead(&effects->data[i][j][k].flags, 2);
                    }
                }
            }
        }
    }
    FileClose();
}
