#include "../include/player.h"

extern int GetIdleSlotCount(void);
extern int GetItemCount(int kind, int number);

/* IsGrapable 0x5109c, 132 bytes: whether the graper option for this item kind accepts an item of the
   given level. Needs an idle slot and a nonzero GetItemCount(33, 224). */
int IsGrapable(int kind, int number, int level) {
    unsigned result = 0;
    if (!GetIdleSlotCount()) return 0;
    if (!GetItemCount(33, 224)) return 0;
    if (kind < 32)
        result = Xion.record.graper[0] && Xion.record.graper[0] <= level;
    else if (kind == 32 || (kind == 33 && number >= 180 && number < 192))
        result = Xion.record.graper[1] && Xion.record.graper[1] <= level;
    else if (kind == 33)
        result = Xion.record.graper[2] && Xion.record.graper[2] <= level;
    return result;
}
