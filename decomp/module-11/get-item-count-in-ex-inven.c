#include "../include/item-banks.h"
#include "../include/options.h"

/* GetItemCountInExInven 0x5742c, 92 bytes */
int GetItemCountInExInven(unsigned int kind, unsigned int number)
{
    int bag = 0;
    int total = 0;
    int bags = MyOption.record.extraBags;
    for (; bag < bags; bag++) {
        int slot;
        for (slot = 0; slot < 25; slot++) {
            Item *item = &ExinvenData.records[bag * 25 + slot];
            if (kind == item->kind && number == item->number) {
                /* Retail adds this count with signed-byte extension. */
                total += item->signedCountCode;
            }
        }
    }
    return total;
}
