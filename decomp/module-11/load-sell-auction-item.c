#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/item-tables.h"
#include "../include/player.h"

#ifndef C2R_PORT
extern void *memset(void *, int, unsigned);
#endif
extern int IsExistItem(const Item *), IsEquipedItem(int);

/* LoadSellAuctionItem (0x50f50): enumerate the auction's eligible inventory. */
int LoadSellAuctionItem(int page) {
    Player *character;
    int bag;
    int count = 0;
    memset(TargetItemNumber, 255, 25);
    character = &Xion.record;
    for (bag = 0; bag < 5; bag++) {
        unsigned char *capacity = &character->bagCapacity[bag];
        int slot;
        for (slot = 0; slot < *capacity; slot++) {
            int index = slot + bag * 25;
            if (IsExistItem(&character->items[index]) && IsEquipedItem(index) != 1 &&
                character->items[index].level < 251) {
                if ((character->items[index].grade < 8 || character->items[index].kind < 32) &&
                    (character->items[index].kind < 32 || !(character->items[index].flags & 0x20)) &&
                    ((unsigned)(character->items[index].kind - 1) > 30 ||
                     character->items[index].grade < 6)) {
                    if (count >= page * 5 && page * 5 + 14 >= count) {
                        TargetItemNumber[count - page * 5] = (unsigned char)(bag * 25) + slot;
                    }
                    count++;
                }
            }
        }
    }
    return count;
}
