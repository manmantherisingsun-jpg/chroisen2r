#include "../include/derivative.h"
#include "../include/map-move.h"
#include "../include/quest.h"
#include "../include/player.h"
#include "../include/item.h"
/* Small gameplay leaves: original ELF symbols below, called by world and item services. */



extern short TouchAreaRelease[3][8];

/* SetTouchAreaRelease0 (0x84f80), called when release rectangles reset. */
void SetTouchAreaRelease0(void) {
    int i;
    for (i = 0; i < 3; i++) {
        TouchAreaRelease[i][0] = 0;
        TouchAreaRelease[i][1] = 0;
        TouchAreaRelease[i][2] = 0;
        TouchAreaRelease[i][3] = 0;
    }
}

/* getWeaponKind (0x919cc), called by attack stat calculation. */
int getWeaponKind(int slot) {
    if (slot == 255) return 0;
    return Xion.record.items[slot].kind;
}

/* IsAlertMap (0x7da0c), called by boss alert selection. */
int IsAlertMap(int index) {
    unsigned kind = Quest.records[0].exitMap;
    if (!kind) return 0;
    return gMapMove.records[index].destination == kind;
}
