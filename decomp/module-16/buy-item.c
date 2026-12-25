#include "../include/derivative.h"
#include "../include/selected-items.h"
#include "../include/item.h"
/* Inventory and map gameplay helpers, original symbols below. */

_Static_assert(sizeof(struct Item) == 276, "inventory item stride");
_Static_assert(__builtin_offsetof(struct Item, kind) == 260, "inventory item kind offset");

extern int GetGold(void);
extern void CallPopup(int kind, int first, int second);



/* BuyItem (0x77238), called by shop selection. */
/* BuyItem 0x77238, 64 bytes */
void BuyItem(void) {
    unsigned kind = pSelectedItem.items[0]->kind;
    if (kind - 1U <= 30) {
        if (GetGold() >= pSelectedItem.items[0]->signedPrice) CallPopup(6, 0, 0);
        else CallPopup(7, 0, 0);
    } else if (kind <= 33) {
        CallPopup(130, 1, 0);
    }
}

/* GetDerivativeCount (0x7a27c), called by map object queries. */
_Static_assert(sizeof(DerivativeRecord) == 38, "map derivative stride");
_Static_assert(__builtin_offsetof(DerivativeRecord, active) == 28, "map derivative active offset");

/* GetDerivativeCount 0x7a27c, 64 bytes */
int GetDerivativeCount(int kind, int variant) {
    int index;
    int count = 0;
    for (index = 0; index < 20; index++) {
        DerivativeRecord *row = &gDerivative.records[index];
        if (row->active > 0 && row->kind == kind)
            count += row->variant == variant;
    }
    return count;
}
