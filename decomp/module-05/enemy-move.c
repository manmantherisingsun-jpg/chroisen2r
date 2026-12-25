#include "../include/entity.h"
#include "../include/file.h"

#define MENU_FIELD 2            /* GetMenuStateVal(0) while walking the field */
#define ENTITY_TYPE_BOSS 13
#define AI_SUBSTATE_SLOW 7      /* SetAISubState kind 7 (SetAttack's last roll): half speed */

/* Allocation handle filled by LoadBossAIPattern: 165 bytes per pattern kind, three 55-byte rows. */
extern FileAllocation patterndata;
extern int GetMenuStateVal(int), GetAISubState(int);
extern void DecideCrossDirect(int, int, int);
extern int DistanceCheck(int, int, unsigned short, unsigned short);
extern int IsVisible(unsigned short, unsigned short, unsigned short, unsigned short);

/* EnemyMove 0x34c1c, 316 bytes: step an enemy toward (x, y). Returns 1 when it has arrived. */
int EnemyMove(int index, int x, int y)
{
    int speed;
    int distance;
    unsigned char arrived;      /* arrival flag: 1 once the enemy stands on (x, y) */

    speed = gEntity.entities[index].speed;
    if (gEntity.entities[index].type == ENTITY_TYPE_BOSS) {
        unsigned char (*rows)[55] = (unsigned char (*)[55])patterndata.data;

        speed = rows[gEntity.entities[index].pattern * 3 + (gEntity.entities[index].phase & 3)][40];
    }
    if (GetMenuStateVal(0) == MENU_FIELD)
        DecideCrossDirect(index, x, y);
    distance = DistanceCheck(x, y, gEntity.entities[index].xy[0], gEntity.entities[index].xy[1]);
    if (distance == 0)
        return 1;
    if (GetAISubState(index) == AI_SUBSTATE_SLOW) {
        speed = gEntity.entities[index].speed;
        if (speed > 2)
            speed = (speed + 1) >> 1;
        else
            speed = 1;
    }
    IsVisible(gEntity.entities[index].xy[0], gEntity.entities[index].xy[1],
              gEntity.entities[0].xy[0], gEntity.entities[0].xy[1]);
    if (distance < speed) {
        /* One step covers the rest of the distance: snap onto the target. */
        gEntity.entities[index].xy[0] = x;
        gEntity.entities[index].xy[1] = y;
        arrived = 1;
    } else {
        if (distance > 0) {
            gEntity.entities[index].xy[0] += (x - gEntity.entities[index].xy[0]) * speed / distance;
            gEntity.entities[index].xy[1] += (y - gEntity.entities[index].xy[1]) * speed / distance;
        }
        arrived = 0;
    }
    return arrived;
}
