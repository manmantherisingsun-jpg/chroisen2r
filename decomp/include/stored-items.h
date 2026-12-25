#ifndef MATCHING_STORED_ITEMS_H
#define MATCHING_STORED_ITEMS_H

#include "item.h"

enum { TEMP_SAVED_ITEM_CAPACITY = 10 };

extern Item TempSavedItem[TEMP_SAVED_ITEM_CAPACITY];
extern int tempsaveditemcount;

_Static_assert(sizeof(TempSavedItem) == 2760, "stored item bank extent");

#endif
