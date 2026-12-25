#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/map.h"
#ifndef MATCHING_ENTITY_H
#define MATCHING_ENTITY_H

#include "../include/resource.h"

typedef struct EntityPosition {
    short x;
    short y;
} EntityPosition;

typedef struct EntityTarget {
    unsigned short x;
    unsigned short y;
} EntityTarget;

typedef struct EntityPartVariant {
    unsigned char variant;
    unsigned char palette;
} EntityPartVariant;

/* Behaviour bytes below partCount. Callers address the record, not partCount. */
typedef struct EntityPartState {
    unsigned char partCount;
    union {
        signed char solid;
        unsigned char active;
    };
    unsigned char partKind;
    unsigned char aiState;
    unsigned char aiSubState;
    unsigned char actionFrame;
    unsigned char motionFrame;
} EntityPartState;

typedef union EntityRoutePoint {
    unsigned word;
    struct {
        short x;
        unsigned short y;
    } coordinates;
} EntityRoutePoint;

typedef struct Entity {
    struct {
        union {
            int seed;
            unsigned unsignedSeed;
        };
        short movementSpeed;
        unsigned char attackOrigin;
        unsigned char attackLength;
        unsigned char attackHalfWidth;
        unsigned char frameKind;
        unsigned char frameValue1;
        unsigned char frameAttributes[13];
        int dialogue;
        union {
            Resource healthResource;
            struct {
                int maximumHealth;
                int health;
            };
            struct {
                unsigned unsignedMaximumHealth;
                unsigned unsignedHealth;
            };
        };
        union {
            unsigned minimumAttack;
            int signedUnk24;
        };
        union {
            unsigned maximumAttack;
            int signedUnk28;
        };
        union {
            unsigned defense;
            int signedUnk2c;
        };
        int unk_30;
        unsigned short shapes[30];
        short images[30];
        union {
            unsigned short costumes[10];
            unsigned char costumeBytes[20];
        };
        /* Motion-set table indexed motion * 4 + facing, one 160-entry row per weapon kind;
           SetXionSkillIndex reads the whole 0xf00-byte block from data/skill0.dat. */
        unsigned short skills[0xf00 / 2];
        union {
            EntityRoutePoint route[10];
            short routeHalves[20];
        };
        union {
            struct {
                unsigned short targetX;
                unsigned short targetY;
            };
            unsigned short targetXY[2]; /* retail indexes the pair (RecallAI) */
        };
        union {
            EntityPosition position;
            short xy[2]; /* retail indexes x/y as a pair (RunScript, RunEvent, IsDontMoveEntity) */
            struct {
                short x;
                short y;
            };
            struct {
                unsigned short unsignedX;
                unsigned short unsignedY;
            };
            struct {
                unsigned char xBytes[2];
                unsigned char yBytes[2];
            };
        };
        union {
            struct {
                short baseX;
                short baseY;
            };
            short baseXY[2]; /* retail indexes the spawn point as a pair (RegenEnemy) */
        };
        union {
            unsigned short unsignedPatrolX;
            short patrolX;
        };
        union {
            unsigned short unsignedPatrolY;
            short patrolY;
        };
        unsigned short aiTimer;
        union {
            short probability;
            unsigned short unsignedProbability; /* ldrh/strh in LoadEventEntity */
        };
        union {
            short level;
            unsigned short unsignedLevel;
            unsigned char levelBytes[2];
        };
        union {
            short aggroTimer;
            unsigned short unsignedAggroTimer;
        };
        union {
            struct {
                short id;
                short originalId;
            };
            short ids[2]; /* retail indexes the pair (LoadRecall) */
        };
        union {
            short invulnerabilityTimer;
            unsigned char unk_1004Bytes[2];
        };
        /* Five halfwords read individually by FrameGoEntitys and DrawEntityNameScaled. */
        unsigned short lastX;
        unsigned short lastY;
        unsigned short previousX;
        unsigned short previousY;
        unsigned short shape;
        unsigned short previousShape;
        union {
            short motionState;
            unsigned short unsignedMotionState;
        };
        union {
            struct {
                short velocityX;
                short velocityY;
            };
            short velocity[2]; /* retail indexes the pair (PullEntityOnPivot, LoadEventEntity) */
            unsigned short unsignedVelocity[2];
        };
        union {
            EntityTarget target;
            struct {
                short aiSubFrame;
                short unk_101a;
            };
        };
        short horizontalDrift;
        unsigned short unk_101e;
        unsigned short mana;
        unsigned short aiKey;
        EntityPartVariant variants[30];
        unsigned char costumeEffects[31];
        char title[40];
        char name[40];
        unsigned char ownerIndex;
        union {
            EntityPartState parts;
            struct {
                unsigned char partCount;
                union {
                    signed char solid;
                    unsigned char active;
                };
                unsigned char partKind;
                unsigned char aiState;
                unsigned char aiSubState;
                unsigned char actionFrame;
                unsigned char motionFrame;
                unsigned char unk_10d7;
            };
        };
        union {
            unsigned short motionWord;
            struct {
                unsigned char repeatCount;
                unsigned char repeatActive;
            };
        };
        unsigned char facing;
        unsigned char dominantDirection;
        unsigned char kind;
        unsigned char unk_10dd;
        unsigned char weaponKind;
        unsigned char nameAlpha;
        unsigned char collisionRadius;
        unsigned char height;
        unsigned char baseSpeed;
        unsigned char speed;
        unsigned char sightRange;
        unsigned char unk_10e5;
        unsigned char unk_10e6;
        unsigned char unk_10e7;
        union {
            unsigned char unk_10e8Pair[2];
            struct {
                unsigned char recallAttackPercent;
                unsigned char recallSpeedBonus;
            };
        };
        unsigned char attackChoices[3];
        unsigned char selectedAttack;
        signed char controlQueue[7]; /* AI control stack; read with ldrsb (AddControlStack, GetNextControlStack) */
        union {
            unsigned char type;
            signed char signedType;
        };
        unsigned char suppressLoot;
        unsigned char targetIndex;
        unsigned char pattern;
        unsigned char phase;
        unsigned char questComplete;
        unsigned char subQuestCount;
        /* Five flag bytes stored as separate scalars: retail shares one base for 0x10fc..0x10ff (SetEntityMotionFrame). */
        unsigned char frameMode3;
        unsigned char frameMode2;
        unsigned char stepFlagFirst;
        unsigned char stepFlagSecond;
        unsigned char unk_1100;
        unsigned char hitCooldown;
        unsigned char unk_1102[2];
    };
} Entity;

typedef struct EntityBank {
    Entity entities[25];
} EntityBank;

_Static_assert(sizeof(Entity) == 0x1104, "entity stride");
_Static_assert(sizeof(EntityBank) == 25 * 0x1104, "entity bank");
_Static_assert(__builtin_offsetof(Entity, xy) == 0xfec, "entity xy pair");
_Static_assert(__builtin_offsetof(Entity, baseXY) == 0xff0, "entity base pair");
_Static_assert(__builtin_offsetof(Entity, targetXY) == 0xfe8, "entity target pair");
_Static_assert(__builtin_offsetof(Entity, velocity) == 0x1014, "entity velocity pair");
_Static_assert(__builtin_offsetof(Entity, ids) == 0x1000, "entity id pair");
_Static_assert(__builtin_offsetof(Entity, unsignedProbability) == 0xffa, "entity probability");
_Static_assert(__builtin_offsetof(Entity, recallSpeedBonus) == 0x10e9, "entity unk_10e9");
_Static_assert(__builtin_offsetof(Entity, dialogue) == 0x18, "entity dialogue");
_Static_assert(__builtin_offsetof(Entity, maximumHealth) == 0x1c, "entity maximum health");
_Static_assert(__builtin_offsetof(Entity, health) == 0x20, "entity health");
_Static_assert(__builtin_offsetof(Entity, shapes) == 0x34, "entity part shapes");
_Static_assert(__builtin_offsetof(Entity, images) == 0x70, "entity part images");
_Static_assert(__builtin_offsetof(Entity, costumes) == 0xac, "entity costume");
_Static_assert(__builtin_offsetof(Entity, skills) == 0xc0, "entity skills");
_Static_assert(__builtin_offsetof(Entity, route) == 0xfc0, "entity route");
_Static_assert(__builtin_offsetof(Entity, targetX) == 0xfe8, "entity attack target");
_Static_assert(__builtin_offsetof(Entity, x) == 0xfec, "entity x");
_Static_assert(__builtin_offsetof(Entity, y) == 0xfee, "entity y");
_Static_assert(__builtin_offsetof(Entity, level) == 0xffc, "entity level");
_Static_assert(__builtin_offsetof(Entity, lastX) == 0x1006, "entity halfwords at 0x1006");
_Static_assert(__builtin_offsetof(Entity, shape) == 0x100e, "entity halfword at 0x100e");
_Static_assert(__builtin_offsetof(Entity, motionState) == 0x1012, "entity motion state");
_Static_assert(__builtin_offsetof(Entity, target) == 0x1018, "entity AI target");
_Static_assert(__builtin_offsetof(Entity, aiKey) == 0x1022, "entity AI key");
_Static_assert(__builtin_offsetof(Entity, variants) == 0x1024, "entity part variants");
_Static_assert(__builtin_offsetof(Entity, title) == 0x107f, "entity title");
_Static_assert(__builtin_offsetof(Entity, name) == 0x10a7, "entity name");
_Static_assert(__builtin_offsetof(Entity, partCount) == 0x10d0, "entity part count");
_Static_assert(__builtin_offsetof(Entity, aiState) == 0x10d3, "entity AI state");
_Static_assert(__builtin_offsetof(Entity, aiSubState) == 0x10d4, "entity AI substate");
_Static_assert(__builtin_offsetof(Entity, facing) == 0x10da, "entity facing");
_Static_assert(__builtin_offsetof(Entity, height) == 0x10e1, "entity height");
_Static_assert(__builtin_offsetof(Entity, type) == 0x10f5, "entity type");
_Static_assert(__builtin_offsetof(Entity, targetIndex) == 0x10f7, "entity target index");

extern EntityBank gEntity;

#endif

#include "../include/entity-motion.h"
#include "../include/player.h"
#include "../include/world-globals.h"

extern unsigned char SubFrameAttribute[7];

extern int GetAIState(int slot);
extern void SetAIState(int slot, int state);
extern int GetAISubState(int slot);
extern void SetAttack(int kind, int entity, int damage, int flags);
extern void SetAniDigit(int number, int x, int y, int kind, int flag);
extern int MovePosX(Map *map, int delta, short *x, short *y, int mode);
extern int MovePosY(Map *map, int delta, short *x, short *y, int mode);
extern int GetMotionsIndex(int slot);
extern int GetMotionState(int entity);
extern void SetSound(int sound);
extern int getSkillVal(int kind);
extern void ChangeToVector(int *dx, int *dy, int speed);
#ifndef C2R_PORT
extern void *memset(void *, int, unsigned);
extern void *memcpy(void *, const void *, unsigned);
#endif

/* StateChangeOneSelf 0x38730, 1644 bytes.
   Shared-header form: unk_30 is a signed int and the bytes at 4 a signed short in retail. */
void StateChangeOneSelf(int index)
{
    Entity *player = gEntity.entities;
    Entity *entity = player + index;
    unsigned char kind = entity->partKind;
    int mode = index != 0;
    int damage;
    int i;
    unsigned char owner;
    EntityKindDataRecord *data;
    unsigned char *record;
    unsigned short count;
    int speed;
    int dx;
    int dy;

    if (GetAIState(index) == 60 && entity->actionFrame > entity->unk_101a)
        SetAIState(index, 0);
    if (GetAIState(index) == 61) {
        if (entity->actionFrame > entity->unk_101a)
            SetAIState(index, 0);
        if (entity->actionFrame % 6 == 3) {
            damage = (entity->maximumHealth + 50) / 100 + 1;
            SetAttack(0, index, damage, 1);
            player[0].health += damage;
            if (player[0].health > player[0].maximumHealth)
                player[0].health = player[0].maximumHealth;
            SetAniDigit(damage, player[0].xy[0], player[0].xy[1] - player[0].height, 0, 3);
        }
    }
    if (GetAIState(index) == 4 || GetAIState(index) == 35) {
        for (i = 0; i < 100; i++) {
            entity->seed += entity->unk_30;
            if (entity->unk_30 > 0)
                entity->unk_30 -= 3;
            else
                entity->unk_30 -= 4;
            if (entity->seed < 300) {
                entity->velocity[0] /= 2;
                entity->velocity[1] /= 2;
                entity->seed = -entity->seed;
                entity->unk_30 = entity->unk_30 / -3;
            }
        }
        if (entity->velocity[0] != 0)
            MovePosX(&cumap, entity->velocity[0], &entity->xy[0], &entity->xy[1], index != 0);
        if (entity->velocity[1] != 0)
            MovePosY(&cumap, entity->velocity[1], &entity->xy[0], &entity->xy[1], index != 0);
        if (entity->unk_30 < 10 && entity->seed < 200)
            SetAIState(index, 0);
        return;
    }
    if (entity->velocity[0] != 0) {
        MovePosX(&cumap, entity->velocity[0], &entity->xy[0], &entity->xy[1], mode);
        entity->velocity[0] /= 2;
    }
    if (entity->velocity[1] != 0) {
        MovePosY(&cumap, entity->velocity[1], &entity->xy[0], &entity->xy[1], mode);
        entity->velocity[1] /= 2;
    }
    if (GetAIState(index) == 57) {
        owner = entity->ownerIndex;
        entity->xy[0] = gEntity.entities[owner].xy[0];
        entity->xy[1] = gEntity.entities[owner].xy[1];
        switch (gEntity.entities[owner].facing) {
        case 0:
            entity->xy[1] = gEntity.entities[owner].xy[1] - 25;
            break;
        case 1:
            entity->xy[0] = gEntity.entities[owner].xy[0] + 25;
            break;
        case 2:
            entity->xy[1] = gEntity.entities[owner].xy[1] + 25;
            break;
        case 3:
            entity->xy[0] = gEntity.entities[owner].xy[0] - 25;
            break;
        }
        entity->seed = gEntity.entities[owner].seed;
        return;
    }
    if (GetAIState(index) == 61) {
        owner = entity->ownerIndex;
        entity->xy[0] = gEntity.entities[owner].xy[0];
        entity->xy[1] = gEntity.entities[owner].xy[1];
        switch (gEntity.entities[owner].facing) {
        case 0:
            entity->xy[1] = gEntity.entities[owner].xy[1] + 50;
            break;
        case 1:
            entity->xy[0] = gEntity.entities[owner].xy[0] - 50;
            break;
        case 2:
            entity->xy[1] = gEntity.entities[owner].xy[1] - 50;
            break;
        case 3:
            entity->xy[0] = gEntity.entities[owner].xy[0] + 50;
            break;
        }
        entity->seed = gEntity.entities[owner].seed + 580000;
        return;
    }
    if (GetAISubState(index) == 14)
        return;
    data = &gEntityKindData[kind];
    record = data->frameData;
    if (record != 0 && entity->frameAttributes[5] == 0) {
        count = record[1] + record[2] * 256;
        memset(entity, 0, 24);
        record += 3;
        if (index == 0)
            memset(SubFrameAttribute, 0, 7);
        for (i = 0; i < count; i++) {
            if (record[0] + record[1] * 256 == GetMotionsIndex(index) && record[2] == entity->motionFrame) {
                entity->movementSpeed = record[3];
                if (record[3] > 200)
                    entity->movementSpeed = record[3] - 256;
                entity->seed = record[4] * 10000;
                entity->attackOrigin = record[5];
                entity->attackLength = record[6];
                entity->attackHalfWidth = record[7];
                entity->frameKind = record[8];
                entity->frameValue1 = record[9];
                entity->frameAttributes[0] = record[10];
                entity->frameAttributes[1] = record[11];
                entity->frameAttributes[2] = record[12];
                entity->frameAttributes[3] = record[13];
                entity->frameAttributes[4] = record[14];
                entity->frameAttributes[7] = entity->frameAttributes[5] = record[15];
                entity->frameAttributes[6] = record[16];
                entity->frameAttributes[8] = record[17];
                if (entity->frameAttributes[8] & 16)
                    entity->frameMode3 = 1;
                if (entity->frameAttributes[8] & 8)
                    entity->frameMode2 = 1;
                if (entity->frameAttributes[8] & 4)
                    entity->stepFlagFirst ^= 1;
                if (entity->frameAttributes[8] & 2)
                    entity->stepFlagSecond ^= 1;
                if (entity->frameAttributes[8] & 1)
                    entity->unk_1100 ^= 1;
                entity->frameAttributes[9] = record[18];
                record += *(unsigned char *)data->frameData;
                if (record[0] + record[1] * 256 == GetMotionState(index) && record[2] == entity->motionFrame) {
                    SubFrameAttribute[0] = record[8];
                    SubFrameAttribute[1] = record[9];
                    SubFrameAttribute[2] = record[10];
                    SubFrameAttribute[3] = record[11];
                    SubFrameAttribute[4] = record[12];
                    SubFrameAttribute[5] = record[13];
                    SubFrameAttribute[6] = record[14];
                }
                break;
            }
            record += *(unsigned char *)data->frameData;
        }
        if (i == count)
            return;
        if (entity->frameAttributes[9] != 0 && entity->frameAttributes[9] != 255)
            SetSound(entity->frameAttributes[9] + 100);
    }
    if (index == 0 && entity->frameAttributes[2] == 250)
        mode = 1;
    if (entity->frameMode3)
        mode = 3;
    if (entity->frameMode2)
        mode = 2;
    if (entity->movementSpeed == 255)
        return;
    if (index == 0) {
        speed = entity->movementSpeed;
        if (getSkillVal(171))
            speed = speed * (getSkillVal(171) + 100) / 100;
        if (GetAIState(0) == 1)
            speed = (speed + Xion.record.unk_881d[0]) * (Xion.record.unk_881d[1] + 100) / 100;
        if (player->invulnerabilityTimer != 0)
            speed /= 2;
        switch (entity->facing) {
        case 0:
            MovePosY(&cumap, -speed, &entity->xy[0], &entity->xy[1], mode);
            break;
        case 1:
            MovePosX(&cumap, speed, &entity->xy[0], &entity->xy[1], mode);
            break;
        case 2:
            MovePosY(&cumap, speed, &entity->xy[0], &entity->xy[1], mode);
            break;
        case 3:
            MovePosX(&cumap, -speed, &entity->xy[0], &entity->xy[1], mode);
            break;
        }
        return;
    }
    if (entity->targetIndex < gEntityCount) {
        dx = gEntity.entities[entity->targetIndex].xy[0] - entity->xy[0];
        dy = gEntity.entities[entity->targetIndex].xy[1] - entity->xy[1];
        ChangeToVector(&dx, &dy, entity->movementSpeed);
        MovePosX(&cumap, dx, &entity->xy[0], &entity->xy[1], 1);
        MovePosY(&cumap, dy, &entity->xy[0], &entity->xy[1], 1);
    }
}
