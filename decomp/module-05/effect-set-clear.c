#include "../include/effects.h"

void EffectSetClear(void) {
    int i;
    for (i = 0; i < 20; i++) {
        EffSet.records[i].frame = 255;
        EffSet.records[i].repeat = 0;
        EffSet.records[i].delay = 0;
    }
}
