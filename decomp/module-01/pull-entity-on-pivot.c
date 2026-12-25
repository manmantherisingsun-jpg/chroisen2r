#include "../include/entity.h"

extern void ChangeToVector(int *x, int *y, int scale);

/* PullEntityOnPivot 0x1ed08, 100 bytes: pull an entity toward (pivotX, pivotY). */
void PullEntityOnPivot(int slot, int pivotX, int pivotY, int scale)
{
    int vx = gEntity.entities[slot].xy[0] - pivotX;
    int vy = gEntity.entities[slot].xy[1] - pivotY;
    ChangeToVector(&vx, &vy, scale);
    gEntity.entities[slot].unsignedVelocity[0] += vx;
    gEntity.entities[slot].unsignedVelocity[1] += vy;
}
