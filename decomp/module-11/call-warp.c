#include "../include/map.h"
#include "../include/world-state.h"
#include "../include/entity.h"
#include "../include/world-globals.h"





extern void LoadEntity(int slot, int kind, int number, int variant);
extern void SetEnemyStat(int slot, int level, int extra);
extern void getGenableRaandomPos(Map *map, int slot, int x, int y, int width, int height);

/* CallWarp 0x4b134, 164 bytes */
int CallWarp(void) {
    int x, y;

    if (gWarpCount != 0) {
        return 0;
    }
    LoadEntity(gEntityCount, 255, 74, 0);
    SetEnemyStat(gEntityCount, gEntity.entities[0].level, 0);
    x = (short)(gEntity.entities[0].x / 20) - 5;
    y = (short)(gEntity.entities[0].y / 20) - 5;
    getGenableRaandomPos(&cumap, gEntityCount, x, y, 10, 10);
    gEntityCount++;
    gWarpCount++;
    return 1;
}
