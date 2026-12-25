#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/entity.h"
#include "../include/world-globals.h"
/* SwapEntity (0x3f160), called by entity ordering services. */

_Static_assert(sizeof(Entity) == 0x1104, "entity stride");


#ifndef C2R_PORT
extern int strcmp(const char *,const char *);
extern void *memcpy(void *,const void *,unsigned);
#endif
/* SwapEntity 0x3f160, 192 bytes */
void SwapEntity(int slot, const char *name) {
    Entity temporary;
    if (slot <= 0) {
        return;
    }
    int count = gEntityCount;
    if (slot >= count) {
        return;
    }
    int index;
    for (index = 1; index < count; index++) {
        if (strcmp(name, gEntity.entities[index].name) == 0) {
            if (index == slot) {
                return;
            }
            memcpy(&temporary, &gEntity.entities[index], sizeof(temporary));
            memcpy(&gEntity.entities[index], &gEntity.entities[slot], sizeof(temporary));
            memcpy(&gEntity.entities[slot], &temporary, sizeof(temporary));
            return;
        }
    }
}
