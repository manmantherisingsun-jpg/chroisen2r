#include "../include/entity.h"

_Static_assert(sizeof(Entity) == 0x1104, "guest entity stride");

/* Allocation handle filled by LoadBossAIPattern: 165 bytes per pattern kind, three 55-byte rows. */
extern struct { unsigned char *data; void *allocation; int size; } patterndata;

/* getSkillAttVal 0x32000, 92 bytes */
/* attack row, variant and per-entity column. */
int getSkillAttVal(int slot) {
    Entity *entity = &gEntity.entities[slot];
    if (entity->type != 13) {
        return 0;
    }
    unsigned char (*rows)[55] = (unsigned char (*)[55])patterndata.data;
    return rows[entity->pattern * 3 + (entity->phase & 3)][entity->selectedAttack + 30];
}
