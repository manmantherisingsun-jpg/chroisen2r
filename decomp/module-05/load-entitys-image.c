#include "../include/entity-motion.h"
#ifdef C2R_PORT
#include <stdio.h>
#endif

#include "../include/image.h"
#include "../include/text.h"
#include "../include/entity.h"
#include "../include/player.h"
#include "../include/world-globals.h"


/* MotionGrid (include/entity-motion.h) with the grid's image read as one halfword. */
struct EntityGrid {
    unsigned short image;
    unsigned char unk_2[2];
    PartPosition *data;
};



_Static_assert(sizeof(Entity) == 0x1104, "entity stride");
_Static_assert(__builtin_offsetof(Entity, partCount) == 0x10d0, "part count offset");
_Static_assert(__builtin_offsetof(Entity, height) == 0x10e1, "height offset");
#ifndef C2R_PORT
_Static_assert(sizeof(struct EntityGrid) == 8, "grid stride");
_Static_assert(sizeof(EntityKindDataRecord) == 0x54, "entity kind stride");
_Static_assert(sizeof(PartImage) == 24, "image stride");
#endif



extern int  gLoadingPartsNumber[120];

#ifdef C2R_PORT
extern int getEntityHeight(int);
#else
extern int sprintf(char *, const char *, ...), getEntityHeight(int);
#endif
extern void IndexedImageLoad(void *, const char *, int), IndexedImageFree(void *);

/* LoadEntitysImage 0x316d8, 520 bytes */
void LoadEntitysImage(void) {
    int used[120];
    int i;
    int slot;
    int part;
    int count = 0;
    for (i = 0; i != 120; i++) {
        used[i] = -1;
    }
    for (slot = 0; slot < gEntityCount; slot++) {
        Entity *entity = &gEntity.entities[slot];
        EntityKindDataRecord *kind = &gEntityKindData[entity->partKind];
        for (part = 0; part < entity->partCount; part++) {
            if (count < 120 && entity->shapes[part] != 65535) {
                int id = ((struct EntityGrid *)kind->grids)[entity->shapes[part]].image * 10000 +
                    (entity->variants[part].variant < 99 ? entity->variants[part].variant * 100 : 9900) +
                    (entity->variants[part].palette < 99 ? entity->variants[part].palette : 99);
                int index;
                if (id == 200 && Xion.record.baseSpriteVariant != 2) {
                    id = Xion.record.baseSpriteVariant * 100;
                }
                for (index = 0; index != 120; index++) {
                    if (used[index] == id)
                        break;
                }
                if (index == 120)
                    used[count++] = id;
                for (index = 0; index != 120; index++) {
                    if (gLoadingPartsNumber[index] == id) {
                        entity->images[part] = index;
                        goto nextPart;
                    }
                }
                for (index = 0; index != 120; index++) {
                    if (gLoadingPartsNumber[index] == -1) {
                        gLoadingPartsNumber[index] = id;
                        entity->images[part] = index;
                        sprintf(TEMPchar.text, "image/%05d.dat", id / 100);
                        IndexedImageLoad(&I_Parts[index], TEMPchar.text, id % 100);
                        break;
                    }
                }
            }
nextPart:
            ;
        }
        entity->height = getEntityHeight(slot);
    }
    for (i = 0; i != 120; i++) {
        int found;
        int inUse = 0;
        if (gLoadingPartsNumber[i] != -1) {
            for (found = 0; found < count; found++) {
                if (gLoadingPartsNumber[i] == used[found]) {
                    inUse = 1;
                    break;
                }
            }
            if (!inUse && I_Parts[i].widths != 0) {
                IndexedImageFree(&I_Parts[i]);
                gLoadingPartsNumber[i] = -1;
            }
        }
    }
}
