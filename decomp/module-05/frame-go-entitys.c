#include "../include/enemy-town.h"
#include "../include/map.h"
#include "../include/primitive.h"
#include "../include/geometry.h"
#include "../include/resource.h"
/* Local copy of include/entity.h with the 0x1018 record array. */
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
        /* 0x1018: two (x, y) records. [0] is SetAISubState's (x, y) pair (x = the sub-state frame
           counter, GetAISubStateFrame), [1].x the sub-state 16 drift. Retail reads 0x101c through its own
           +0x101c base (pool word 0x2120 = stride + 0x101c), the element-1 form, not as a scalar member
           after the frame counter. */
        EntityPosition unk_1018[2];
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
_Static_assert(__builtin_offsetof(Entity, unk_1018) == 0x1018, "entity AI sub-state records");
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
#include "../include/player.h"
#include "../include/world-globals.h"

extern unsigned char SelectedShortCut;
extern int frame;

extern void BossAI(int entity);
extern int DistanceCheck(int x1, int y1, int x2, int y2);
extern void EnemyAI(int entity);
extern void EntityDeadCheck(int entity);
extern void EntityStateFrameGo(int entity);
extern void FrameGoDropItem(void);
extern void FrameGoShortCutCoolTime(void);
extern int GetAIState(int entity);
extern int GetAISubState(int entity);
extern int GetMenuStateVal(int depth);
extern int GetMotionState(int entity);
extern int GetStanceChangeSkillIndex(int entity, int motion, int facing);
extern int IsMovable(const Map *map, int x, int y);
extern int LoadEvent(int event);
extern void OperateAniDigit(void);
extern void OperateAttackecEffect(void);
extern void OperateDerivative(void);
extern void OperateDungeon(void);
extern void OperateEnemyTown(void);
extern void PullEntityOnPivot(int entity, int x, int y, int distance);
extern void RecallAI(int entity);
extern void RegenEnemy(int entity);
extern void SetAIState(int entity, int state);
extern void SetAISubState(int entity, int state, int unk_2, int unk_3);
extern void SetAniDigit(int number, int x, int y, int kind, int flag);
extern int SetAttack(int attacker, int target, int damage, int silent);
extern void StateChangeOneSelf(int entity);
extern void StateChangeToOthers(int entity);
extern void StateGoEffectSet(void);
extern int WINE_MOD(int value, int divisor);
extern int WINE_RAND(int range);
extern int WINE_SIN(int angle);

/* FrameGoEntitys 0x3d220: per-frame entity update. */
void FrameGoEntitys(void)
{
    int i;

    if (WINE_MOD(frame, Xion.record.simulationIntervalTenths / 10) == 0) {
        OperateEnemyTown();
        OperateDungeon();
        StateGoEffectSet();
        FrameGoDropItem();
        FrameGoShortCutCoolTime();
        OperateAniDigit();
        OperateDerivative();
        OperateAttackecEffect();
        if (Xion.record.questAction != 0 && --Xion.record.questAction == 0)
            LoadEvent(++Xion.record.mainQuest);
        for (i = 0; i < gEntityCount; i++) {
            if (gEntity.entities[i].hitCooldown != 0)
                gEntity.entities[i].hitCooldown--;
            if (gEntity.entities[i].type == 0)
                gEntity.entities[i].previousShape = gEntity.entities[i].shape;
            gEntity.entities[i].previousX = gEntity.entities[i].lastX;
            gEntity.entities[i].previousY = gEntity.entities[i].lastY;
            if (gEntity.entities[i].type == 0) {
                EntityKindDataRecord *kind = &gEntityKindData[gEntity.entities[i].partKind];
                MotionSet *sets = kind->sets;
                int motion = GetMotionState(i);
                gEntity.entities[i].shape = sets[GetStanceChangeSkillIndex(i, motion, gEntity.entities[i].facing)].steps[gEntity.entities[i].motionFrame].frame;
            }
            gEntity.entities[i].lastX = gEntity.entities[i].x;
            gEntity.entities[i].lastY = gEntity.entities[i].y;
        }
        /* unk_8768/unk_876a are signed regen amounts (ldrsh); the header declares them unsigned. */
        if (frame % 48 == 1) {
            int value = gEntity.entities[0].health + (short)Xion.record.healthRegen;
            if (value <= gEntity.entities[0].maximumHealth)
                gEntity.entities[0].health = value;
            else
                gEntity.entities[0].health = gEntity.entities[0].maximumHealth;
        } else if (frame % 48 == 25) {
            Xion.record.manaResource.current += (short)Xion.record.manaRegen;
            if (Xion.record.manaResource.current > Xion.record.manaResource.maximum)
                Xion.record.manaResource.current = Xion.record.manaResource.maximum;
        }
        for (i = 0; i < gEntityCount; i++)
            EntityStateFrameGo(i);
        if (gEntity.entities[0].aiKey != 0xffff) {
            SetAIState(0, gEntity.entities[0].aiKey);
            gEntity.entities[0].aiKey = -1;
        }
        if (Xion.record.stanceEnabled > 0)
            Xion.record.stanceEnabled--;
        if (GetMenuStateVal(0) == 2) {
            for (i = 1; i < gEntityCount; i++) {
                if (gEntity.entities[i].costumeEffects[30] != 0) {
                    gEntity.entities[i].costumeEffects[30]--;
                    continue;
                }
                if (GetAISubState(i) == 16) {
                    int dx;
                    int dy;

                    gEntity.entities[i].x += gEntity.entities[i].unk_1018[1].x;
                    if (gEntity.entities[gEntity.entities[i].targetIndex].x > gEntity.entities[i].x)
                        gEntity.entities[i].unk_1018[1].x += 10;
                    else
                        gEntity.entities[i].unk_1018[1].x -= 10;
                    if (gEntity.entities[i].unk_1018[1].x > 100)
                        gEntity.entities[i].unk_1018[1].x = 100;
                    if (gEntity.entities[i].unk_1018[1].x < -100)
                        gEntity.entities[i].unk_1018[1].x = -100;
                    if (gEntity.entities[i].unk_1018[1].x == 0)
                        gEntity.entities[i].y = gEntity.entities[i].y - 50 + WINE_RAND(100);
                    if (gEntity.entities[i].unk_1018[1].x > 0) {
                        if (gEntity.entities[i].facing == 3)
                            gEntity.entities[i].facing = 0;
                        if (gEntity.entities[i].facing == 2)
                            gEntity.entities[i].facing = 1;
                    } else {
                        if (gEntity.entities[i].facing == 0)
                            gEntity.entities[i].facing = 3;
                        if (gEntity.entities[i].facing == 1)
                            gEntity.entities[i].facing = 2;
                    }
                    if (gEntity.entities[i].unk_1018[0].x > 1) {
                        gEntity.entities[i].unk_1018[0].x--;
                    } else {
                        dx = gEntity.entities[i].x - RelPos.values[0];
                        if (dx > -100 && dx < cumap.width * 20 + 100) {
                            dy = gEntity.entities[i].y - RelPos.values[1];
                            if (dy > -100 && dy < cumap.height * 20 + 100)
                                continue;
                        }
                        SetAISubState(i, 0, 0, 0);
                        SetAIState(i, 0);
                        do {
                            gEntity.entities[i].x = WINE_RAND(cumap.width * 20 - 1);
                            gEntity.entities[i].y = WINE_RAND(cumap.height * 20 - 1);
                        } while (IsMovable(&cumap, gEntity.entities[i].x, gEntity.entities[i].y) != 1);
                    }
                }
                if (GetAISubState(i) == 1) {
                    gEntity.entities[i].unk_1018[0].x--;
                    continue;
                }
                if (GetAISubState(i) == 19)
                    continue;
                if (GetAISubState(i) == 2) {
                    gEntity.entities[i].unk_1018[0].x--;
                    continue;
                }
                if (GetAISubState(i) == 3) {
                    if (--gEntity.entities[i].unk_1018[0].x % 10 == 5)
                        SetAttack(0, i, gEntity.entities[i].unk_1018[0].y / 10, 1);
                }
                if (GetAISubState(i) == 5) {
                    if (--gEntity.entities[i].unk_1018[0].x % 2 == 1)
                        SetAttack(0, i, gEntity.entities[i].unk_1018[0].y / 10, 1);
                    continue;
                }
                if (GetAISubState(i) == 9) {
                    if (--gEntity.entities[i].unk_1018[0].x % 10 == 5)
                        SetAttack(0, i, gEntity.entities[i].unk_1018[0].y / 10, 1);
                }
                if (GetAISubState(i) == 4) {
                    if (--gEntity.entities[i].unk_1018[0].x % 10 == 5) {
                        switch (gEntity.entities[i].type) {
                        case 0:
                        case 13:
                            SetAttack(0, i, gEntity.entities[i].maximumHealth / 50, 1);
                            break;
                        default:
                            SetAttack(0, i, gEntity.entities[i].maximumHealth / 10, 1);
                            break;
                        }
                    }
                }
                if (GetAISubState(i) == 6) {
                    gEntity.entities[i].unk_1018[0].x--;
                    continue;
                }
                if (GetAISubState(i) == 14) {
                    int distance = DistanceCheck(gEntity.entities[0].x, gEntity.entities[0].y,
                                                 gEntity.entities[i].x, gEntity.entities[i].y);

                    if (gEntity.entities[i].unk_1018[0].x > 53)
                        gEntity.entities[i].seed += (500000 - gEntity.entities[i].seed) / 2;
                    else
                        gEntity.entities[i].seed = WINE_SIN((gEntity.entities[i].unk_1018[0].x + i) * 3) * 20 + 500000;
                    if (distance > 200)
                        PullEntityOnPivot(i, gEntity.entities[0].x, gEntity.entities[0].y, distance / -10);
                    gEntity.entities[i].unk_1018[0].x--;
                    continue;
                }
                if (GetAISubState(i) == 7)
                    gEntity.entities[i].unk_1018[0].x--;
                if (GetAISubState(i) == 8) {
                    if (--gEntity.entities[i].unk_1018[0].x % 12 == 6)
                        SetAttack(0, i, gEntity.entities[i].unk_1018[0].y, 1);
                }
                if (gEntity.entities[i].active != 0) {
                    switch (gEntity.entities[i].type) {
                    case 13:
                        BossAI(i);
                        break;
                    case 200:
                        RecallAI(i);
                        break;
                    case 255:
                        break;
                    default:
                        EnemyAI(i);
                        break;
                    }
                }
            }
        }
        /* unk_8816[2] and [3] (Player+0x8818/0x8819): HP drain and regen per 12 frames. */
        if (Xion.record.unk_8816[2] != 0 && frame % 12 == 0) {
            SetAniDigit(Xion.record.unk_8816[2], gEntity.entities[0].x,
                        gEntity.entities[0].y - gEntity.entities[0].height - 20 + gEntity.entities[0].seed / -10000,
                        0, 5);
            if (gEntity.entities[0].health - Xion.record.unk_8816[2] < 0)
                gEntity.entities[0].health = 0;
            else
                gEntity.entities[0].health -= Xion.record.unk_8816[2];
        }
        if (Xion.record.unk_8816[3] != 0 && frame % 12 == 0) {
            SetAniDigit(Xion.record.unk_8816[3], gEntity.entities[0].x,
                        gEntity.entities[0].y - gEntity.entities[0].height - 20 + gEntity.entities[0].seed / -10000,
                        0, 3);
            gEntity.entities[0].health += Xion.record.unk_8816[3];
            if (gEntity.entities[0].health > gEntity.entities[0].maximumHealth)
                gEntity.entities[0].health = gEntity.entities[0].maximumHealth;
        }
        i = 0;
        do {
            if (gEntity.entities[i].active != 0) {
                if (gEntity.entities[i].invulnerabilityTimer != 0)
                    gEntity.entities[i].invulnerabilityTimer--;
                if (gEnemyTown.wave == 255)
                    RegenEnemy(i);
                StateChangeOneSelf(i);
            }
            i++;
        } while (i != 25);
        i = 0;
        do {
            if (gEntity.entities[i].active != 0 && GetAIState(i) != 3 && GetAIState(i) != 35 &&
                GetAIState(i) != 50)
                StateChangeToOthers(i);
            i++;
        } while (i != 25);
        if (SelectedShortCut >= 116)
            SelectedShortCut &= 1;
        else if (SelectedShortCut == 108 || SelectedShortCut == 109)
            SelectedShortCut = (SelectedShortCut ^ 1) + 2;
        else if (SelectedShortCut >= 100)
            SelectedShortCut += 2;
    } else {
        FrameGoShortCutCoolTime();
        EntityStateFrameGo(0);
        StateChangeOneSelf(0);
        for (i = 0; i < 25; i++) {
            if (gEntity.entities[i].active != 0)
                StateChangeToOthers(i);
        }
    }
    if (GetMenuStateVal(0) == 2) {
        for (i = 0; i < gEntityCount; i++)
            EntityDeadCheck(i);
    }
}
