#include "../include/event.h"
#include "../include/dungeon.h"
#include "../include/map-move.h"
#include "../include/world-state.h"
#include "../include/entity.h"
#include "../include/player.h"
#include "../include/world-globals.h"










extern int  gMapMoveCount;
extern int is8Drect(unsigned direction, unsigned otherDirection);
extern int GetAIState(int);
extern int DungeonIn(int), GetPopup(void), IsMapBlock(int), IsAlertMap(int);
extern void CallPopup(int kind, int first, int second);
extern void MapMoveDugeon(int kind, int index);
extern void MakePatal(void);
extern void SetMapMovewithFade(int map, int a, int b, int c, int fade);
extern void SetMenuStateVal(int, int), SetAIState(int, int), QuestValCheck_Location(void);

/* Inferred conversion shared by the two signed pixel coordinates. */
static short MapTileCoordinate(short position)
{
    return position / 20;
}

/* MapMoveCheck */
void MapMoveCheck(int force)
{
    int x;
    int y;
    unsigned char direction;
    int index;
    x = MapTileCoordinate(gEntity.entities[0].x);
    y = MapTileCoordinate(gEntity.entities[0].y);
    direction = gEntity.entities[0].facing;
    if (DESet.record.blockMapExit == 1)
        return;
    if (arenatag && GetAIState(1) == 50) {
        arenatag++;
        if (arenatag == 50) {
            MakePatal();
            arenatag = 0;
        }
    }
    for (index = 0; index < gMapMoveCount; index++) {
        if (x >= gMapMove.records[index].x && y >= gMapMove.records[index].y && x <= gMapMove.records[index].x + gMapMove.records[index].width && y <= gMapMove.records[index].y + gMapMove.records[index].height &&
            Xion.record.fade < 1 && (GetAIState(0) == 1 || GetAIState(0) == 10 || force == 1) &&
            is8Drect(direction, gMapMove.records[index].facing)) {
            if (MyDungeon.active) {
                MapMoveDugeon(gEntity.entities[0].facing, index);
                return;
            }
            if (DungeonIn(index))
                return;
            if (!GetPopup()) {
                if (IsMapBlock(index)) {
                    Xion.record.event = gMapMove.records[index].gate + 300;
                    SetMenuStateVal(7, 0);
                } else {
                    if (IsAlertMap(index) == 1)
                        CallPopup(140, 0, 0);
                    else
                        SetMapMovewithFade(gMapMove.records[index].destination, gMapMove.records[index].destinationKind,
                            gMapMove.records[index].destinationX, gMapMove.records[index].destinationY, 5);
                }
            } else {
                NextMap = index;
            }
            SetAIState(0, 0);
            return;
        }
    }
    QuestValCheck_Location();
}
