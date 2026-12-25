#include "../include/entity.h"
#include "../include/world-globals.h"
/* Callers of GetEntityKindGroup. That callee stays in another unit. */



extern int GetAIState(int slot);
extern int GetEntityKindGroup(int kind);
extern int IsHeatableEntity(int slot);
extern void SetAttack(int kind, int slot, int damage, int flags);

/* IsHeatableEntityKind 0x38df4, 62 bytes */
int IsHeatableEntityKind(int kind, int slot) {
    if (GetAIState(slot) == 3) return 0;
    if (GetAIState(slot) == 35) return 0;
    if (GetAIState(slot) == 50) return 0;
    return (GetEntityKindGroup(kind) & GetEntityKindGroup(slot)) == 0;
}

/* EnemyAllKill 0x38d9c, 88 bytes */
void EnemyAllKill(void) {
    int slot = 1;
    while (slot < gEntityCount) {
        if (IsHeatableEntity(slot) && gEntity.entities[slot].type != 0) SetAttack(0, slot, 10000000, 1);
        slot++;
    }
}
