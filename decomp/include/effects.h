#ifndef MATCHING_EFFECTS_H
#define MATCHING_EFFECTS_H

#include "primitive.h"

typedef struct EffectSlot {
    short x;
    short y;
    short kind;
    Byte unk_6;
    Byte frame;
    Byte mode;
    Byte repeat;
    Byte delay;
} EffectSlot;

typedef struct EffectSlotBank {
    EffectSlot records[20];
} EffectSlotBank;

typedef struct EffectPart {
    unsigned short image;
    Byte position[3];
    unsigned short flags;
} __attribute__((packed)) EffectPart;

typedef struct EffectSetRecord {
    unsigned short count;
    Byte *frames;
    Byte **parts;
    EffectPart ***data;
} EffectSetRecord;

_Static_assert(sizeof(EffectSlot) == 12, "effect instance stride");
_Static_assert(sizeof(EffectSlotBank) == 240, "effect instance bank");
_Static_assert(__builtin_offsetof(EffectSlot, frame) == 7, "effect animation frame");
_Static_assert(__builtin_offsetof(EffectSlot, mode) == 8, "effect drawing mode");
_Static_assert(__builtin_offsetof(EffectSlot, repeat) == 9, "effect repetitions");
_Static_assert(__builtin_offsetof(EffectSlot, delay) == 10, "effect delay");
_Static_assert(sizeof(EffectPart) == 7, "effect file part stride");
#ifndef C2R_PORT
_Static_assert(sizeof(EffectSetRecord) == 16, "effect table owner");
_Static_assert(__builtin_offsetof(EffectSetRecord, frames) == 4, "effect frame counts");
_Static_assert(__builtin_offsetof(EffectSetRecord, parts) == 8, "effect part counts");
_Static_assert(__builtin_offsetof(EffectSetRecord, data) == 12, "effect part data");
#endif

extern EffectSlotBank EffSet;
extern EffectSetRecord EffectSet;

#endif
