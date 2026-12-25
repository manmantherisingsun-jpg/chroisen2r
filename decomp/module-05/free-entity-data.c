#include "../include/entity.h"
#include "../include/world-globals.h"
/* FreeEntityData (0x30ee0), called when unused entity assets are released. */
#include "../include/entity-motion.h"

extern void MC_knlFree(void *);

void FreeEntityData(void) {
    int slot;
    int i;
    int j;
    for (slot = 0; slot < 20; slot++) {
        if (!gEntityKindData[slot].frames) {
            continue;
        }
        for (i = 0; i < gEntityCount; i++) {
            if (slot == gEntity.entities[i].partKind) {
                goto next;
            }
        }
        for (i = 0; i < gEntityKindData[slot].frameCount; i++) {
            if (gEntityKindData[slot].frames[i].parts) {
                MC_knlFree(gEntityKindData[slot].frames[i].parts);
                gEntityKindData[slot].frames[i].parts = 0;
            }
        }
        MC_knlFree(gEntityKindData[slot].frames);
        gEntityKindData[slot].frames = 0;
        for (i = 0; i < gEntityKindData[slot].setCount; i++) {
            if (gEntityKindData[slot].sets[i].count) {
                for (j = 0; j < gEntityKindData[slot].sets[i].count; j++) {
                    if (gEntityKindData[slot].sets[i].steps[j].count) {
                        MC_knlFree(gEntityKindData[slot].sets[i].steps[j].parts);
                        gEntityKindData[slot].sets[i].steps[j].parts = 0;
                    }
                }
                MC_knlFree(gEntityKindData[slot].sets[i].steps);
                gEntityKindData[slot].sets[i].steps = 0;
            }
        }
        MC_knlFree(gEntityKindData[slot].sets);
        gEntityKindData[slot].sets = 0;
        for (i = 0; i < gEntityKindData[slot].gridCount; i++) {
            MC_knlFree(gEntityKindData[slot].grids[i].data);
            gEntityKindData[slot].grids[i].data = 0;
        }
        MC_knlFree(gEntityKindData[slot].grids);
        gEntityKindData[slot].grids = 0;
        for (i = 0; i < gEntityKindData[slot].imageCount; i++) {
            if (gEntityKindData[slot].imageSizes[i] * gEntityKindData[slot].imageHeights[i]) {
                MC_knlFree(gEntityKindData[slot].images[i]);
                gEntityKindData[slot].images[i] = 0;
            }
        }
        MC_knlFree(gEntityKindData[slot].gridKinds);
        gEntityKindData[slot].gridKinds = 0;
        MC_knlFree(gEntityKindData[slot].imageSizes);
        gEntityKindData[slot].imageSizes = 0;
        MC_knlFree(gEntityKindData[slot].imageHeights);
        gEntityKindData[slot].imageHeights = 0;
        if (gEntityKindData[slot].frameData) {
            MC_knlFree(gEntityKindData[slot].frameData);
            gEntityKindData[slot].frameData = 0;
        }
        gEntityKindData[slot].kind = 255;
next:;
    }
}
