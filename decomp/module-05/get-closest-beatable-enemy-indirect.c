#include "../include/entity.h"
#include "../include/world-globals.h"

extern int IsHeatableEntity(int);
extern int DistanceCheck(int x1, int y1, int x2, int y2);
typedef struct ClosestEnemy {
    int distance;
    int index;
} ClosestEnemy;

/* GetClosestBeatableEnemy (0x372c4): return the nearest index and distance. */
int GetClosestBeatableEnemy(int x, int y, int *distance) {
    int i = 1;
    ClosestEnemy closest;

    closest.index = -1;
    closest.distance = 10000;
    while (i < gEntityCount) {
        if (!IsHeatableEntity(i)) {
            goto nextEnemy;
        }
        if (gEntity.entities[i].type == 255) {
            goto nextEnemy;
        }
        int candidateDistance = DistanceCheck(x, y, gEntity.entities[i].x,
                                              gEntity.entities[i].y);
        if (candidateDistance < closest.distance) {
            closest.index = i;
            closest.distance = candidateDistance;
        }
    nextEnemy:
        i++;
    }
    *distance = closest.distance;
    return closest.index;
}

/* GetClosestBeatableEnemyIndirect (0x3734c): distance is the fourth argument. */
int GetClosestBeatableEnemyIndirect(int x, int y, int unused, int *distance) {
    int i = 1;
    ClosestEnemy closest;

    closest.index = -1;
    closest.distance = 10000;
    while (i < gEntityCount) {
        if (!IsHeatableEntity(i)) {
            goto nextEnemy;
        }
        if (gEntity.entities[i].type == 255) {
            goto nextEnemy;
        }
        int candidateDistance = DistanceCheck(x, y, gEntity.entities[i].x,
                                              gEntity.entities[i].y);
        if (candidateDistance < closest.distance) {
            closest.index = i;
            closest.distance = candidateDistance;
        }
    nextEnemy:
        i++;
    }
    *distance = closest.distance;
    return closest.index;
}

