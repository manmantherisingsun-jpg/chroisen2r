#include "../include/map.h"
#include "../include/dungeon.h"
#include "../include/entity.h"
/* Dungeon entry state. */





extern void LoadDungeon(int), LoadDungeonUI(void);

/*
================
SetDungeon
================
*/
void SetDungeon(int kind) {
    Dungeon *dungeon = &MyDungeon;
    unsigned char direction;
    unsigned char x;
    unsigned char y;
    dungeon->index = kind;
    dungeon->active = 1;
    dungeon->cleared = 0;
    dungeon->timer = 0;
    direction = gEntity.entities[0].facing;
    dungeon->facing = direction;
    dungeon->returnMap = cumap.id;
    x = gEntity.entities[0].x / 20;
    dungeon->returnX = x;
    y = gEntity.entities[0].y / 20;
    dungeon->returnY = y;
    switch (direction) {
    case 2:
        dungeon->returnY = y - 2;
        break;
    case 3:
        dungeon->returnX = x + 2;
        break;
    case 0:
        dungeon->returnY = y + 2;
        break;
    case 1:
        dungeon->returnX = x - 2;
        break;
    }
    LoadDungeon(kind);
    LoadDungeonUI();
}
