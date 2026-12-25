#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/enemy-town.h"
#include "../include/dungeon.h"
#include "../include/entity.h"
#include "../include/player.h"

#define DIRECTION_NONE (-1)     /* CurrentDirect / queued direction: no pad direction held */
#define MENU_FIELD 2            /* GetMenuStateVal(0) while walking the field */
#define AI_STATE_IDLE 0
#define AI_STATE_DOWN 3
#define AI_STATE_GUARD 4
#define AI_STATE_GUARD_BROKEN 35
#define AI_STATE_DEAD 50

extern signed char CurrentDirect;
extern int GetAIState(int), GetMenuStateVal(int);
extern void SetMotionState(int, int), SetEntityMotionFrame(int, int), InputDirect(int, int);
extern void EnemyDeadIndungeon(int);
#ifndef C2R_PORT
extern void *memset(void *, int, unsigned);
#endif

/* SetAIState 0x35220, 348 bytes: switch an entity to a new AI state. */
int SetAIState(int index, int state)
{
    int previous = GetAIState(index);

    if (gEntity.entities[index].type == 0) {
        SetMotionState(index, state);
        state %= 40;
    }
    if (Xion.record.unk_8840[0] != 255 && index == 0) {
        gEntity.entities[0].facing = Xion.record.unk_8840[0];
        CurrentDirect = Xion.record.unk_8840[0];
        Xion.record.unk_8840[0] = 255;
    }
    gEntity.entities[index].aiState = state;
    SetEntityMotionFrame(0, index);
    if (state > 10 && index == 0)
        gEntity.entities[0].unk_1100 = 1;
    gEntity.entities[index].actionFrame = 0;
    if (state != AI_STATE_DOWN)
        gEntity.entities[index].seed = 0;
    switch (state) {
    case AI_STATE_IDLE:
        memset(gEntity.entities[index].controlQueue, 0, 7);
        if (CurrentDirect != DIRECTION_NONE && index == 0)
            InputDirect(1, CurrentDirect);
        break;
    case AI_STATE_DOWN:
        if (previous == AI_STATE_GUARD) {
            gEntity.entities[index].aiState = AI_STATE_GUARD_BROKEN;
            gEntity.entities[index].unsignedVelocity[0] <<= 1;
            gEntity.entities[index].unsignedVelocity[1] <<= 1;
        }
        break;
    case AI_STATE_DEAD:
        if (index != 0 && gEnemyTown.wave != 255 && GetMenuStateVal(0) == MENU_FIELD) {
            int killed = gEnemyTown.killed + 1;

            if (killed > gEnemyTown.total)
                killed = gEnemyTown.total;
            gEnemyTown.killed = killed;
        }
        if (MyDungeon.active == 1)
            EnemyDeadIndungeon(index);
        break;
    }
    return 0;
}
