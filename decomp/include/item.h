#ifndef MATCHING_ITEM_H
#define MATCHING_ITEM_H

/* The five stat halfwords of an item; retail indexes them as an array. */
enum ItemStat {
    ITEM_STAT_PRIMARY,
    ITEM_STAT_SECONDARY,
    ITEM_STAT_DURATION,
    ITEM_STAT_BONUS_KIND,
    ITEM_STAT_BONUS_VALUE,
    ITEM_STAT_COUNT
};

typedef unsigned short ItemStatValues[ITEM_STAT_COUNT];

typedef struct ItemStatBytes {
    unsigned char primary[2];
    unsigned char secondary[2];
    unsigned char duration[2];
    unsigned char bonusKind[2];
    unsigned char bonusValue[2];
} ItemStatBytes;

typedef union ItemStats {
    ItemStatValues values;
    ItemStatBytes encoded;
} ItemStats;

typedef struct Item {
    union {
        unsigned price;
        int signedPrice;
        unsigned char priceBytes[4];
    };
    ItemStats stats;
    union {
        unsigned short icon;
        unsigned char iconBytes[2];
    };
    unsigned short costume;
    unsigned short level;
    char name[40];
    char description[200];
    unsigned char kind;
    unsigned char grade;
    unsigned char number;
    unsigned char strengthen;
    unsigned char options[3];
    unsigned char values[3];
    unsigned char prefix;
    unsigned char prefixValue;
    union {
        unsigned char countCode;
        signed char signedCountCode;
    };
    unsigned char flags;
    unsigned char unk_112[2];
} Item;

_Static_assert(sizeof(ItemStats) == 10, "item stat block");
_Static_assert(sizeof(Item) == 0x114, "item stride");
_Static_assert(__builtin_offsetof(Item, stats) == 4, "item primary stat");
_Static_assert(__builtin_offsetof(Item, icon) == 0xe, "item icon");
_Static_assert(__builtin_offsetof(Item, level) == 0x12, "item level");
_Static_assert(__builtin_offsetof(Item, name) == 0x14, "item name");
_Static_assert(__builtin_offsetof(Item, description) == 0x3c, "item description");
_Static_assert(__builtin_offsetof(Item, kind) == 0x104, "item kind");
_Static_assert(__builtin_offsetof(Item, grade) == 0x105, "item grade");
_Static_assert(__builtin_offsetof(Item, number) == 0x106, "item number");
_Static_assert(__builtin_offsetof(Item, strengthen) == 0x107, "item strengthen");
_Static_assert(__builtin_offsetof(Item, options) == 0x108, "item option kinds");
_Static_assert(__builtin_offsetof(Item, values) == 0x10b, "item option values");
_Static_assert(__builtin_offsetof(Item, countCode) == 0x110, "item count");
_Static_assert(__builtin_offsetof(Item, flags) == 0x111, "item flags");

#endif
