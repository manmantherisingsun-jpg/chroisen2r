#include "../include/player.h"
/* TrashItemKind: remove matching inventory items, then compact the saved items. */

extern int GetItCount(void *);
extern void SetItCount(void *, int);
extern void GetTempSavedItem(void);

void TrashItemKind(unsigned kind, unsigned index, int count) {
    int i;
    for (i = 0; i < 5; i++) {
        int j;
        for (j = 0; j < Xion.record.bagCapacity[i]; j++) {
            int slot = i * 25 + j;
            if (Xion.record.items[slot].kind == kind && Xion.record.items[slot].number == index) {
                Item *item;
                if (kind < 0x20) {
                    Xion.record.items[slot].kind = 0;
                    GetTempSavedItem();
                    return;
                }
                item = &Xion.record.items[slot];
                if (GetItCount(item) >= count) {
                    SetItCount(item, GetItCount(item) - count);
                    if (GetItCount(item) != 0) return;
                    Xion.record.items[slot].kind = 0;
                    GetTempSavedItem();
                    return;
                }
                count -= GetItCount(item);
                Xion.record.items[slot].kind = 0;
                /* Remove the rest from the next matching stack. */
                TrashItemKind(kind, index, count);
                return;
            }
        }
    }
    GetTempSavedItem();
}
