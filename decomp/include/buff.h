#ifndef MATCHING_BUFF_H
#define MATCHING_BUFF_H

#include "primitive.h"

typedef struct BuffRecord {
    union {
        struct {
            unsigned short duration;
            unsigned short remaining;
            unsigned short values[3];
            unsigned short icon;
        };
        unsigned short fields[6];
        short signedFields[6];
    };
    union {
        struct {
            Byte kinds[3];
            Byte tooltip;
        };
        Byte tail[4];
    };
} BuffRecord;

typedef struct BuffBank {
    BuffRecord records[6];
} BuffBank;

typedef struct ItemCooldown {
    union {
        unsigned short cooldown;
        short signedCooldown;
    };
    unsigned short totalCooldown;       /* cooldown total (SetItemCoolTime copies the start value) */
} ItemCooldown;

typedef struct ItemCooldownBank {
    ItemCooldown records[4];
} ItemCooldownBank;

_Static_assert(sizeof(BuffRecord) == 16, "buff stride");
_Static_assert(__builtin_offsetof(BuffRecord, remaining) == 2, "buff remaining time");
_Static_assert(__builtin_offsetof(BuffRecord, values) == 4, "buff values");
_Static_assert(__builtin_offsetof(BuffRecord, icon) == 10, "buff icon");
_Static_assert(__builtin_offsetof(BuffRecord, kinds) == 12, "buff kinds");
_Static_assert(__builtin_offsetof(BuffRecord, tooltip) == 15, "buff tooltip control");
_Static_assert(sizeof(BuffBank) == 96, "buff bank");
_Static_assert(sizeof(ItemCooldown) == 4, "item cooldown stride");
_Static_assert(sizeof(ItemCooldownBank) == 16, "item cooldown bank");

extern BuffBank Buff;
extern ItemCooldownBank ItemCoolTime;

#endif
