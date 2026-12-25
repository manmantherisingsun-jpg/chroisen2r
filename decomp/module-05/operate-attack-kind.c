#include "../include/primitive.h"
#include "../include/entity.h"
#include "../include/geometry.h"
#include "../include/player.h"
#include "../include/world-globals.h"

enum {
    AI_STATE_STUN = 4,         /* AI states (invented readings) */
    AI_STATE_GRABBED = 57,
    AI_STATE_PULLED = 60,
    AI_STATE_LIFTED = 61,
    AI_SUBSTATE_GRAB = 11,
    AI_SUBSTATE_HOLD = 12,
    AI_SUBSTATE_SLOWED = 14,
    ENTITY_TYPE_BOSS = 13,
    AREA_RING = 255,           /* radius codes: 255 ring by distance, 254 ring in the facing cross */
    AREA_CROSS = 254,
    HEAVY_SEED = 800000,       /* entities whose seed reaches this are not moved (invented reading) */
    EFFECT_DIZZY = 93
};

#define MAX(a, b) ((a) > (b) ? (a) : (b))

extern int GetEntityKindGroup(int);
extern int GetAIState(int);
extern int GetAISubState(int);
extern int SetAIState(int, int);
extern void SetAISubState(int, int, int, int);
extern int SetAttack(int, int, int, int);
extern int GetEntityDMG(int, int, int);
extern int DistanceCheck(int x1, int y1, int x2, int y2);
extern int GetCrossDirect(int, int, int, int);
extern void getAttackRect(unsigned, int, int, int, int, int, int *);
extern int IsInHeatArea(int, int *);
extern int IsHeatableEntityKind(int, int);
extern int IsHeatableEntity(int);
extern int getSkillVal(int);
extern void ImpactEntity(int, int, int, int);
extern void ImpactEntityVector(int, int, int, int, int, int, int);
extern void RotatePosEntity(int, int, short *, short *, int);
extern void PullEntityOnPivot(int, int, int, int);
extern int GetRelRectInDirect(int, int, int, int, int);
extern void ChangeToVector(int *, int *, int);
extern void SetDerivative(int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int);
extern int CallEffectSet(int, int, int, int, int);
extern int GetScreenSizeX(void);
extern int GetScreenSizeY(void);
extern int WINE_RAND(int);
extern int WINE_DIV_I(int, int);
extern int WINE_ROOT(int);

/* The attack-area test for entity i; retail inlines it (no symbol). */
static int IsInAttackArea(int i, int direction, int x, int y, int reach, int length, int radius)
{
    int rect[4];
    int distance;
    int inArea;

    if (radius == AREA_RING) {
        inArea = 1;
        if (length != AREA_RING) {
            distance = DistanceCheck(x, y, gEntity.entities[i].xy[0], gEntity.entities[i].xy[1]);
            if (distance < reach)
                inArea = 0;
            else
                inArea = distance < length + getSkillVal(181) * 2;
        }
    } else if (radius == AREA_CROSS) {
        distance = DistanceCheck(x, y, gEntity.entities[i].xy[0], gEntity.entities[i].xy[1]);
        if (distance < reach || distance >= length) {
            inArea = 0;
        } else {
            GetCrossDirect(x, y, gEntity.entities[i].xy[0], gEntity.entities[i].xy[1]);
            inArea = direction == GetCrossDirect(x, y, gEntity.entities[i].xy[0], gEntity.entities[i].xy[1]);
        }
    } else {
        getAttackRect(direction, x, y, reach, length, radius, rect);
        inArea = IsInHeatArea(i, rect) != 0;
    }
    return inArea;
}

int OperateAttackKind(int kind, int value1, int value2, int value3, int attacker, int direction, int x, int y,
                      int reach, int length, int radius, int explicitDamage, int damageMode)
{
    Entity *attackerEntity = &gEntity.entities[attacker];
    int facing = attackerEntity->facing;
    int hit = 0;
    int i;
    int inArea;
    int distance;
    int dx, dy;
    Entity *target;
    int knockback;

    if (kind == 0)
        return hit;
    for (i = 0; i < gEntityCount; i++) {
        target = &gEntity.entities[i];
        if (GetEntityKindGroup(attacker) == GetEntityKindGroup(i))
            continue;
        inArea = IsInAttackArea(i, direction, x, y, reach, length, radius);
        if (kind == 33 && inArea != 0) {
            if (GetEntityKindGroup(attacker) & GetEntityKindGroup(i))
                target->hitCooldown += value1;
        }
        if (IsHeatableEntityKind(attacker, i) == 0)
            continue;
        if (target->unsignedProbability == 0)
            target->unsignedProbability = 250;
        switch (kind) {
        case 57:
            if (attackerEntity->aiSubState == AI_SUBSTATE_HOLD || GetAIState(i) == AI_STATE_GRABBED)
                SetAIState(i, 0);
            else
                continue;
            /* fall through */
        case 1:
        case 11:
        case 14:
        case 19:
        case 20:
        case 24:
            if (inArea == 1 && target->seed < HEAVY_SEED) {
                if (SetAttack(attacker, i, GetEntityDMG(attacker, explicitDamage, damageMode), 0) == 1) {
                    if (GetAIState(i) == AI_STATE_STUN) {
                        if (value3 > 0) {
                            knockback = target->verticalVelocity;
                            target->verticalVelocity = knockback + ((value3 * 40 + WINE_RAND(value3 * 10) - value3 * 10 / 2) * 70 / 100);
                            ImpactEntity(attacker, i, WINE_DIV_I((value1 - value2) * 100, target->unsignedProbability * 10), inArea);
                        } else {
                            ImpactEntity(attacker, i, WINE_DIV_I((value1 - value2) * 1000, target->unsignedProbability * 20), inArea);
                        }
                    } else if (value3 > 0) {
                        SetAIState(i, AI_STATE_STUN);
                        ImpactEntity(attacker, i, WINE_DIV_I((value1 - value2) * 100, target->unsignedProbability * 10), inArea);
                        target->verticalVelocity = (value3 * 40 + WINE_RAND(value3 * 10) - value3 * 10 / 2) * 10 / (WINE_ROOT(target->unsignedProbability) + 1);
                        target->seed = WINE_RAND(20000) + 40000;
                    } else {
                        ImpactEntity(attacker, i, value1 - value2, 0);
                    }
                    if (kind == 11) {
                        if (getSkillVal(182) >= WINE_RAND(100) && target->type != ENTITY_TYPE_BOSS)
                            SetAISubState(i, 1, getSkillVal(171) * 12, 0);
                    }
                    if (kind == 14) {
                        SetAISubState(i, 8, getSkillVal(171) * 12,
                                      getSkillVal(152) * ((int)Xion.record.magicalAttackMax + (int)Xion.record.magicalAttackMin) / 200);
                    }
                    if (kind == 19) {
                        SetAISubState(i, 3, 120, GetEntityDMG(attacker, explicitDamage, damageMode));
                    }
                    if (kind == 20) {
                        SetAISubState(i, 9, 120, getSkillVal(151) * GetEntityDMG(attacker, explicitDamage, damageMode) / 100);
                    }
                    if (kind == 24) {
                        SetAISubState(i, 5, 12, getSkillVal(152) * ((int)Xion.record.magicalAttackMax + (int)Xion.record.magicalAttackMin) / 200);
                    }
                }
                hit = 1;
            }
            break;
        case 2:
            if (inArea == 1 && target->seed < HEAVY_SEED) {
                SetAttack(attacker, i, GetEntityDMG(attacker, explicitDamage, damageMode), 0);
                if (GetAISubState(i) == AI_SUBSTATE_SLOWED)
                    SetAISubState(i, 0, 0, 0);
                if (GetAIState(i) == AI_STATE_STUN) {
                    if (value3 > 0) {
                        knockback = target->verticalVelocity;
                        target->verticalVelocity = knockback + ((value3 * 40 + WINE_RAND(value3 * 10) - value3 * 10 / 2) * 70 / 100);
                        ImpactEntityVector(x, y, i, WINE_DIV_I((value1 - value2) * 100, target->unsignedProbability * 10), 1,
                                           target->xy[0] - attackerEntity->xy[0], target->xy[1] - attackerEntity->xy[1]);
                    } else {
                        ImpactEntityVector(x, y, i, WINE_DIV_I((value1 - value2) * 1000, target->unsignedProbability * 20), 1,
                                           target->xy[0] - attackerEntity->xy[0], target->xy[1] - attackerEntity->xy[1]);
                    }
                } else if (value3 > 0) {
                    SetAIState(i, AI_STATE_STUN);
                    ImpactEntityVector(x, y, i, WINE_DIV_I((value1 - value2) * 100, target->unsignedProbability * 10), 1,
                                       target->xy[0] - attackerEntity->xy[0], target->xy[1] - attackerEntity->xy[1]);
                    target->verticalVelocity = WINE_DIV_I((value3 * 40 + WINE_RAND(value3 * 10) - value3 * 10 / 2) * 10,
                                                            WINE_ROOT(target->unsignedProbability) + 1);
                    target->seed = WINE_RAND(20000) + 40000;
                } else {
                    ImpactEntityVector(x, y, i, value1 - value2, 0, target->xy[0] - attackerEntity->xy[0],
                                       target->xy[1] - attackerEntity->xy[1]);
                }
                hit = 1;
            }
            break;
        case 3:
            if (inArea == 1)
                target->aiTimer += value1;
            break;
        case 5:
            if (inArea == 1) {
                SetAttack(attacker, i, GetEntityDMG(attacker, explicitDamage, damageMode), 0);
                if (GetAIState(i) == AI_STATE_STUN) {
                    knockback = target->verticalVelocity;
                    target->verticalVelocity = knockback + -(value2 * 80 + WINE_RAND(value2 * 10) - value2 * 10 / 2);
                    ImpactEntity(attacker, i, WINE_DIV_I(value1 * 100, target->unsignedProbability * 10), inArea);
                } else {
                    SetAIState(i, AI_STATE_STUN);
                    if (target->unsignedProbability == 0)
                        target->unsignedProbability = 1;
                    ImpactEntity(attacker, i, WINE_DIV_I(value1 * 100, target->unsignedProbability * 10), 1);
                    target->verticalVelocity = -(value2 * 40 + WINE_RAND(value2 * 10) - value2 * 10 / 2) * 20 / WINE_ROOT(target->unsignedProbability);
                    target->seed = WINE_RAND(20000) + 40000;
                }
                hit = 1;
            }
            break;
        case 6:
            if (inArea == 1 && target->seed < HEAVY_SEED) {
                SetAttack(attacker, i, GetEntityDMG(attacker, explicitDamage, damageMode), 0);
                if (GetAIState(i) == AI_STATE_STUN) {
                    knockback = target->verticalVelocity;
                    target->verticalVelocity = knockback + ((value2 * 40 + WINE_RAND(value2 * 10) - value2 * 10 / 2) * 70 / 100);
                    ImpactEntity(attacker, i, value1 / 10, inArea);
                } else {
                    SetAIState(i, AI_STATE_STUN);
                    ImpactEntity(attacker, i, value1 / 10, inArea);
                    target->verticalVelocity = (value2 * 40 + WINE_RAND(value2 * 10) - value2 * 10 / 2) * 10 / (WINE_ROOT(100) + 1);
                    target->seed = WINE_RAND(20000) + 40000;
                }
                hit = 1;
            }
            break;
        case 7:
            if (attackerEntity->aiSubState == AI_SUBSTATE_GRAB && inArea == 1 && target->seed < HEAVY_SEED) {
                SetAIState(i, AI_STATE_GRABBED);
                target->ownerIndex = attacker;
                SetAISubState(attacker, AI_SUBSTATE_HOLD, 0, 0);
                target->facing = (facing + 2) & 3;
                target->xy[0] = x;
                target->xy[1] = y;
                hit = 1;
                switch (facing) {
                case 0:
                    target->xy[1] = y - MAX(value1, 25);
                    break;
                case 1:
                    target->xy[0] = x + MAX(value1, 25);
                    break;
                case 2:
                    target->xy[1] = y + MAX(value1, 25);
                    break;
                case 3:
                    target->xy[0] = x - MAX(value1, 25);
                    break;
                }
            }
            break;
        case 8:
            if (inArea == 1 && target->seed < HEAVY_SEED) {
                RotatePosEntity(x, y, &target->xy[0], &target->xy[1], value1);
                hit = 1;
            }
            break;
        case 9:
            if (inArea == 1 && target->seed < HEAVY_SEED) {
                if (GetAIState(i) == AI_STATE_STUN) {
                    knockback = target->verticalVelocity;
                    target->verticalVelocity = knockback + (value1 * 40 + WINE_RAND(value1 * 10) - value1 * 10 / 2);
                    ImpactEntity(attacker, i, value1 * 100 / (target->unsignedProbability * 10), inArea);
                } else {
                    SetAIState(i, AI_STATE_STUN);
                    ImpactEntity(attacker, i, value1 * 100 / (target->unsignedProbability * 10), inArea);
                    target->verticalVelocity = (value2 * 40 + WINE_RAND(value2 * 10) - value2 * 10 / 2) * 10 / (WINE_ROOT(target->unsignedProbability) + 1);
                    target->seed = WINE_RAND(20000) + 40000;
                }
                hit = 1;
            }
            break;
        case 10:
            if (inArea == 1 && target->seed < HEAVY_SEED) {
                dx = 0;
                if (GetAIState(i) == AI_STATE_GRABBED)
                    dx = 1;
                SetAttack(attacker, i, GetEntityDMG(attacker, explicitDamage, damageMode), 0);
                if (dx == 1 && IsHeatableEntity(i) == 1)
                    SetAIState(i, AI_STATE_GRABBED);
                hit = 1;
                if (GetAIState(i) != AI_STATE_GRABBED) {
                    if (GetAIState(i) == AI_STATE_STUN)
                        ImpactEntity(attacker, i, (value1 - value2) * 1000 / (target->unsignedProbability * 20), 1);
                    else
                        ImpactEntity(attacker, i, value1 - value2, 0);
                }
            }
            break;
        case 12:
            if (inArea == 1) {
                SetAISubState(i, 7, getSkillVal(179), 0);
                CallEffectSet(EFFECT_DIZZY, target->xy[0], target->xy[1], 0, 0);
            }
            break;
        case 13:
            if (attackerEntity->aiSubState == AI_SUBSTATE_HOLD && GetAIState(i) == AI_STATE_GRABBED) {
                SetAttack(attacker, i, GetEntityDMG(attacker, explicitDamage, damageMode), 0);
                hit = 1;
            }
            break;
        case 15:
            if (DistanceCheck(x, y, target->xy[0], target->xy[1]) < 130 && target->seed < HEAVY_SEED) {
                dx = GetRelRectInDirect(x, y, target->xy[0], target->xy[1], facing);
                RotatePosEntity(x, y, &target->xy[0], &target->xy[1], value2 * dx / 100);
                hit = 1;
            }
            break;
        case 16:
            if (inArea == 1) {
                PullEntityOnPivot(i, x, y, value1 - value2);
                hit = 1;
            }
            break;
        case 17:
            if (inArea == 1) {
                SetAttack(attacker, i, GetEntityDMG(attacker, explicitDamage, damageMode), 0);
                dx = target->xy[0] - gEntity.entities[attacker].xy[0];
                dy = target->xy[1] - gEntity.entities[attacker].xy[1];
                ChangeToVector(&dx, &dy, 20);
                SetDerivative(94, 116, target->xy[0], target->xy[1], -20, target->facing, dx, dy,
                              2 - WINE_RAND(3), 0, 0, GetEntityDMG(attacker, explicitDamage, damageMode), 0, 0, 0, attacker, 0);
                hit = 1;
            }
            break;
        case 18:
            if (inArea == 1) {
                SetAttack(attacker, i, GetEntityDMG(attacker, explicitDamage, damageMode), 0);
                dx = target->xy[0] - gEntity.entities[attacker].xy[0];
                dy = target->xy[1] - gEntity.entities[attacker].xy[1];
                ChangeToVector(&dx, &dy, 20);
                SetDerivative(95, 192, target->xy[0], target->xy[1], -20, target->facing, dx, dy,
                              2 - WINE_RAND(3), 0, 0, GetEntityDMG(attacker, explicitDamage, damageMode), 0, 0, 0, attacker, 0);
                hit = 1;
            }
            break;
        case 46:
            SetAISubState(i, AI_SUBSTATE_SLOWED, 60, 0);
            break;
        case 47:
            target->velocity[0] = 0;
            target->velocity[1] = 0;
            target->aiSubFrame = 0;
            /* fall through */
        case 48:
            distance = DistanceCheck(x, y, target->xy[0], target->xy[1]);
            if (distance < getSkillVal(181) * 2 && target->seed < HEAVY_SEED) {
                SetAIState(i, AI_STATE_PULLED);
                target->aiSubValue = getSkillVal(171) * 12;
                hit = 1;
            }
            break;
        case 49:
            if (target->xy[0] >= RelPos.values[0] && target->xy[1] >= RelPos.values[1]
                && target->xy[0] < RelPos.values[0] + GetScreenSizeX()
                && target->xy[1] < RelPos.values[1] + GetScreenSizeY()) {
                PullEntityOnPivot(i, x, y, -value1);
                RotatePosEntity(x, y, &target->xy[0], &target->xy[1], value2);
                hit = 1;
            }
            break;
        }
        if (attackerEntity->aiSubState == AI_SUBSTATE_HOLD && GetAIState(i) == AI_STATE_GRABBED) {
            switch (kind) {
            case 50:
                target->seed = value2 * 10000 + attackerEntity->seed;
                dx = value1;
                if (value1 > 100)
                    dx = 100 - value1;
                switch (facing) {
                case 0:
                    target->xy[1] = y - dx;
                    break;
                case 1:
                    target->xy[0] = dx + x;
                    break;
                case 2:
                    target->xy[1] = dx + y;
                    break;
                case 3:
                    target->xy[0] = x - dx;
                    break;
                }
                goto grabbed_hit;
            case 51:
                RotatePosEntity(x, y, &target->xy[0], &target->xy[1], value1 * 10 + value2);
            grabbed_hit:
                hit = 1;
                break;
            case 52:
                SetAIState(i, AI_STATE_STUN);
                target->velocity[0] = 0;
                target->velocity[1] = 0;
                ImpactEntity(attacker, i, value1 / 10, 1);
                target->verticalVelocity = value2 * 40;
                hit = 1;
                break;
            case 53:
                SetAIState(i, AI_STATE_LIFTED);
                target->aiSubValue = getSkillVal(171) * 12;
                hit = 1;
                break;
            case 54:
                dx = value1;
                if (value1 > 100)
                    dx = 100 - value1;
                dy = value2;
                if (value2 > 100)
                    dy = 100 - value2;
                hit = 1;
                switch (facing) {
                case 0:
                    target->xy[0] = x - dy;
                    target->xy[1] = y - dx;
                    break;
                case 1:
                    target->xy[0] = dx + x;
                    target->xy[1] = y - dy;
                    break;
                case 2:
                    target->xy[0] = dy + x;
                    target->xy[1] = dx + y;
                    break;
                case 3:
                    target->xy[0] = x - dx;
                    target->xy[1] = dy + y;
                    break;
                }
                break;
            case 55:
                SetAIState(i, 0);
                break;
            }
        }
    }
    return hit;
}
