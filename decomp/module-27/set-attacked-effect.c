#include "../include/port-integer.h"
/* Typed arrays retain the native per-slot index calculations. */
#include "../include/combat-feedback.h"

/* SetAttackedEffect (0x937e8), called by combat hit feedback. */
/* SetAttackedEffect 0x937e8, 52 bytes */
void SetAttackedEffect(int x, int y, int kind) {
    int index;
    for (index = 0; index < 10; index++) {
        int offset = index * 6;
        struct HitEffect *row = &atteff[index];
        if (row->age == 0) {
            row->age = 4;
            /* Keep the first field as an indexed store from the symbol. */
            *(short *)((uintptr_t)atteff + offset) = x;
            row->xy[1] = y;
            row->kind = kind;
            return;
        }
    }
}
