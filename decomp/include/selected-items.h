#ifndef MATCHING_SELECTED_ITEMS_H
#define MATCHING_SELECTED_ITEMS_H

#include "item.h"

typedef struct SelectedItemBank {
    Item *items[9];
} SelectedItemBank;

#ifndef C2R_PORT
_Static_assert(sizeof(SelectedItemBank) == 36, "selected item pointer bank");
#endif

extern SelectedItemBank pSelectedItem;

#endif
