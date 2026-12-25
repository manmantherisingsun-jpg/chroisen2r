#include "../include/player.h"
/* Further leaves at ELF >= 0x70000. Globals are the original symbols. */
extern int GetMenuStateVal(int);
extern void SetMenuStateVal(int, int);
extern void KeyTeleport(int);

extern int GetTouchArea(int x, int y);
extern void KeyXionDead(int);

/* TouchTeleport 0x77ea8, 38 bytes */
void TouchTeleport(int area) {
    if ((unsigned)area <= 6) {
        if (area == GetMenuStateVal(2))
            KeyTeleport(-5);
        else
            SetMenuStateVal(area, 2);
    }
}

/* IsEquipedItem 0x93170, 44 bytes */
int IsEquipedItem(unsigned id) {
    int slot = 0;
    do {
        if (Xion.record.equipment[slot] == id) return 1;
        slot++;
    } while (slot != 9);
    return 0;
}

/* TouchXionDead 0x935c4, 48 bytes */
void TouchXionDead(int x, int y) {
    unsigned area = (unsigned)GetTouchArea(x, y);
    if (area <= 3) {
        if (Xion.record.deathSelection == area)
            KeyXionDead(-5);
        else
            Xion.record.deathSelection = (unsigned char)area;
    }
}
