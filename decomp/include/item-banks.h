#ifndef MATCHING_ITEM_BANKS_H
#define MATCHING_ITEM_BANKS_H

#include "item.h"
#include "primitive.h"

typedef struct ItemSelectionBank {
    Item records[5];
} ItemSelectionBank;

typedef struct MartItemBank {
    Item records[255];
} MartItemBank;

typedef struct ExtraInventoryBank {
    Item records[125];
} ExtraInventoryBank;

_Static_assert(sizeof(ItemSelectionBank) == 1380, "selected item bank");
_Static_assert(sizeof(MartItemBank) == 70380, "mart item bank");
_Static_assert(sizeof(ExtraInventoryBank) == 34500, "extra inventory bank");

extern ItemSelectionBank SelectItem;
extern MartItemBank MartItem;
extern ExtraInventoryBank ExinvenData;

#endif
