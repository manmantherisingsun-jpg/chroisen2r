#include "../include/dungeon.h"
/* SetDungeonRoomMonster (0x2b094), called when entering an uncleared room. */

extern int GetDungeonRoomClear(int x, int y), GetDungeonRoomKInd(int, int);
extern int GetDungeonRoomEnemyCount(int, int);
extern int WINE_RAND(int);
/* SetDungeonRoomMonster 0x2b094, 396 bytes */
void SetDungeonRoomMonster(int x, int y) {
    int choices[3];
    int i;
    MyDungeon.enemiesDead = 0;
    MyDungeon.enemyTotal = 0;
    if (GetDungeonRoomClear(x, y) != 1) {
        switch (GetDungeonRoomKInd(x, y)) {
        case 1:
        case 2:
            MyDungeon.enemyTotal = GetDungeonRoomEnemyCount(x, y);
            choices[0] = WINE_RAND(5);
            choices[1] = WINE_RAND(5);
            choices[2] = WINE_RAND(5);
            for (i = 0; i < MyDungeon.enemyTotal; i++) {
                int kind = choices[WINE_RAND(2)];
                MyDungeon.spawns[i].kind = MyDungeon.enemyKinds[kind];
                MyDungeon.spawns[i].id = MyDungeon.enemyIds[kind];
                MyDungeon.spawns[i].entityKind = 3;
            }
            break;
        case 3: {
            unsigned char count = GetDungeonRoomEnemyCount(x, y);
            MyDungeon.enemyTotal = count;
            for (i = 0; i < count; i++) {
                MyDungeon.spawns[i].kind = 73;
                MyDungeon.spawns[i].id = 0;
                MyDungeon.spawns[i].entityKind = 8;
            }
            break;
        }
        case 5:
            MyDungeon.enemyTotal = GetDungeonRoomEnemyCount(x, y);
            choices[0] = WINE_RAND(5);
            choices[1] = WINE_RAND(5);
            for (i = 0; i < MyDungeon.enemyTotal; i++) {
                int kind = choices[WINE_RAND(1)];
                MyDungeon.spawns[i].kind = MyDungeon.enemyKinds[kind];
                MyDungeon.spawns[i].id = MyDungeon.enemyIds[kind];
                MyDungeon.spawns[i].entityKind = WINE_RAND(3) + 4;
            }
            break;
        case 4:
            MyDungeon.spawns[0].kind = MyDungeon.bossKind;
            MyDungeon.spawns[0].id = MyDungeon.bossId;
            MyDungeon.spawns[0].entityKind = 13;
            if (MyDungeon.secondBoss != 0) {
                MyDungeon.spawns[1].kind = MyDungeon.secondBoss;
                MyDungeon.spawns[1].id = MyDungeon.secondBossId;
                MyDungeon.spawns[1].entityKind = 13;
            }
            MyDungeon.enemyTotal = GetDungeonRoomEnemyCount(x, y);
            break;
        }
    }
}
