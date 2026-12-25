#include "../include/map-move.h"
/* Dungeon room transitions. */
#include "../include/dungeon.h"

extern void Free(void *), MakeDungeon(void), MapMoveToDungeon(int, int, int);
extern void CallPopup(int kind, int first, int second);
extern int GetDungeonRoomKInd(int, int), GetDungeonRoomClear(int, int);

/* MapMoveDugeon 0x2b488, 240 bytes */
void MapMoveDugeon(int kind, int index) {
    Dungeon *dungeon = &MyDungeon;
    if (kind == 255) {
        int x;
        int y;
        Free(&dungeon->roomAllocation);
        dungeon->mode = index;
        MakeDungeon();
        for (x = 0; x < dungeon->width; x++) {
            for (y = 0; y < dungeon->height; y++) {
                if (GetDungeonRoomKInd(x, y) == 2) {
                    dungeon->roomX = x;
                    dungeon->roomY = y;
                    MapMoveToDungeon(x, y, dungeon->facing);
                    return;
                }
            }
        }
    } else {
        int room;
        int direction;
        if (!GetDungeonRoomClear(dungeon->roomX, dungeon->roomY)) {
            return;
        }
        room = GetDungeonRoomKInd(dungeon->roomX, dungeon->roomY);
        if (room == 2 && ((dungeon->facing + 2) & 3) == gMapMove.records[index].facing) {
            CallPopup(200, 0, 0);
            return;
        }
        direction = gMapMove.records[index].facing;
        switch (direction) {
        case 0:
            dungeon->roomY--;
            break;
        case 1:
            dungeon->roomX++;
            break;
        case 2:
            dungeon->roomY++;
            break;
        case 3:
            dungeon->roomX--;
            break;
        }
        MapMoveToDungeon(dungeon->roomX, dungeon->roomY, direction);
    }
}
