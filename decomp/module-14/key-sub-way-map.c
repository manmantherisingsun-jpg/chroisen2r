#include "../include/world-map.h"
#include "../include/player.h"




extern void setWmapCurrent(int), SetMenuStateVal(int, int), SetSubWayMapLimit(void);
extern int GetHScreenSizeX(void), GetHScreenSizeY(void);

/* KeySubWayMap 0x66040, 288 bytes */
void KeySubWayMap(int key) {
    switch (key) {
    case -3: WMap.scrollX -= 80; break;
    case -1: WMap.scrollY -= 80; break;
    case 57: WMap.cellWidth += 5; WMap.cellHeight += 5; break;
    case -2: WMap.scrollY += 80; break;
    case -4: WMap.scrollX += 80; break;
    case -5:
        WMap.cellWidth = 100;
        WMap.cellHeight = 80;
        WMap.scrollX = WMap.column * 100 - 30 - GetHScreenSizeX();
        WMap.scrollY = WMap.row * WMap.cellHeight - 30 - GetHScreenSizeY();
        break;
    case 51: WMap.cellWidth -= 5; WMap.cellHeight -= 5; break;
    case -16: case 42: goto reset;
    default: return;
    }
    SetSubWayMapLimit();
    return;
reset:
    setWmapCurrent(0);
    Xion.record.minimapMode = 0;
    WMap.cellWidth = 100;
    WMap.cellHeight = 80;
    WMap.scrollX = WMap.column * 100 - 30 - GetHScreenSizeX();
    WMap.scrollY = WMap.row * WMap.cellHeight - 30 - GetHScreenSizeY();
    SetMenuStateVal(14, 0);
}
