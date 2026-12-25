#include "../include/event-state.h"
#include "../include/dungeon.h"
extern unsigned char PopupStr[];
extern int    gNetData[];
extern void SetDungeonRoomClear(int, int), QuestValCheck_DungeonClear(int);
extern void CheckTitleName(unsigned kind, unsigned variant, int amount);
extern void SetDungeonTetleportTag(int);
extern void CallPopup(int kind, int first, int second);
extern void getMapName(void *, int), NetRequest(int, int, int);
extern int GetDungeonTetleportTag(int);
/* OperateDungeon 0x2b288, 276 bytes */
void OperateDungeon(void) {
    Dungeon *dungeon = &MyDungeon;
    if (!dungeon->active) {
        return;
    }
    if (dungeon->enemiesDead == dungeon->enemyTotal) {
        SetDungeonRoomClear(dungeon->roomX, dungeon->roomY);
    }
    if (dungeon->bossesDead == dungeon->bossTotal && dungeon->cleared != 1) {
        unsigned char kind = dungeon->index;
        dungeon->cleared = 1;
        dungeon->clearTimer = 0;
        QuestValCheck_DungeonClear(kind);
        CheckTitleName(5, 0, 1);
        if (!GetDungeonTetleportTag(dungeon->index)) {
            unsigned char map;
            SetDungeonTetleportTag(dungeon->index);
            CallPopup(190, dungeon->index, 0);
            map = dungeon->index;
            getMapName(PopupStr, map + 1100);
        }
    }
    if (dungeon->cleared == 1) {
        if (++dungeon->clearTimer == 100) {
            nEventVal = 61;
            nEventVal_D = dungeon->mode + 1;
            nEventFlag = 1;
            if (dungeon->mode) {
                gNetData[8] = dungeon->timer;
                gNetData[5] = dungeon->index;
                gNetData[6] = dungeon->mode;
                NetRequest(15, 0, 0);
            } else {
                CallPopup(203, 0, 0);
            }
        }
    } else {
        ++dungeon->timer;
    }
}
