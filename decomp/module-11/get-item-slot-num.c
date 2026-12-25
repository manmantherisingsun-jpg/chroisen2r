#include "../include/player.h"

/* GetItemSlotNum (0x4b068): find a matching item across all five bags. */
int GetItemSlotNum(int kind, int number) {
    int bag, index;

    for (bag = 0; bag < 5; bag++)
        for (index = 0; index < Xion.record.bagCapacity[bag]; index++)
            if (Xion.record.items[bag * 25 + index].kind == kind &&
                Xion.record.items[bag * 25 + index].number == number)
                return bag * 25 + index;
    return -1;
}
