#include "../include/port-integer.h"
#include "../include/item-banks.h"
/* SetChroShopItemDetailData (0x55a74), expands shop recipe requirements. */

extern unsigned char *pChroItem;
extern void SetItCount(void *, int);
extern int getItemName(char *, int, int);
/* SetChroShopItemDetailData 0x55a74, 100 bytes */
void SetChroShopItemDetailData(int selected) {
    int i;
    unsigned char *item = &MartItem.records[0].kind;
    for (i = 0; i < 5; i++) {
        intptr_t base = (intptr_t)pChroItem + selected * 268;
        intptr_t field = base + i * 2;
        if (*(unsigned short *)(field + 4) != 0) {
            intptr_t destination = (intptr_t)item - 260;
            unsigned short amount;
            unsigned limit;
            base += i;
            item[0] = *(unsigned char *)(base + 16);
            item[2] = *(unsigned char *)(base + 21);
            amount = *(unsigned short *)(field + 4);
            limit = 255;
            if (amount < 255) {
                limit = amount;
            }
            SetItCount((void *)destination, limit);
            getItemName((char *)item - 240, item[0], item[2]);
        }
        item += 276;
    }
}
