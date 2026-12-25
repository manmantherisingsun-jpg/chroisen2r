#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/npc-kind.h"
#include "../include/primitive.h"
#include "../include/file.h"
#include "../include/text.h"
#include "../include/entity.h"
/* LoadEntity (0x36240), called when an entity slot is created from a kind. */
typedef struct EntityKindRecord {
    void *frames;
    void *sets;
    void *grids;
    unsigned char kind;
    unsigned char unk_000d[3];
    unsigned short setCount;
    unsigned short frameCount;
    unsigned short gridCount;
    unsigned short unk_0016;
    unsigned char *gridKinds;
    unsigned char imageCount;
    unsigned char unk_001d[3];
    unsigned short *imageSizes;
    unsigned char *imageHeights;
    void *images[10];
    void *frameData;
} EntityKindRecord;
#ifndef C2R_PORT
_Static_assert(sizeof(EntityKindRecord) == 0x54, "entity kind stride");
#endif
extern EntityKindRecord gEntityKindData[];
extern void FileDebug(int), FileClose(void);
extern _Bool FileOpen(const char *path, int mode);
extern void LoadEntityData(int, unsigned short);
extern int LoadEntityKindData(int, unsigned, unsigned);
extern int SetAIState();
extern void SetAISubState(int, int, int, int);
extern void SetCostumeData(int, int), SetXionCostume(Entity *, int), SetXionSkillIndex(int, int);
extern int WINE_RAND(int);
#ifndef C2R_PORT
extern void *memset(void *, int, unsigned);
extern int sprintf(char *, const char *, ...);
#endif
void LoadEntity(int index, int type, unsigned kind, unsigned variant) {
    Entity *entity = &gEntity.entities[index];
    int i;
    int found;
    unsigned costume;
    entity->phase = 0;
    found = 0;
    for (i = 0; i < 20; i++) {
        if (gEntityKindData[i].kind == kind) {
            found = 1;
            entity->partKind = i;
            break;
        }
    }
    FileDebug(1);
    if (!found) {
        for (i = 0; i < 20; i++) {
            if (!gEntityKindData[i].frames) {
                LoadEntityData(i, kind);
                entity->partKind = i;
                break;
            }
        }
        if (i == 20) {
            return;
        }
    }
    costume = variant;
    if (type == 255) {
        for (i = 0; i < NPCkindCount; i++) {
            if (NPCkind[i].kind == kind && NPCkind[i].index == variant) {
                costume = NPCkind[i].job;
                break;
            }
        }
    }
    entity->weaponKind = variant;
    memset(entity->costumes, 0, 20);
    if (kind == 0) {
        entity->weaponKind = variant;
        SetXionCostume(entity, 0);
    } else {
        if (*gEntityKindData[entity->partKind].imageSizes <= (int)costume) {
            costume = 0;
        }
        entity->costumes[0] = costume;
    }
    SetCostumeData(index, entity->partKind);
    if (kind == 0) {
        SetXionSkillIndex(index, variant);
    } else {
        char *path = TEMPchar.text;
        sprintf(path, "data/skill%d.dat", kind);
        if (FileOpen(path, 1)) {
            int count = FilePoint.size - 3;
            unsigned char *data = FilePoint.data;
            for (i = 0; i < count; i++) {
                entity->skills[i] = data[i + 3];
            }
            for (i = count; i < 60; i++) {
                entity->skills[i] = i;
            }
            FileClose();
        } else {
            for (i = 0; i < 60; i++) {
                entity->skills[i] = i;
            }
        }
    }
    LoadEntityKindData(index, kind, variant);
    entity->type = type;
    entity->kind = kind;
    entity->facing = 0;
    entity->dominantDirection = 0;
    entity->active = 1;
    SetAIState(index, 0);
    entity->facing = 0;
    entity->nameAlpha = 0;
    entity->aggroTimer = 0;
    entity->velocityX = 0;
    entity->velocityY = 0;
    entity->verticalVelocity = 0;
    entity->seed = 0;
    entity->invulnerabilityTimer = 0;
    entity->suppressLoot = 0;
    SetAISubState(index, 0, 0, 0);
    if (entity->type == 2 && WINE_RAND(100) < 3) {
        switch (WINE_RAND(100) % 4) {
        case 0:
        case 1:
        case 2:
        case 3:
            entity->type = 7;
            break;
        }
    }
}
