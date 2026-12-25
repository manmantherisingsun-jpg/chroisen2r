#ifdef C2R_PORT
#include <stdio.h>
#endif

#include "../include/text.h"
#include "../include/image.h"
#include "../include/runtime-globals.h"
/* EffectStackCheck (0x1620c), called by effect drawing to maintain the image cache. */
extern short I_EffectNum[30];
extern Image24 I_Effect[];

extern void ImageFree(void *);
extern void ImageLoad(void *, const char *);
#ifndef C2R_PORT
extern int sprintf(char *, const char *, ...);
#endif

/* EffectStackCheck 0x1620c, 232 bytes */
int EffectStackCheck(int effect) {
    int i;
    int slot;
    if (effect > 499) return -1;
    for (i = 0; i < 30; i++) {
        if (I_EffectHit[i] > 1) I_EffectHit[i]--;
    }
    for (i = 0; i < 30; i++) {
        if (I_EffectNum[i] == effect) {
            I_EffectHit[i] += 30;
            if (I_EffectHit[i] > 120) I_EffectHit[i] = 120;
            return i;
        }
    }
    for (slot = 0; slot < 30; slot++) {
        if (I_EffectNum[slot] == 10000) {
            I_EffectHit[slot] = 1;
            break;
        }
    }
    if (slot == 30) {
        int minimum = 10000;
        slot = -1;
        for (i = 0; i < 30; i++) {
            if (I_EffectHit[i] < minimum) {
                minimum = I_EffectHit[i];
                slot = i;
            }
        }
        I_EffectHit[slot] = 30;
    }
    I_EffectNum[slot] = effect;
    ImageFree(&I_Effect[slot]);
    sprintf(TEMPchar.text, "effect/%03d.dat", effect);
    ImageLoad(&I_Effect[slot], TEMPchar.text);
    return slot;
}
