#include "../include/effects.h"
/* Effect frame advancement. */





/* StateGoEffectSet 0x32a8c, 112 bytes */
int StateGoEffectSet(void) {
    unsigned char *frames = EffectSet.frames;
    int i;
    unsigned char marker = 255;
    int changed = 0;
    for (i = 0; i < 20; i++) {
        unsigned char age = EffSet.records[i].frame;
        unsigned char extra;
        if ((signed char)age >= 0) {
            EffSet.records[i].frame = (unsigned char)(age + 1);
            changed = 1;
        }
        extra = EffSet.records[i].delay;
        if (extra) {
            extra = (unsigned char)(extra - 1);
            EffSet.records[i].delay = extra;
            if (!extra) {
                EffSet.records[i].frame = extra;
            }
        } else {
            int limit = frames[EffSet.records[i].kind] - 1;
            if ((signed char)EffSet.records[i].frame >= limit) {
                unsigned char mode = EffSet.records[i].repeat;
                if (mode == 255) {
                    EffSet.records[i].frame = extra;
                } else if (!mode) {
                    EffSet.records[i].frame = marker;
                } else {
                    EffSet.records[i].repeat = (unsigned char)(mode - 1);
                    EffSet.records[i].frame = extra;
                }
            }
        }
    }
    return changed;
}
