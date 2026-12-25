/* OperateFrameAttibute (0x39dbc). */
/* Local copy of include/entity.h, with two
   retail-evidenced changes: targetX/targetY are signed (kind 0xad sign-loads them), and 0x101a is a short pair
   (kind 0xa8 stores 0x101c as element 1 through a 0x101a base). */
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
                short targetX;
                short targetY;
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
                short unk_101a[2];
            };
        };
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
_Static_assert(__builtin_offsetof(Entity, unk_101a) == 0x101a, "entity AI sub-state pair");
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

#include "../include/player.h"
#include "../include/geometry.h"
#include "../include/map.h"
#include "../include/text.h"
#include "../include/world-globals.h"

extern int GetScreenSizeX(void), GetScreenSizeY(void);
extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern int WINE_RAND(int maximum);
extern int OperateAttackKind(int, int, int, int, int, int, int, int, int, int, int, int, int);
extern void OperateAttackKindEtc(int kind, int value, int duration, int offset);
extern void SetAISubState(int slot, int substate, int x, int y);
extern int GetAISubState(int slot);
extern void SetAIState(int index, int next);
extern int GetEntityDMG(int actor, int explicit_damage, int mode);
extern int getSkillVal(unsigned kind);
extern int getSkillAttVal(int slot);
extern int getSkillValInTaable(unsigned kind);
extern int IsHeatableEntity(int slot);
extern int IsMovable(Map *map, int x, int y);
extern int SetAttack(int, int, int, int);
extern int GetAttackAbleEntityInScreen(void);
extern int GetClosestBeatableEnemyIndirect(int x, int y, int unused, int *distance);
extern void GetDirecVal(unsigned direction, int value, int *x, int *y);
extern void SetEntityMotionFrame(int frame, int slot);
extern int RecallIsLoaded(void);
extern void LoadRecall(int, int, int);
extern void FormalMessage2(const char *text, int unused, int color);
extern int GetEntityKind(int kind, int which);
extern void RotatePos(int centerX, int centerY, int *x, int *y, int angle);
extern void RotatePosEllipe(int centerX, int centerY, int *x, int *y, int angle);
extern void RotatePosEntity(int cx, int cy, short *x, short *y, int angle);
extern void DecideEnemyDiectPos(int along, int across, int *x, int *y, unsigned direction);
extern void ChangeToVector(int *x, int *y, int scale);
extern int CallEffectSet(int kind, int x, int y, int mode, int extra);
/* No prototype in scope: retail passes the short coordinates without narrowing them
   (default argument promotions), unlike callers that see CallEffectSetFrame's (short, short, short,
   unsigned char, int, int) definition. */
extern void CallEffectSetFrame();
extern void SetAniDigit(int number, int x, int y, int kind, int flag);
extern void SetDerivative(int kind, int frame, int destinationX, int destinationY, int z, int p6, int angle,
                          int p8, int p9, int x, int y, int speed, int lifetime, int p14, int p15, int variant,
                          int p17);
extern void SetDerivativeVector(int kind, int attribute, int x, int y, int z, int extra, int magnitude,
                                int vectorX, int vectorY, int speed, int active, int flags, int variant,
                                int tail);

/* OperateFrameAttibute 0x39dbc, 13140 bytes: run one frame attribute of entity `index`'s
   current animation frame. Every attribute first goes through OperateAttackKind and
   OperateAttackKindEtc; kinds 0x46..0xd4 then launch the skill effect (derivatives, effects,
   movement, summons). */
void OperateFrameAttibute(int index, int kind, int value1, int value2, int value3)
{
    Entity *entity = &gEntity.entities[index];
    int i;
    int j;
    int count;
    int target;
    int direction;
    int dx;
    int dy;
    int vx;
    int vy;
    short spawnX;
    short spawnY;

    if (kind == 7)
        SetAISubState(index, 11, 0, 0);
    OperateAttackKind(kind, value1, value2, value3, index, entity->facing, entity->x, entity->y, entity->attackOrigin, entity->attackLength,
                      entity->attackHalfWidth, 0, 0);
    if (entity->aiSubState == 11) {
        SetAISubState(index, 13, 0, 0);
        entity->motionFrame++;
        entity->actionFrame++;
    }
    if (entity->aiTimer != 0)
        return;
    OperateAttackKindEtc(kind, value1, value2, value3);
    switch (kind) {
    case 0x46:
        target = GetAttackAbleEntityInScreen();
        if (target != -1) {
            for (i = 0; i < 8; i++) {
                if (i < 4)
                    direction = WINE_RAND(3);
                else
                    direction = i - 4;
                GetDirecVal(direction, value1, &vx, &vy);
                if (IsMovable(&cumap, gEntity.entities[target].xy[0] - vx, gEntity.entities[target].xy[1] - vy) != 0) {
                    entity->x = gEntity.entities[target].xy[0] - vx;
                    entity->y = gEntity.entities[target].xy[1] - vy;
                    entity->facing = direction;
                    return;
                }
            }
        }
        break;
    case 0x47:
        if (entity->repeatActive == 1 && entity->repeatCount != 0) {
            entity->repeatCount--;
            SetEntityMotionFrame(value1 < 2 ? 0 : value1 - 1, index);
        }
        entity->repeatActive = 0;
        break;
    case 0x48:
        entity->facing = (entity->facing + value1) % 4;
        break;
    case 0x49:
        /* dx receives the distance and dy the enemy index (retail keeps both in the GetDirecVal slots) */
        dy = GetClosestBeatableEnemyIndirect(entity->x, entity->y, entity->facing, &dx);
        if (dy != -1 && dx < value1)
            RotatePosEntity(gEntity.entities[dy].xy[0], gEntity.entities[dy].xy[1], &entity->x, &entity->y, value2);
        break;
    case 0x4a:
        target = RecallIsLoaded();
        if (target >= 0)
            SetAIState(target, 0x3b);
        break;
    case 0x4b:
        count = value1 * entity->maximumHealth / 100;
        if (entity->health + count <= entity->maximumHealth)
            entity->health += count;
        else
            entity->health = entity->maximumHealth;
        CallEffectSet(0x51, entity->x, entity->y, 0, 1);
        SetAniDigit(count, entity->x, entity->y - entity->height, 0, 3);
        break;
    case 0x4c:
        Xion.record.stanceEnabled = getSkillVal(0xab) * 12 * (Xion.record.unk_881d[5] + 100) / 100;
        break;
    case 0x4d:
        entity->invulnerabilityTimer = getSkillVal(0xab) * 12 * (Xion.record.unk_881d[5] + 100) / 100;
        break;
    case 0x4e:
        GetDirecVal(entity->facing, 30, &dx, &dy);
        GetDirecVal(entity->facing, 2, &vx, &vy);
        /* sic: retail passes vx for both velocity components */
        SetDerivative(value1 + 0xf0, (value1 + 0x46) * 4 + entity->facing, entity->x + dx, entity->y + dy, -20, entity->facing, vx, vx, 0, 0,
                      0, gEntity.entities[0].maximumAttack, 0, 0, 1, index, 0);
        break;
    case 0x4f:
        count = value1 * Xion.record.manaResource.maximum / 100;
        if (Xion.record.manaResource.current + count <= Xion.record.manaResource.maximum)
            Xion.record.manaResource.current += count;
        else
            Xion.record.manaResource.current = Xion.record.manaResource.maximum;
        CallEffectSet(0x19, entity->x, entity->y, 0, 1);
        SetAniDigit(count, entity->x, entity->y - entity->height, 0, 4);
        break;
    case 0x5b:
        GetDirecVal(entity->facing, value2, &dx, &dy);
        SetDerivative(0x5b, value1, entity->x + dx, entity->y + dy, 0, entity->facing, 0, 0, 0, 0, 0, GetEntityDMG(index, 0, 0), getSkillVal(0xb3), 0, 1,
                      index, 0);
        break;
    case 0x64:
        switch (entity->facing) {
        case 0:
            SetDerivative(0, 0x56, entity->x + 10, entity->y - 20, -20, 0, 0, -20, 0, 0, 0, GetEntityDMG(index, 0, 0), getSkillVal(0x99), 0, 1, index, 0);
            break;
        case 1:
            SetDerivative(0, 0x56, entity->x + 35, entity->y, -20, 1, 20, 0, 0, 0, 0, GetEntityDMG(index, 0, 0), getSkillVal(0x99), 0, 1, index, 0);
            break;
        case 2:
            SetDerivative(0, 0x56, entity->x - 10, entity->y + 25, -20, 2, 0, 20, 0, 0, 0, GetEntityDMG(index, 0, 0), getSkillVal(0x99), 0, 1, index, 0);
            break;
        case 3:
            SetDerivative(0, 0x56, entity->x - 30, entity->y, -20, 3, -20, 0, 0, 0, 0, GetEntityDMG(index, 0, 0), getSkillVal(0x99), 0, 1, index, 0);
            break;
        }
        break;
    case 0x65:
        SetDerivative(1, 0x45, entity->x - 2, entity->y, -24, entity->facing, 0, 0, -1, 0, 0, GetEntityDMG(index, 0, 0), getSkillVal(0xb3), 0, 1, index, 0);
        break;
    case 0x66:
        SetDerivative(2, value1, entity->x, entity->y, -20, entity->facing, 0, 0, -30, entity->x, entity->y, GetEntityDMG(index, 0, 0), getSkillVal(0x99), 0, 1, index,
                      entity->targetIndex);
        break;
    case 0x67:
        GetDirecVal(entity->facing, value2, &dx, &dy);
        SetDerivative(3, value1, entity->x, entity->y, -20, entity->facing, dx, dy, 0, 0, 0, GetEntityDMG(index, 0, 0), getSkillVal(0xb3), 0, 1, index, 0);
        break;
    case 0x68:
        GetDirecVal(entity->facing, value1, &vx, &vy);
        GetDirecVal(entity->facing, value2, &dx, &dy);
        SetDerivative(5, value3, entity->x + dx, entity->y + dy, 0, entity->facing, vx, vy, 0, 0, 0, GetEntityDMG(index, 0, 0), 0, 0,
                      getSkillVal(0xaa) / 10, index, 0);
        break;
    case 0x69:
        GetDirecVal(entity->facing, value1, &vx, &vy);
        GetDirecVal(entity->facing, value2, &dx, &dy);
        SetDerivative(6, 0x61, entity->x + dx, entity->y + dy, 0, entity->facing, vx, vy, 0, 0, 0, GetEntityDMG(index, 0, 0), 0, 0,
                      getSkillVal(0xaa) / 20 + 1, index, 0);
        SetDerivative(6, 0x1e, entity->x + dx, entity->y + dy, 0, entity->facing, vx, vy, 0, 0, 0, GetEntityDMG(index, 0, 0), 0, 0,
                      getSkillVal(0xaa) / 20, index, 0);
        break;
    case 0x6a:
        GetDirecVal(entity->facing, 60, &dx, &dy);
        GetDirecVal(entity->facing, value1, &vx, &vy);
        SetDerivative(7, 0x104, entity->x + dx, entity->y + dy, -20, entity->facing, vx, vy, 0, 0, 0, GetEntityDMG(index, 0, 0), getSkillVal(0xb3), 0, 1,
                      index, 0);
        break;
    case 0x6b:
        GetDirecVal(entity->facing, value2, &vx, &vy);
        GetDirecVal(entity->facing, value3, &dx, &dy);
        SetDerivative(8, value1 + entity->facing, entity->x + dx, entity->y + dy, -20, entity->facing, vx, vy, 0, 0, 0, GetEntityDMG(index, 0, 0),
                      getSkillVal(0xb5) * 2 / value2, 0, 1, index, 0);
        break;
    case 0x6c:
        GetDirecVal(entity->facing, value2, &vx, &vy);
        GetDirecVal(entity->facing, value3, &dx, &dy);
        SetDerivative(9, value1, entity->x + dx, entity->y + dy, 0, entity->facing, vx, vy, 0, 0, 0, GetEntityDMG(index, 0, 0), 0, 0, 3, index, 0);
        break;
    case 0x6d:
        GetDirecVal(entity->facing, 30, &dx, &dy);
        SetDerivative(0x6d, 0x95, entity->x, entity->y - value1, entity->seed / -10000 - value2, entity->facing, dx, dy, 20, 0, 0, GetEntityDMG(index, 0, 0), 0,
                      0, 1, index, 0);
        break;
    case 0x6f: {

        switch (WINE_RAND(3)) {
        case 0:
            spawnX = WINE_RAND(GetHScreenSizeX() - 40) + 40;
            spawnY = WINE_RAND(GetHScreenSizeY() - 40) + 40;
            break;
        case 1:
            spawnX = WINE_RAND(GetHScreenSizeX() - 40) + GetHScreenSizeX();
            spawnY = WINE_RAND(GetHScreenSizeY() - 40) + 40;
            break;
        case 2:
            spawnX = WINE_RAND(GetHScreenSizeX() - 40) + 40;
            spawnY = WINE_RAND(GetHScreenSizeY() - 40) + GetHScreenSizeY();
            break;
        case 3:
            spawnX = WINE_RAND(GetHScreenSizeX() - 40) + GetHScreenSizeX();
            spawnY = WINE_RAND(GetHScreenSizeY() - 40) + GetHScreenSizeY();
            break;
        }
        switch (WINE_RAND(3)) {
        case 0:
            SetDerivative(0x6f, 0x95, spawnX - 250 + RelPos.values[0], spawnY + RelPos.values[1], -250, entity->facing, 25, 0,
                          25, 0, 0, GetEntityDMG(index, 0, 0), 0, 0, getSkillVal(0xb1) / 30, index, 0);
            break;
        case 1:
            SetDerivative(0x6f, 0x95, spawnX + 250 + RelPos.values[0], spawnY + RelPos.values[1], -250, entity->facing, -25, 0,
                          25, 0, 0, GetEntityDMG(index, 0, 0), 0, 0, getSkillVal(0xb1) / 30, index, 0);
            break;
        case 2:
            SetDerivative(0x6f, 0x92, spawnX - 250 + RelPos.values[0], spawnY + RelPos.values[1], -250, entity->facing, 25, 0,
                          25, 0, 0, GetEntityDMG(index, 0, 0), 0, 0, getSkillVal(0xb1) / 30, index, 0);
            break;
        case 3:
            SetDerivative(0x6f, 0x93, spawnX + 250 + RelPos.values[0], spawnY + RelPos.values[1], -250, entity->facing, -25, 0,
                          25, 0, 0, GetEntityDMG(index, 0, 0), 0, 0, getSkillVal(0xb1) / 30, index, 0);
            break;
        }
        break;
    }
    case 0x70:
        switch (entity->facing) {
        case 0:
            SetDerivative(0x70, 0x56, entity->x, entity->y - value1, entity->seed / -10000 - value2, 0, 0, -1, 0, 0, 0, GetEntityDMG(index, 0, 0), 0, 0, 1,
                          index, 0);
            break;
        case 1:
            SetDerivative(0x70, 0x56, entity->x + value1, entity->y, entity->seed / -10000 - value2, 1, 1, 0, 0, 0, 0, GetEntityDMG(index, 0, 0), 0, 0, 1,
                          index, 0);
            break;
        case 2:
            SetDerivative(0x70, 0x56, entity->x, entity->y + value1, entity->seed / -10000 - value2, 2, 0, 1, 0, 0, 0, GetEntityDMG(index, 0, 0), 0, 0, 1,
                          index, 0);
            break;
        case 3:
            SetDerivative(0x70, 0x56, entity->x - value1, entity->y, entity->seed / -10000 - value2, 3, -1, 0, 0, 0, 0, GetEntityDMG(index, 0, 0), 0, 0, 1,
                          index, 0);
            break;
        }
        break;
    case 0x71:
        target = GetAttackAbleEntityInScreen();
        if (target != -1 && value1 <= getSkillVal(0xb1) / 10) {
            SetDerivative(0x69, 0x39, gEntity.entities[target].xy[0], gEntity.entities[target].xy[1], 0, entity->facing, 0, 0, 0, 0,
                          0, GetEntityDMG(index, 0, 0), 0, 0, 1, index, 0);
            return;
        }
        if (value1 == 1) {
            GetDirecVal(entity->facing, 70, &dx, &dy);
            SetDerivative(0x69, 0x39, entity->x + dx, entity->y + dy, 0, entity->facing, 0, 0, 0, 0, 0, GetEntityDMG(index, 0, 0), 0, 0, 1, index, 0);
        }
        break;
    case 0x72:
        if (cumap.kind == 0)
            FormalMessage2(ppStr.rows[325], 0, 4);
        else
            LoadRecall(index, value1, value2);
        break;
    case 0x73:
        GetDirecVal((entity->facing + value2) % 4, value1, &vx, &vy);
        SetDerivative(0x73, 0xb5, entity->x + vx, entity->y + vy, entity->seed / -10000 - value2, entity->facing, 0, 0, 0, 0, 0, GetEntityDMG(index, 0, 0), 0, 0,
                      1, index, 0);
        break;
    case 0x74:
        GetDirecVal((entity->facing + value2) % 4, 50, &dx, &dy);
        GetDirecVal((entity->facing + value2 + 1) % 4, 10, &vx, &vy);
        SetDerivative(0x74, (entity->facing + value2) % 4 + 0xb6, entity->x, entity->y - value1, entity->seed / -10000 - value2 - 20,
                      entity->facing, dx, dy, 0, 0, 0, GetEntityDMG(index, 0, 0), 0, 0, 1, index, 0);
        SetDerivative(0x74, (entity->facing + value2) % 4 + 0xb6, entity->x, entity->y - value1, entity->seed / -10000 - value2 - 20,
                      entity->facing, dx + vx, dy + vy, 0, 0, 0, GetEntityDMG(index, 0, 0), 0, 0, 1, index, 0);
        SetDerivative(0x74, (entity->facing + value2) % 4 + 0xb6, entity->x, entity->y - value1, entity->seed / -10000 - value2 - 20,
                      entity->facing, dx - vx, dy - vy, 0, 0, 0, GetEntityDMG(index, 0, 0), 0, 0, 1, index, 0);
        break;
    case 0x75:
        GetDirecVal(value2 % 4, 40, &dx, &dy);
        SetDerivative(0x75, 0xbd, entity->x + dx, entity->y + dy, entity->seed / -10000 - value2 - 20, entity->facing, 0, 0, 0, entity->x, entity->y,
                      GetEntityDMG(index, 0, 0), getSkillVal(0xb3) * 12 / 10, 0, 1, index, 0);
        break;
    case 0x76:
        GetDirecVal((entity->facing + value2) % 4, 30, &dx, &dy);
        GetDirecVal((entity->facing + value2 + 1) % 4, WINE_RAND(6) - 3, &vx, &vy);
        SetDerivative(0x76, 0x56, entity->x + dx, entity->y + dy, -20, entity->facing, dx + vx, dy + vy, 0, entity->x, entity->y, GetEntityDMG(index, 0, 0), 0, 0, 10,
                      index, 0);
        break;
    case 0x77:
        GetDirecVal(0, 1, &dx, &dy);
        GetDirecVal(0, 20, &vx, &vy);
        SetDerivative(0x6c, 0xa8, entity->x + vx, entity->y + vy, 0, entity->facing, dx, dy, 0, 0, 0, GetEntityDMG(index, 0, 0), 0, 0, getSkillVal(0xb3),
                      index, 0);
        GetDirecVal(1, 1, &dx, &dy);
        GetDirecVal(1, 20, &vx, &vy);
        SetDerivative(0x6c, 0xa9, entity->x + vx, entity->y + vy, 0, entity->facing, dx, dy, 0, 0, 0, GetEntityDMG(index, 0, 0), 0, 0, getSkillVal(0xb3),
                      index, 0);
        GetDirecVal(2, 1, &dx, &dy);
        GetDirecVal(2, 20, &vx, &vy);
        SetDerivative(0x6c, 0xaa, entity->x + vx, entity->y + vy, 0, entity->facing, dx, dy, 0, 0, 0, GetEntityDMG(index, 0, 0), 0, 0, getSkillVal(0xb3),
                      index, 0);
        GetDirecVal(3, 1, &dx, &dy);
        GetDirecVal(3, 20, &vx, &vy);
        SetDerivative(0x6c, 0xab, entity->x + vx, entity->y + vy, 0, entity->facing, dx, dy, 0, 0, 0, GetEntityDMG(index, 0, 0), 0, 0, getSkillVal(0xb3),
                      index, 0);
        break;
    case 0x78:
        GetDirecVal((entity->facing + value2) % 4, 20, &dx, &dy);
        GetDirecVal(entity->facing, 30, &vx, &vy);
        SetDerivative(0x78, 0xc2, entity->x + vx, entity->y + vy, -20, entity->facing, dx, dy, 0, entity->x, entity->y, GetEntityDMG(index, 0, 0),
                      getSkillVal(0xb5) / 10, 0, 1, index, 0);
        break;
    case 0x79:
        GetDirecVal(entity->facing, value2, &dx, &dy);
        RotatePos(0, 0, &dx, &dy, WINE_RAND(20) + value1 - 100);
        SetDerivative(0x79, 0x3d, entity->x, entity->y, -20, entity->facing, dx, dy, 0, entity->x, entity->y, GetEntityDMG(index, 0, 0), 0, 0, 1, index, 0);
        break;
    case 0x7a: {

        switch (WINE_RAND(3)) {
        case 0:
            spawnX = WINE_RAND(GetHScreenSizeX() - 40) + 40;
            spawnY = WINE_RAND(GetHScreenSizeY() - 40) + 40;
            break;
        case 1:
            spawnX = WINE_RAND(GetHScreenSizeX() - 40) + GetHScreenSizeX();
            spawnY = WINE_RAND(GetHScreenSizeY() - 40) + 40;
            break;
        case 2:
            spawnX = WINE_RAND(GetHScreenSizeX() - 40) + 40;
            spawnY = WINE_RAND(GetHScreenSizeY() - 40) + GetHScreenSizeY();
            break;
        case 3:
            spawnX = WINE_RAND(GetHScreenSizeX() - 40) + GetHScreenSizeX();
            spawnY = WINE_RAND(GetHScreenSizeY() - 40) + GetHScreenSizeY();
            break;
        }
        switch (WINE_RAND(2)) {
        case 1:
            SetDerivative(0x7a, 0x39, spawnX + RelPos.values[0], spawnY + RelPos.values[1], 0, entity->facing, 0, 0, 0, 0, 0,
                          GetEntityDMG(index, 0, 0), 0, 0, 10, index, 0);
            break;
        case 2:
            SetDerivative(0x7a, 0xb4, spawnX + RelPos.values[0], spawnY + RelPos.values[1], 0, entity->facing, 0, 0, 0, 0, 0,
                          GetEntityDMG(index, 0, 0), 0, 0, 10, index, 0);
            break;
        case 0:
            SetDerivative(0x7a, 0x3e, spawnX + RelPos.values[0], spawnY + RelPos.values[1], 0, entity->facing, 0, 0, 0, 0, 0,
                          GetEntityDMG(index, 0, 0), 0, 0, 10, index, 0);
            break;
        }
        break;
    }
    case 0x7b:
        if (Xion.record.attackBonus != 0) {
            Xion.record.attackBonus--;
            SetDerivative(0x7b, 0x7c, entity->x, entity->y, 0, entity->facing, 0, 0, 0, 0, 0, GetEntityDMG(index, 0, 0) + 10, 0, 0, 1, index, 0);
        }
        break;
    case 0x7c:
        if (Xion.record.attackBonus != 0) {
            Xion.record.attackBonus--;
            SetDerivative(0x7c, 0xcd, entity->x, entity->y, 0, entity->facing, 0, 0, 0, 0, 0, GetEntityDMG(index, 0, 0) + 10, 0, 0, 1, index, 0);
        }
        break;
    case 0x7d:
        GetDirecVal((entity->facing + value2) % 4, value1, &vx, &vy);
        SetDerivative(0x7d, 0xcc, entity->x + vx, entity->y + vy, 0, entity->facing, 0, 0, 0, entity->x, entity->y, GetEntityDMG(index, 0, 0), 0, 0, 1, index, 0);
        break;
    case 0x7e:
        GetDirecVal(entity->facing, value1, &dx, &dy);
        GetDirecVal(entity->facing, 20, &vx, &vy);
        SetDerivative(0x7e, 0xad, entity->x + dx, entity->y + dy, -20, entity->facing, vx, vy, 0, value2 + entity->facing, 0, GetEntityDMG(index, 0, 0), 40, 0, 1,
                      index, 0);
        break;
    case 0x7f:
        do {
            vx = WINE_RAND(4) - 2;
            vy = WINE_RAND(4) - 2;
        } while (vx == 0 && vy == 0);
        SetDerivative(0x7f, 0xad, entity->x, entity->y, -20, entity->facing, vx * 4 + (vx > 0 ? 15 : vx == 0 ? 0 : -15),
                      vy * 4 + (vy > 0 ? 15 : vy == 0 ? 0 : -15), 0, vx, vy, GetEntityDMG(index, 0, 0), 40, 0, 1, index, 0);
        break;
    case 0x82:
        GetDirecVal(entity->facing, 60, &dx, &dy);
        SetDerivative(0x82, value1, entity->x + dx, entity->y + dy, 0, entity->facing, 0, 0, 0, entity->x, entity->y, GetEntityDMG(index, 0, 0), 0, 4, 10, index, 0);
        break;
    case 0x83:
        GetDirecVal(entity->facing, 60, &dx, &dy);
        GetDirecVal(entity->facing, 10, &vx, &vy);
        /* sic: retail passes the facing as the height too */
        SetDerivative(0x83, 0x62, entity->x + dx, entity->y + dy, entity->facing, entity->facing, vx, vy, 0, entity->x, entity->y, GetEntityDMG(index, 0, 0), 0, 9, 40, index,
                      0);
        break;
    case 0x89:
        GetDirecVal(entity->facing, 30, &dx, &dy);
        GetDirecVal(entity->facing, 1, &vx, &vy);
        SetDerivative(0x89, entity->facing + 0xed, entity->x + dx, entity->y + dy, -20, entity->facing, vx, vy, 0, 0, 0, GetEntityDMG(index, 0, 0), 30, 0, 1,
                      index, 0);
        break;
    case 0x8a:
        GetDirecVal(entity->facing, 100, &dx, &dy);
        SetDerivative(0x8a, 0x52, entity->x + dx, entity->y + dy, 0, entity->facing, 0, 0, 0, 0, 0, GetEntityDMG(index, 0, 0), 0, 0, 1, index, 0);
        break;
    case 0x8b:
        GetDirecVal(entity->facing, 30, &dx, &dy);
        switch (entity->facing) {
        case 0:
            SetDerivative(0x60, 0xde, entity->x + dx, entity->y + dy, 0, 0, dx, dy, 0, 0, 0, GetEntityDMG(index, 0, 0), 0, 2, getSkillVal(0xb5) / 15,
                          index, 0);
            break;
        case 2:
            SetDerivative(0x60, 0xde, entity->x + dx, entity->y + dy, 0, 2, dx, dy, 0, 0, 0, GetEntityDMG(index, 0, 0), 0, 2, getSkillVal(0xb5) / 15,
                          index, 0);
            break;
        case 1:
            SetDerivative(0x8b, 0xdf, entity->x + dx, entity->y + dy, 0, 1, dx, dy, 0, 0, 0, GetEntityDMG(index, 0, 0), 0, 2, getSkillVal(0xb5) / 15,
                          index, 0);
            break;
        case 3:
            SetDerivative(0x8b, 0xde, entity->x + dx, entity->y + dy, 0, 3, dx, dy, 0, 0, 0, GetEntityDMG(index, 0, 0), 0, 2, getSkillVal(0xb5) / 15,
                          index, 0);
            break;
        }
        break;
    case 0x8d:
        GetDirecVal(entity->facing, value1, &vx, &vy);
        GetDirecVal(entity->facing, 40, &dx, &dy);
        SetDerivative(0x8d, 0xf8, entity->x + dx, entity->y + dy, 0, entity->facing, vx, vy, 0, 0, 0, GetEntityDMG(index, 0, 0), 20, 0, 1, index, 0);
        break;
    case 0x90:
        GetDirecVal(entity->facing, value1 - value2, &dx, &dy);
        SetDerivative(0x90, 0x23, entity->x + dx, entity->y + dy, -50, entity->facing, 0, 0, 0, 0, 0, GetEntityDMG(index, 0, 0), 0, 0, 0, index, 0);
        break;
    case 0x93:
        SetDerivative(0x93, value1, entity->x, entity->y, 0, entity->facing, 0, 0, 0, 0, 0, GetEntityDMG(index, 0, 0), getSkillVal(0xb3), 0, 1, index, 0);
        break;
    case 0x95:
        vx = 0;
        vy = 15;
        SetDerivative(0x95, 0x116, vx, vy, -20, entity->facing, 0, 0, getSkillVal(0xab) * 12, entity->x, entity->y,
                      getSkillVal(0xb8) * entity->signedUnk28 / 100, 0, 0, 1, index, 0);
        RotatePosEllipe(0, 0, &vx, &vy, 120);
        SetDerivative(0x95, 0x116, vx, vy, -20, entity->facing, 0, 0, getSkillVal(0xab) * 12, entity->x, entity->y,
                      getSkillVal(0xb8) * entity->signedUnk28 / 100, 0, 0, 1, index, 0);
        RotatePosEllipe(0, 0, &vx, &vy, 120);
        SetDerivative(0x95, 0x116, vx, vy, -20, entity->facing, 0, 0, getSkillVal(0xab) * 12, entity->x, entity->y,
                      getSkillVal(0xb8) * entity->signedUnk28 / 100, 0, 0, 1, index, 0);
        break;
    case 0x9a:
        for (i = 0; i < value1; i++) {
            count = 0;
            for (j = 1; j < gEntityCount; j++) {
                if (gEntity.entities[j].type != 0 && IsHeatableEntity(j) == 1 &&
                    gEntity.entities[j].xy[0] >= RelPos.values[0] && gEntity.entities[j].xy[1] >= RelPos.values[1] &&
                    gEntity.entities[j].xy[0] < RelPos.values[0] + GetScreenSizeX() &&
                    gEntity.entities[j].xy[1] < RelPos.values[1] + GetScreenSizeY())
                    count++;
            }
            if (count == 0)
                return;
            j = WINE_RAND(gEntityCount - 1) + 1;
            if (gEntity.entities[j].type != 0 && IsHeatableEntity(j) == 1 &&
                gEntity.entities[j].xy[0] >= RelPos.values[0] && gEntity.entities[j].xy[1] >= RelPos.values[1] &&
                gEntity.entities[j].xy[0] < RelPos.values[0] + GetScreenSizeX() &&
                gEntity.entities[j].xy[1] < RelPos.values[1] + GetScreenSizeY())
                SetAttack(index, j, GetEntityDMG(index, 0, 0), 0);
        }
        break;
    case 0x9b:
        SetDerivative(0x9b, 0x116, entity->x, entity->y, -80, entity->facing, 0, 0, getSkillVal(0xab) * 12, entity->x, entity->y,
                      GetEntityDMG(0, 0, 0), 0, 0, 1, index, 0);
        break;
    case 0x9e:
        SetDerivative(0x9e, 0xfb, entity->x, entity->y, 0, entity->facing, 0, 0, 0, entity->x, entity->y, GetEntityDMG(index, 0, 0), 0, 0, 1, index, 0);
        break;
    case 0xa0:
        count = getSkillAttVal(index);
        SetDerivativeVector(0xa0, value1, entity->x, entity->y, 0, entity->facing, value2, gEntity.entities[entity->targetIndex].xy[0] - entity->x, gEntity.entities[entity->targetIndex].xy[1] - entity->y, entity->signedUnk28 / 100, 0,
                            count, 10, index);
        break;
    case 0xa1:
        SetDerivativeVector(0xa1, 0xd3, gEntity.entities[entity->targetIndex].xy[0] + WINE_RAND(value2 * 2) - value2, gEntity.entities[entity->targetIndex].xy[1] + WINE_RAND(value2 * 2) - value2, 0,
                            entity->facing, 0, 0, 0, entity->signedUnk28 / 100, 0, 0, 1, index);
        break;
    case 0xa2: {
        short x;
        short y;

        for (i = 0; i < 100; i++) {
            x = gEntity.entities[entity->targetIndex].xy[0] + value2 * (WINE_RAND(1) * 2 - 1);
            y = gEntity.entities[entity->targetIndex].xy[1] + value2 * (WINE_RAND(1) * 2 - 1);
            if (IsMovable(&cumap, x, y) == 1) {
                entity->x = x;
                entity->y = y;
                return;
            }
        }
        break;
    }
    case 0xa4: {
        int spinX;
        int spinY;

        count = getSkillAttVal(index);
        dx = gEntity.entities[entity->targetIndex].xy[0] - entity->x;
        dy = gEntity.entities[entity->targetIndex].xy[1] - entity->y;
        spinX = value1;
        if (value1 > 100)
            spinX = 100 - value1;
        spinY = value2;
        if (value2 > 100)
            spinY = 100 - value2;
        ChangeToVector(&dx, &dy, 100);
        SetDerivative(0xa4, 0x3c, entity->x + dx, entity->y + dy, 0, entity->facing, spinX, spinY, 0, entity->x, entity->y, entity->maximumAttack, 0, 2, count,
                      index, 0);
        break;
    }
    case 0xa7:
        dx = gEntity.entities[entity->targetIndex].xy[0] - entity->x;
        dy = gEntity.entities[entity->targetIndex].xy[1] - entity->y;
        ChangeToVector(&dx, &dy, 30);
        if (value2 & 1)
            SetDerivativeVector(0xa7, 0x2e, gEntity.entities[entity->targetIndex].xy[0] - dy, gEntity.entities[entity->targetIndex].xy[1] + dx, 0, entity->facing, 0, 0, 0, entity->maximumAttack, 0, 0, 1, index);
        if (value2 & 2)
            SetDerivativeVector(0xa7, 0x2e, gEntity.entities[entity->targetIndex].xy[0] + dy, gEntity.entities[entity->targetIndex].xy[1] - dx, 0, entity->facing, 0, 0, 0, entity->maximumAttack, 0, 0, 1, index);
        break;
    case 0xa8:
        if (GetAISubState(index) != 0x10) {
            count = getSkillAttVal(index);
            SetAISubState(index, 0x10, count * 20, count);
            if (gEntity.entities[index].dominantDirection < 2)
                gEntity.entities[index].unk_101a[1] = 100;
            else
                gEntity.entities[index].unk_101a[1] = -100;
        }
        break;
    case 0xaa:
        dx = gEntity.entities[entity->targetIndex].xy[0] - entity->x;
        dy = gEntity.entities[entity->targetIndex].xy[1] - entity->y;
        ChangeToVector(&dx, &dy, value2);
        RotatePos(0, 0, &dx, &dy, WINE_RAND(10) + value1 - 95);
        DecideEnemyDiectPos(40, 15, &vx, &vy, entity->facing);
        SetDerivative(0xaa, value3, entity->x + vx, entity->y + vy, -35, entity->facing, dx, dy, 0, 0, 0, entity->maximumAttack, 100, 0, 1, index,
                      gEntity.entities[index].targetIndex);
        break;
    case 0xab:
        dx = gEntity.entities[entity->targetIndex].xy[0] - entity->x;
        dy = gEntity.entities[entity->targetIndex].xy[1] - entity->y;
        ChangeToVector(&dx, &dy, value2);
        RotatePos(0, 0, &dx, &dy, WINE_RAND(10) + value1 - 95);
        DecideEnemyDiectPos(30, 15, &vx, &vy, entity->facing);
        SetDerivative(0, value3, entity->x + vx, entity->y + vy, -35, entity->facing, dx, dy, 0, 0, 0, entity->maximumAttack, 100, 0, 1, index,
                      gEntity.entities[index].targetIndex);
        break;
    case 0xac:
        SetDerivative(0xac, 0x95, gEntity.entities[entity->targetIndex].xy[0], gEntity.entities[entity->targetIndex].xy[1], value1 * -10, entity->facing, 0, 0, value2, 0, 0, entity->maximumAttack, 0, 0, 0, index, 0);
        break;
    case 0xad:
        if (value1 != 0 && value1 == value2) {
            entity->targetX = gEntity.entities[entity->targetIndex].xy[0];
            entity->targetY = gEntity.entities[entity->targetIndex].xy[1];
        }
        dx = entity->targetX - entity->x;
        dy = entity->targetY - entity->y;
        entity->x += dx / value1;
        entity->y += dy / value1;
        break;
    case 0xae:
        dx = gEntity.entities[entity->targetIndex].xy[0] - entity->x;
        dy = gEntity.entities[entity->targetIndex].xy[1] - entity->y;
        ChangeToVector(&dx, &dy, value2);
        RotatePos(0, 0, &dx, &dy, WINE_RAND(10) + value1 - 95);
        DecideEnemyDiectPos(30, 15, &vx, &vy, entity->facing);
        if (entity->facing & 1)
            value3++;
        SetDerivative(0, value3, entity->x + vx, entity->y + vy, -35, entity->facing, dx, dy, 0, 0, 0, entity->maximumAttack, 100,
                      0, 1, index, gEntity.entities[index].targetIndex);
        break;
    case 0xaf:
        SetDerivative(0xaf, value2, gEntity.entities[entity->targetIndex].xy[0] + WINE_RAND(value1 * 2) - value1, gEntity.entities[entity->targetIndex].xy[1] + WINE_RAND(value1 * 2) - value1, 0,
                      entity->facing, 0, 0, 0, 0, 0, entity->maximumAttack, 0, 0, 0, index, gEntity.entities[index].targetIndex);
        break;
    case 0xb0:
        dx = gEntity.entities[entity->targetIndex].xy[0] - entity->x;
        dy = gEntity.entities[entity->targetIndex].xy[1] - entity->y;
        ChangeToVector(&dx, &dy, value2);
        DecideEnemyDiectPos(30, 15, &vx, &vy, entity->facing);
        SetDerivative(0xb0, value3, entity->x + vx, entity->y + vy, -35, entity->facing, dx, dy, 0, 0, 0, entity->maximumAttack, value1, 0, 1,
                      index, gEntity.entities[index].targetIndex);
        break;
    case 0xb1:
        dx = gEntity.entities[entity->targetIndex].xy[0] - entity->x;
        dy = gEntity.entities[entity->targetIndex].xy[1] - entity->y;
        ChangeToVector(&dx, &dy, value2);
        RotatePos(0, 0, &dx, &dy, WINE_RAND(10) + value1 - 95);
        DecideEnemyDiectPos(40, 15, &vx, &vy, entity->facing);
        SetDerivative(0xb1, value3, entity->x + vx, entity->y + vy, -40, entity->facing, dx, dy, 0, 0, 0, entity->maximumAttack, 0, 1, 1, index,
                      gEntity.entities[index].targetIndex);
        break;
    case 0xb2:
        dx = gEntity.entities[entity->targetIndex].xy[0] - entity->x;
        dy = gEntity.entities[entity->targetIndex].xy[1] - entity->y;
        dx /= 8;
        dy /= 8;
        SetDerivative(0xb2, value1, entity->x, entity->y, -40, entity->facing, dx, dy, -30, 0, 0, entity->maximumAttack, 0, 0, 1, index,
                      gEntity.entities[index].targetIndex);
        break;
    case 0xb3:
        SetDerivative(0xb3, value1, gEntity.entities[entity->targetIndex].xy[0] + WINE_RAND(20) - 10, gEntity.entities[entity->targetIndex].xy[1] + WINE_RAND(20) - 10, -1000, entity->facing, 0, 0, value3,
                      0, 0, entity->maximumAttack, 0, value2, 0, index, gEntity.entities[index].targetIndex);
        break;
    case 0xb4:
        SetDerivative(0xb3, value1, gEntity.entities[entity->targetIndex].xy[0] + WINE_RAND(200) - 100, gEntity.entities[entity->targetIndex].xy[1] + WINE_RAND(200) - 100, -1000, entity->facing, 0, 0,
                      value3 / 2, 0, 0, entity->maximumAttack, 0, value2, 0, index, gEntity.entities[index].targetIndex);
        break;
    case 0xb5:
        do {
            dx = gEntity.entities[0].x + 100 - WINE_RAND(200);
            dy = gEntity.entities[0].y + 100 - WINE_RAND(200);
        } while (IsMovable(&cumap, dx, dx) != 1); /* sic: retail passes dx for both coordinates */
        SetDerivative(0xb5, value1, dx, dy, 0, entity->facing, 0, 0, 0, 0, 0, entity->maximumAttack, 0, value2, 0, index,
                      gEntity.entities[index].targetIndex);
        break;
    case 0xbc:
        dx = gEntity.entities[entity->targetIndex].xy[0] - entity->x;
        dy = gEntity.entities[entity->targetIndex].xy[1] - entity->y;
        ChangeToVector(&dx, &dy, value1);
        SetDerivative(0x78, 0xc2, entity->x, entity->y, -20, entity->facing, dx, dy, 0, entity->x, entity->y, GetEntityDMG(index, 0, 0), 0, 0, value2, index, 0);
        break;
    case 0xc8:
        GetDirecVal(entity->facing, value2, &dx, &dy);
        CallEffectSet(value1, entity->x + dx, entity->y + entity->seed / -10000 + dy, 0, 1);
        break;
    case 0xc9:
        GetDirecVal(entity->facing, value2, &dx, &dy);
        CallEffectSet(value1 + entity->facing, entity->x + dx, entity->y + dy, 0, 1);
        break;
    case 0xca:
        for (i = 0; i < 10; i++)
            CallEffectSetFrame(0xfe, entity->x, entity->y - value1 / 2 - i * value1, 0, i % 3, value2);
        break;
    case 0xcb:
        vy = 5;   /* retail keeps the shared count in vy's slot */
        SetDerivative(0xcb, 0xff, entity->x, entity->y, 0, entity->facing, 0, 0, 0, 0, 0, GetEntityDMG(index, 0, 0), 0, 0, vy, index, 0);
        for (i = 0; i < 10; i++)
            CallEffectSetFrame(0xfe, entity->x, entity->y - value1 / 2 - i * value1, 0, i % 3, vy);
        break;
    case 0xcc:
        GetDirecVal(entity->facing, (entity->facing & 1) ? 100 : 50, &dx, &dy);
        SetDerivative(0xcc, 0xff, entity->x + dx, entity->y + dy, 0, entity->facing, 0, 0, 0, 0, 0, GetEntityDMG(index, 0, 0), 0, 0, 3, index, 0);
        for (i = 0; i < 10; i++)
            CallEffectSetFrame(0xfe, entity->x + dx, entity->y + dy - 29 - i * 58, 0, i % 3, 9);
        break;
    case 0xcd:
        CallEffectSet(value1, entity->x, entity->y + entity->seed / -10000 - value2, 0, 1);
        break;
    case 0xd0:
        if (entity->repeatCount != 0) {
            entity->repeatCount--;
            SetEntityMotionFrame(value1 < 2 ? 0 : value1 - 1, index);
        }
        break;
    case 0xd1:
        /* vx holds the summoned entity's index (retail keeps it in vx's stack slot) */
        for (i = 0; i < 2; i++) {
            vx = GetEntityKind(200, i);
            if (gEntity.entities[vx].kind == value2) {
                SetAIState(vx, 0x38);
                gEntity.entities[vx].selectedAttack = value1 - 5;
                gEntity.entities[vx].repeatCount = getSkillVal(0xb2) / 10;
                gEntity.entities[vx].maximumAttack = GetEntityDMG(index, 0, 0);
                break;
            }
        }
        break;
    case 0xd2:
        dx = gEntity.entities[entity->targetIndex].xy[0] - entity->x;
        dy = gEntity.entities[entity->targetIndex].xy[1] - entity->y;
        ChangeToVector(&dx, &dy, value2);
        RotatePos(0, 0, &dx, &dy, WINE_RAND(10) + value1 - 95);
        DecideEnemyDiectPos(40, 15, &vx, &vy, entity->facing);
        SetDerivative(0xd2, value3 + 1, entity->x + vx, entity->y + vy, 0, entity->facing, dx, dy, 0, entity->x, entity->y, GetEntityDMG(index, 0, 0), 0, 7, 10, index,
                      gEntity.entities[index].targetIndex);
        break;
    case 0xd3:
        for (i = -90; i < 120; i += 30) {
            dx = gEntity.entities[entity->targetIndex].xy[0] - entity->x;
            dy = gEntity.entities[entity->targetIndex].xy[1] - entity->y;
            ChangeToVector(&dx, &dy, 30);
            RotatePos(0, 0, &dx, &dy, i + WINE_RAND(10) - 5);
            DecideEnemyDiectPos(40, 15, &vx, &vy, entity->facing);
            SetDerivative(0xd3, 0x57, entity->x + vx, entity->y + vy, -40, entity->facing, dx, dy, 0, 0, 0, entity->maximumAttack, 0, 3,
                          getSkillValInTaable(0xbd) / 15, index, gEntity.entities[index].targetIndex);
        }
        break;
    case 0xd4:
        vx = GetAttackAbleEntityInScreen();   /* sic: retail stores the pick and never reads it */
        SetDerivative(0xd4, 0x2a, entity->x, entity->y, -80, entity->facing, 0, 0, -100, 0, 0, entity->maximumAttack, 100, 0, 1, index,
                      gEntity.entities[index].targetIndex);
        break;
    }
}
