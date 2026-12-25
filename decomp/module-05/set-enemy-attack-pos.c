#include "../include/map.h"
#include "../include/entity.h"
#include "../include/world-globals.h"
#ifndef C2R_PORT
_Static_assert(sizeof(int) == 4 && sizeof(long) == 4 && sizeof(void *) == 4, "ARM32 matching widths");
#endif

extern unsigned int debugint[];

extern int GetAttackAbleEntityInScreen(void);
extern void getAttackRange(unsigned int, unsigned short *, unsigned short *);
extern int WINE_RAND(int);
extern void RotatePos(int, int, int *, int *, int);
extern int IsMovable(const Map *, int, int);
extern int DistanceCheck(int x1, int y1, int x2, int y2);

int SetEnemyAttackPos(unsigned int entity)
{
    Entity *self = &gEntity.entities[entity];
    Entity *target = &gEntity.entities[self->targetIndex];
    unsigned int bestY, bestX;
    unsigned short range[2];
    int i, radius, seedX, seedY, angle, best, clear;
    struct {
        int x;
        int y;
    } point;
    int first, second;

    if (gEntity.entities[entity].type == 200 && GetAttackAbleEntityInScreen() == 0)
        return 0;
    getAttackRange(entity, &range[0], &range[1]);
    radius = range[0] + WINE_RAND(range[1] - range[0]);
    if (radius < 10)
        radius = 10;
    seedX = target->x;
    seedY = target->y - radius;
    bestX = 0;
    bestY = 0;
    best = 10000;
    angle = 0;
    do {
        point.x = seedX;
        point.y = seedY;
        RotatePos(target->x, target->y,
                  &point.x, &point.y, angle);
        if (point.x >= 0 && point.x < cumap.width * 20 && point.y >= 0 &&
            point.y < cumap.height * 20 && IsMovable(&cumap, point.x, point.y)) {
            clear = 1;
            for (i = 0; i < gEntityCount; ++i) {
                if (i != entity && i != self->targetIndex) {
                    if (DistanceCheck(point.x, point.y, (short)gEntity.entities[i].targetX,
                                      (short)gEntity.entities[i].targetY) < 11)
                        clear = 0;
                }
            }
            if (clear) {
                first = DistanceCheck(point.x, point.y, target->x,
                                      target->y);
                second = DistanceCheck(point.x, point.y, self->x,
                                       self->y);
                if (best > first + second) {
                    best = first + second;
                    bestX = (unsigned short)point.x;
                    bestY = (unsigned short)point.y;
                }
            }
        }
        angle += 10;
    } while (angle != 360);
    if (best == 10000)
        return 0;
    self->targetX = bestX;
    self->targetY = bestY;
    debugint[4] = bestX;
    debugint[5] = bestY;
    return 1;
}
