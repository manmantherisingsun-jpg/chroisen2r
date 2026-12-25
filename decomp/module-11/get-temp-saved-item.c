#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/player.h"
#include "../include/stored-items.h"

extern int GetIdleSlotCount(void), GetItCount(const Item *), getItemKind(unsigned,unsigned,int), GetMenuStateVal(int);
#ifndef C2R_PORT
extern void *memcpy(void *,const void *,unsigned), *memset(void *,int,unsigned);
#endif
extern void LoadItemIcon(const Item *,int,int), SetpSelectedItem(Item *), CallPopupFirst(int,int,int);
static int RestoreStoredItem(struct Item *item) {
    int kind = item->kind;
    int number = item->number;
    int quantity = GetItCount(item);
    return getItemKind(kind, number, quantity);
}
/* GetTempSavedItem 0x53c3c, 240 bytes */
void GetTempSavedItem(void) {
    int idle = GetIdleSlotCount();
    if (tempsaveditemcount < 0) tempsaveditemcount = 0;
    else if (tempsaveditemcount > TEMP_SAVED_ITEM_CAPACITY) tempsaveditemcount = TEMP_SAVED_ITEM_CAPACITY;
    int count = idle;
    if (idle > tempsaveditemcount) count = tempsaveditemcount;
    int i;
    for (i = 0; i < count; i++) {
        struct Item *item = TempSavedItem;
        RestoreStoredItem(item);
        /* The native shift loop reloads the count and increments the outer index. */
        while (tempsaveditemcount > 1) { memcpy(item, item + 1, sizeof(*item)); i++; }
        int last = tempsaveditemcount - 1;
        memset(&TempSavedItem[last], 0, sizeof(struct Item));
        tempsaveditemcount--;
    }
    if (count > 0) {
        int bag = GetMenuStateVal(2);
        int capacity = Xion.record.bagCapacity[bag];
        LoadItemIcon(Xion.record.items, capacity, GetMenuStateVal(2) * 25);
        int page = GetMenuStateVal(2);
        int slot = page * 25 + GetMenuStateVal(3);
        SetpSelectedItem(&Xion.record.items[slot]);
        CallPopupFirst(95,4,0);
    }
}
