#include "../include/event.h"
#include "../include/popup.h"

extern int GetMenuStateVal(int), GetMenuStateDepth(void);
int GetDpadFuncVal(int menu) {
    if (gPopup[0]) return 0x1c000;
    switch (menu) {
    case 11:
    case 12:
    case 20:
        return 0x1a000;
    case 9:
        if (GetMenuStateVal(0) == 9 && GetMenuStateVal(1) == 5 && GetMenuStateVal(2) == 3 && GetMenuStateDepth() == 3) return 0x1a000;
        return 0x1b000;
    case 10:
        return 0x18001;
    case 16:
        return 0xc000;
    case 13:
    case 14:
        return 0x4080;
    case 15:
        return 0x80;
    case 7:
        if (DESet.record.hideUI) return 0x40000;
    case 2:
    case 18:
    case 19:
        return 0x20f7f;
    case 3:
    case 6:
    case 21:
    case 22:
        return 0x1c000;
    default:
        return 0;
    }
}
