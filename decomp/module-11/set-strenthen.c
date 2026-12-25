#include "../include/player.h"

extern int GetItemSlotPos(const Item *item);
extern void CheckAchieve(int kind, int value);

/* SetStrenthen 0x4b7ec, 104 bytes */
void SetStrenthen(Item *destination, int delta) {
    int slot = GetItemSlotPos(destination);
    if (slot >= 0) {
        unsigned char strengthen;
        if (delta == 1) {
            /* The byte increment wraps before the cap is applied. */
            Xion.record.items[slot].strengthen++;
            if (Xion.record.items[slot].strengthen > 20) Xion.record.items[slot].strengthen = 20;
        } else {
            if (Xion.record.items[slot].strengthen + delta < 0) Xion.record.items[slot].strengthen = 0;
            else Xion.record.items[slot].strengthen += delta;
        }
        strengthen = Xion.record.items[slot].strengthen;
        destination->strengthen = strengthen;
        CheckAchieve(2, strengthen);
    }
}
