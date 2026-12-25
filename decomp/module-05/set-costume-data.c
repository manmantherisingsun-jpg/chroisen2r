#include "../include/resource.h"
/* Local copy of include/entity.h with the variant bytes as a flat byte array. */
#define MATCHING_ENTITY_H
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
        unsigned char moveSpeed[2];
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
        unsigned verticalVelocity;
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
        unsigned char variants[60];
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
#include "../include/entity-motion.h"

extern int getPartNumInCostumeSortTable(int, int, int);

/* One costume triple: part image, variant byte pair, then a packed flags byte. */
#define COSTUME_BYTE(data, entity, col, i, n) \
    ((unsigned char *)(data)->images[col])[(data)->imageHeights[col] * (entity)->costumes[col] + (i) * 3 + (n)]

void SetCostumeData(int index, int kind)
{
    Entity *entity = &gEntity.entities[index];
    EntityKindDataRecord *data = &gEntityKindData[kind];
    int i, col;
    unsigned char n;
    unsigned flags;
    int low, high, value;

    entity->partCount = 0;
    for (i = 0; i < 30; i++)
        entity->images[i] = -1;
    for (col = 0; col < data->imageCount; col++) {
        for (i = 0; i < (unsigned char)(data->imageHeights[col] / 3u); i++) {
            if (COSTUME_BYTE(data, entity, col, i, 0) == 0xff)
                continue;
            entity->shapes[entity->partCount] = getPartNumInCostumeSortTable(kind, col, i);
            n = entity->partCount;
            entity->variants[n * 2] = COSTUME_BYTE(data, entity, col, i, 0);
            entity->variants[n * 2 + 1] = COSTUME_BYTE(data, entity, col, i, 1);
            flags = COSTUME_BYTE(data, entity, col, i, 2);
            low = flags & 0xf;
            if (low < 10)
                entity->costumeEffects[n] = flags;
            else {
                entity->costumeEffects[n] = 0;
                entity->partCount = ++n;
                entity->shapes[n] = entity->shapes[n - 1];
                /* Low nibble 10..15 packs a two-digit number: tens = low - 10, units = high. */
                high = flags >> 4;
                value = high + low * 10;
                entity->variants[n * 2] = value - 100;
                entity->variants[n * 2 + 1] = 0;
                entity->costumeEffects[n] = 3;
            }
            entity->partCount++;
        }
    }
}
