/* original object 6 (0x3daa8-0x3f050) as one unit: 8 functions in retail address order (not here: LoadBossAIPattern), each body
   unchanged from its registered exact unit, with those units' declarations (identical repeats dropped). */
#include "../include/entity.h"
#include "../include/player.h"
#include "../include/file.h"
#include "../include/geometry.h"
#include "../include/world-globals.h"
#include "../include/effects.h"
#include "../include/dungeon.h"
#include "../include/comparison.h"
#include "../include/map.h"

/* Allocation handle filled by LoadBossAIPattern: 165 bytes per pattern kind, three 55-byte rows. */
extern FileAllocation patterndata;
extern int GetAISubState(int slot);
extern int GetAIState(int slot);
extern int SetAIState(int slot, int state);
extern int DistanceCheck(int x1, int y1, int x2, int y2);
extern void SetTargetNum(int slot);
extern void EnemyDirectDecide(int slot);
extern int EnemyTrace(int slot);
extern void DecideCrossDirect(int slot, int x, int y);
extern int SetEnemyAttackPos(int slot);
extern int getTraceRoute(int slot, unsigned short x, unsigned short y);
extern int WINE_RAND(int limit);

/* BossAI 0x3daa8, 800 bytes. Stage thresholds and attack choice read the boss pattern rows. */
/* The original re-reads the pattern handle after each call and recomputes the entity for getTraceRoute. */
void BossAI(int slot) {
    Entity *self = &gEntity.entities[slot];
    unsigned char (*rows)[55];
    Entity *target;
    int targetIndex;
    int attack;
    if (self->aiTimer != 0) {
        self->aiTimer--;
        return;
    }
    if (GetAISubState(slot) == 1 || GetAISubState(slot) == 19 ||
        GetAISubState(slot) == 2 || GetAISubState(slot) == 6) {
        return;
    }
    DistanceCheck(self->xy[0], self->xy[1], gEntity.entities[0].xy[0], gEntity.entities[0].xy[1]);
    if ((self->phase & 3) == 0) {
        rows = (unsigned char (*)[55])patterndata.data;
        if (self->maximumHealth * rows[self->pattern * 3 + (self->phase & 3)][44] / 100 >
            self->health) {
            self->phase |= 1;
        }
    }
    if ((self->phase & 3) == 2) {
        rows = (unsigned char (*)[55])patterndata.data;
        if (self->maximumHealth * rows[self->pattern * 3 + (self->phase & 3)][44] / 100 >
            self->health) {
            self->phase = (self->phase & 4) | 2;
        }
    }
    SetTargetNum(slot);
    targetIndex = self->targetIndex;
    switch (GetAIState(slot)) {
    case 0:
        EnemyDirectDecide(slot);
        rows = (unsigned char (*)[55])patterndata.data;
        if (rows[self->pattern * 3 + (self->phase & 3)][54] * 10 > (short)self->mana) {
            self->phase |= 4;
        }
        if (rows[self->pattern * 3 + (self->phase & 3)][46] >= self->actionFrame) {
            return;
        }
        do {
            attack = WINE_RAND(9);
            rows = (unsigned char (*)[55])patterndata.data;
        } while (rows[self->pattern * 3 + (self->phase & 3)][attack] == 0);
        self->selectedAttack = attack;
        target = &gEntity.entities[targetIndex];
        if (target->invulnerabilityTimer != 0 || !SetEnemyAttackPos(slot) ||
            !getTraceRoute(slot, gEntity.entities[slot].targetXY[0], gEntity.entities[slot].targetXY[1])) {
            SetAIState(slot, 0);
        } else {
            SetAIState(slot, 1);
        }
        break;
    case 1:
        if (SetEnemyAttackPos(slot)) {
            if (!getTraceRoute(slot, gEntity.entities[slot].targetXY[0], gEntity.entities[slot].targetXY[1]))
                SetAIState(slot, 0);
        } else
            SetAIState(slot, 0);
        if (!EnemyTrace(slot)) {
            return;
        }
        DecideCrossDirect(slot, gEntity.entities[0].xy[0], gEntity.entities[0].xy[1]);
        SetAIState(slot, 53);
        break;
    case 53:
        DecideCrossDirect(slot, gEntity.entities[0].xy[0], gEntity.entities[0].xy[1]);
        rows = (unsigned char (*)[55])patterndata.data;
        if (rows[self->pattern * 3 + (self->phase & 3)][48] >= self->actionFrame) {
            return;
        }
        SetAIState(slot, self->selectedAttack + 5);
        rows = (unsigned char (*)[55])patterndata.data;
        self->mana -= rows[self->pattern * 3 + (self->phase & 3)][self->selectedAttack];
        if (Xion.record.stiffenChance > WINE_RAND(99)) {
            self->aiTimer = 8;
            self->emoteTimer = 15;
        }
        break;
    }
}

/* OperateAggro 0x3ddc8, 72 bytes */
void OperateAggro(int slot) {
    if (gEntity.entities[slot].aggroTimer > 0)
        gEntity.entities[slot].aggroTimer--;
    if (gEntity.entities[slot].aggroTimer <= 0)
        SetAIState(slot, 0);
}
#define NO_TYPE 255             /* empty entity slot */
#define AI_IDLE 0
#define AI_HIT 2
#define AI_PATROL 51
#define AI_CHASE 53
#define AI_APPROACH 54
#define AI_ATTACK 55
#define AI_RECOVER 56
extern int frame;
               /* global frame counter */
extern void SetTargetNum(int);
extern int DistanceCheck(int x1, int y1, int x2, int y2);
extern int GetAISubState(int), GetAIState(int), SetAIState(int, int);
extern int WINE_RAND(int);
extern int IsVisible(unsigned short, unsigned short, unsigned short, unsigned short);
extern void EnemyDirectDecide(int), SetPatrol(int), OperateAggro(int);
extern int EnemyTrace(int);
extern int getEnemyAttackKind(int slot);
extern int SetEnemyAttackPos(int);
extern int getTraceRoute(int, unsigned short, unsigned short);
extern void DecideCrossDirect(int, int, int);
extern void AddControlStackEnemy(int, int);

/* EnemyAI 0x3de10, 740 bytes: one think step of an ordinary enemy. */
void EnemyAI(int slot)
{
    Entity *self = &gEntity.entities[slot];
    Entity *target;
    int targetIndex;
    int distance;
    int chance;

    if (self->type == NO_TYPE)
        return;
    SetTargetNum(slot);
    targetIndex = self->targetIndex;
    distance = DistanceCheck(self->xy[0], self->xy[1], gEntity.entities[0].xy[0], gEntity.entities[0].xy[1]);
    if (self->aiTimer != 0) {
        self->aiTimer--;
        return;
    }
    if (GetAISubState(slot) == 19 || GetAISubState(slot) == 1 || GetAISubState(slot) == 2
        || GetAISubState(slot) == 6)
        return;
    target = &gEntity.entities[targetIndex];
    switch (GetAIState(slot)) {
    case AI_IDLE:
        chance = WINE_RAND(100);
        if (IsVisible(self->xy[0], self->xy[1], gEntity.entities[0].xy[0], gEntity.entities[0].xy[1]) == 1
            && distance < self->sightRange && target->invulnerabilityTimer == 0) {
            SetAIState(slot, AI_CHASE);
            self->emoteTimer = 15;
            EnemyDirectDecide(slot);
            self->aiTimer = 10;
            self->aggroTimer = 100;
        } else if (chance <= 10) {
            self->facing = (((self->facing >> 1) + 1) & 1) * 2 + (self->facing & 1);
            self->aiTimer = 10;
        } else if (chance <= 17) {
            SetAIState(slot, AI_PATROL);
            SetPatrol(slot);
        }
        break;
    case AI_PATROL:
        if (IsVisible(self->xy[0], self->xy[1], gEntity.entities[0].xy[0], gEntity.entities[0].xy[1]) == 1
            && distance < gEntity.entities[slot].sightRange && target->invulnerabilityTimer == 0) {
            SetAIState(slot, AI_CHASE);
            self->emoteTimer = 15;
            EnemyDirectDecide(slot);
            self->aiTimer = 5;
            self->aggroTimer = 100;
        } else if (EnemyTrace(slot)) {
            SetAIState(slot, AI_IDLE);
            self->aiTimer = 10;
        }
        break;
    case AI_CHASE:
        OperateAggro(slot);
        self->selectedAttack = getEnemyAttackKind(slot);
        if (target->invulnerabilityTimer != 0)
            SetAIState(slot, AI_IDLE);
        else if (!SetEnemyAttackPos(slot) || !getTraceRoute(slot, gEntity.entities[slot].targetXY[0], gEntity.entities[slot].targetXY[1]))
            SetAIState(slot, AI_IDLE);
        else
            SetAIState(slot, AI_APPROACH);
        break;
    case AI_APPROACH:
        OperateAggro(slot);
        if (frame % 10 == 1 && !SetEnemyAttackPos(slot))
            SetAIState(slot, AI_IDLE);
        else if (EnemyTrace(slot)) {
            DecideCrossDirect(slot, gEntity.entities[0].xy[0], gEntity.entities[0].xy[1]);
            SetAIState(slot, AI_ATTACK);
        }
        break;
    case AI_ATTACK:
        OperateAggro(slot);
        if (gEntity.entities[slot].actionFrame > 5) {
            SetAIState(slot, AI_RECOVER);
            AddControlStackEnemy(slot, AI_CHASE);
            if (Xion.record.stiffenChance > WINE_RAND(99)) {
                self->aiTimer = 8;
                self->emoteTimer = 15;
            }
        }
        break;
    case AI_HIT:
        if (self->actionFrame > 15)
            SetAIState(slot, AI_CHASE);
        break;
    }
}
extern int DistanceCheck(int x1, int y1, int x2, int y2);
extern int GetScreenSizeX(void);
extern int GetScreenSizeY(void);

int RecallAttackable(int actor) {
    Entity *base = gEntity.entities;
    Entity *self = base + actor;
    int *count = &gEntityCount;
    int slot;
    int best = -1;
    int nearest = 10000;
    for (slot = 0; slot < *count; slot++) {
        Entity *target = base + slot;
        unsigned type = target->type;
        if (type != 0 && type != 255 && type != 200 && slot != actor &&
            GetAIState(slot) != 3 && GetAIState(slot) != 35 && GetAIState(slot) != 50) {
            short *target_x = &target->x;
            short *target_y = &target->y;
            int distance = DistanceCheck(self->x, self->y, *target_x, *target_y);
            if (distance < self->sightRange && distance < nearest) {
                int x = *target_x;
                int *camera = RelPos.values;
                int left = camera[0];
                if (x >= left && *target_y >= camera[1] && x < left + GetScreenSizeX()) {
                    /* The original rereads the vertical position after the width call. */
                    int y = *target_y;
                    if (y < camera[1] + GetScreenSizeY()) {
                        best = slot;
                        nearest = distance;
                    }
                }
            }
        }
    }
    return best;
}
extern int getSkillValInTaable(int kind);
extern void SetDerivative(int kind, int frame, int destinationX, int destinationY, int z, int p6, int angle, int p8,
                          int p9, int x, int y, int speed, int lifetime, int p14, int p15, int variant, int p17);
extern void CallEffectSet(int effect, int x, int y, int unk_3, int unk_4);
extern int GetAttackAbleEntityInScreen(void);
extern int getEnemyAttackKind(int slot);
extern int RecallAttackable(int actor);
extern int SetRecallTraceSet(int unused, int *outX, int *outY);
extern void SetRecallStat(int slot);
extern void AddControlStackEnemy(int slot, int value);

/* RecallAI 0x3e20c, 1612 bytes */
void RecallAI(int index)
{
    Entity *recall = &gEntity.entities[index];
    int traceX = 0;
    int traceY = 0;
    int low;
    int damage;
    int roll;

    if (GetAIState(index) == 59) {
        if (recall->actionFrame != 8)
            return;
        low = Xion.record.magicalAttackMin;
        damage = low + WINE_RAND(Xion.record.magicalAttackMax - low) +
                 gEntity.entities[0].signedUnk24 +
                 WINE_RAND(gEntity.entities[0].signedUnk28 - gEntity.entities[0].signedUnk24);
        SetDerivative(128, 34, recall->x, recall->y, -30, recall->facing, 0, 0, 0, 0, 0,
                      damage * getSkillValInTaable(180) / 500, 0, 0, 1, index, 0);
        low = Xion.record.magicalAttackMin;
        damage = low + WINE_RAND(Xion.record.magicalAttackMax - low) +
                 gEntity.entities[0].signedUnk24 +
                 WINE_RAND(gEntity.entities[0].signedUnk28 - gEntity.entities[0].signedUnk24);
        SetDerivative(128, 34, recall->x + 50 + WINE_RAND(10) - 5, recall->y + WINE_RAND(10) - 5, -30,
                      recall->facing, 0, 0, 0, 0, 0, damage * getSkillValInTaable(180) / 500,
                      EffectSet.frames[34] + 1, 0, 1, index, 0);
        low = Xion.record.magicalAttackMin;
        damage = low + WINE_RAND(Xion.record.magicalAttackMax - low) +
                 gEntity.entities[0].signedUnk24 +
                 WINE_RAND(gEntity.entities[0].signedUnk28 - gEntity.entities[0].signedUnk24);
        SetDerivative(128, 34, recall->x - 50 + WINE_RAND(10) - 5, recall->y + WINE_RAND(10) - 5, -30,
                      recall->facing, 0, 0, 0, 0, 0, damage * getSkillValInTaable(180) / 500,
                      EffectSet.frames[34] + 3, 0, 1, index, 0);
        low = Xion.record.magicalAttackMin;
        damage = low + WINE_RAND(Xion.record.magicalAttackMax - low) +
                 gEntity.entities[0].signedUnk24 +
                 WINE_RAND(gEntity.entities[0].signedUnk28 - gEntity.entities[0].signedUnk24);
        SetDerivative(128, 34, recall->x + WINE_RAND(10) - 5, recall->y - 50 + WINE_RAND(10) - 5, -30,
                      recall->facing, 0, 0, 0, 0, 0, damage * getSkillValInTaable(180) / 500,
                      EffectSet.frames[34] + 2, 0, 1, index, 0);
        low = Xion.record.magicalAttackMin;
        damage = low + WINE_RAND(Xion.record.magicalAttackMax - low) +
                 gEntity.entities[0].signedUnk24 +
                 WINE_RAND(gEntity.entities[0].signedUnk28 - gEntity.entities[0].signedUnk24);
        SetDerivative(128, 34, recall->x + WINE_RAND(10) - 5, recall->y + 50 + WINE_RAND(10) - 5, -30,
                      recall->facing, 0, 0, 0, 0, 0, damage * getSkillValInTaable(180) / 500,
                      EffectSet.frames[34] + 4, 0, 1, index, 0);
        CallEffectSet(54, recall->x, recall->y - 30, 0, 0);
        SetAIState(index, 50);
    } else if (recall->id == 0 && GetAIState(index) != 58 && GetAIState(index) != 50) {
        SetAIState(index, 58);
    } else {
    if (recall->id > 0) {
        recall->id--;
    } else {
        if (GetAIState(index) != 58)
            return;
        if (recall->actionFrame == 8)
            SetAIState(index, 50);
    }
    DistanceCheck(recall->x, recall->y, gEntity.entities[0].x, gEntity.entities[0].y);
    if (recall->aiTimer != 0) {
        recall->aiTimer--;
        return;
    }
    if (GetAISubState(index) == 19)
        return;
    if (GetAISubState(index) == 1)
        return;
    if (GetAISubState(index) == 2)
        return;
    if (GetAISubState(index) == 6)
        return;
    if (GetAttackAbleEntityInScreen() < 0 &&
        (GetAIState(index) == 53 || GetAIState(index) == 54 || GetAIState(index) == 55 ||
         GetAIState(index) == 56))
        SetAIState(index, 0);
    switch (GetAIState(index)) {
    case 0:
        roll = WINE_RAND(100);
        recall->targetIndex = RecallAttackable(index);
        if (recall->targetIndex != 255) {
            SetAIState(index, 53);
            recall->emoteTimer = 15;
            return;
        }
        if (DistanceCheck(gEntity.entities[0].x, gEntity.entities[0].y, recall->x, recall->y) > 100) {
            SetRecallTraceSet(index, &traceX, &traceY);
            if (getTraceRoute(index, traceX, traceY))
                SetAIState(index, 70);
        } else if (roll < 6) {
            recall->facing = (((recall->facing >> 1) + 1) & 1) * 2 + (recall->facing & 1);
            recall->aiTimer = 10;
        } else if (roll < 30) {
            SetRecallTraceSet(index, &traceX, &traceY);
            if (getTraceRoute(index, traceX, traceY))
                SetAIState(index, 70);
        }
        break;
    case 70:
        recall->targetIndex = RecallAttackable(index);
        if (recall->targetIndex != 255) {
            SetAIState(index, 53);
            recall->emoteTimer = 15;
            return;
        }
        if (EnemyTrace(index) == 0)
            return;
        SetAIState(index, 0);
        recall->aiTimer = 10;
        return;
    case 53:
        recall->selectedAttack = getEnemyAttackKind(index);
        if (SetEnemyAttackPos(index) &&
            getTraceRoute(index, gEntity.entities[index].targetXY[0], gEntity.entities[index].targetXY[1]))
            SetAIState(index, 54);
        else
            SetAIState(index, 0);
        break;
    case 54:
        if (frame % 5 == 1 && SetEnemyAttackPos(index) == 0) {
            SetAIState(index, 0);
            return;
        }
        if (EnemyTrace(index) == 0)
            return;
        DecideCrossDirect(index, gEntity.entities[recall->targetIndex].xy[0], gEntity.entities[recall->targetIndex].xy[1]);
        SetAIState(index, 55);
        break;
    case 55:
        if (gEntity.entities[index].actionFrame < 6)
            return;
        SetAIState(index, 56);
        SetRecallStat(index);
        recall->targetIndex = RecallAttackable(index);
        AddControlStackEnemy(index, 53);
        return;
    case 2:
        if (recall->actionFrame < 16)
            return;
        SetAIState(index, 53);
        break;
    default:
        return;
    }
    }
}
extern int GetMotionState(int slot);

int RecallIsLoaded(void) {
    int index = 0;
    while (index < gEntityCount) {
        if (GetAIState(index) != 50 && GetAIState(index) != 58 && GetAIState(index) != 59 &&
            gEntity.entities[index].type == 200)
            return index;
        index++;
    }
    return -1;
}

int GetEntityKind(int kind, int which) {
    int index = 0;
    int seen = 0;
    int count = gEntityCount;
    while (index < count) {
        if (gEntity.entities[index].type == kind) {
            if (which == seen) return index;
            seen++;
        }
        index++;
    }
    return -1;
}
extern int GetEntityKind(int kind, int ordinal);
extern int GetAIState(int entity);
extern int SetAIState(int entity, int state);
extern void SetEnemyStat(int entity, int level, int mode);
extern int getSkillVal(int skill);
extern void LoadEntityKindData(int entity, int kind, int variant);
extern void getGenableRaandomPos(Map *map, int entity, int x, int y, int width, int height);
extern void LoadEntity(int entity, int type, int kind, int variant);
extern void LoadEntitysImage(void);

/* LoadRecall 0x3ea80, 1488 bytes */
void LoadRecall(int caster, int kind, int variant)
{
    Entity *owner = &gEntity.entities[caster];
    int first = GetEntityKind(200, 0);
    int second = GetEntityKind(200, 1);

    if (GetAIState(first) == 50 && gEntity.entities[first].kind == kind) {
        SetAIState(first, 0);
        SetEnemyStat(first, gEntity.entities[0].level, 1);
        gEntity.entities[first].ids[0] = getSkillVal(186) * 12;
        gEntity.entities[first].ids[1] = getSkillVal(186) * 12;
        LoadEntityKindData(first, gEntity.entities[first].kind, gEntity.entities[first].weaponKind);
        gEntity.entities[first].aggroTimer = 500;
        gEntity.entities[first].recallAttackPercent = getSkillVal(188);
        gEntity.entities[first].recallSpeedBonus = getSkillVal(187);
        gEntity.entities[first].signedUnk28 = gEntity.entities[first].signedUnk28 * getSkillVal(188) / 100;
        gEntity.entities[first].signedUnk24 = gEntity.entities[first].signedUnk24 * getSkillVal(188) / 100;
        gEntity.entities[first].speed += getSkillVal(187) / 2;
        gEntity.entities[first].baseSpeed = gEntity.entities[first].speed;
        gEntity.entities[first].unk_10e5 += getSkillVal(187) / 5;
        gEntity.entities[first].unk_10e6 += getSkillVal(187) / 5;
        gEntity.entities[first].unk_10e7 += getSkillVal(187) / 5;
        gEntity.entities[first].health = gEntity.entities[first].maximumHealth;
        gEntity.entities[first].facing = WINE_RAND(3);
        gEntity.entities[first].ids[0] = getSkillVal(186) * 12;
        gEntity.entities[first].ids[1] = getSkillVal(186) * 12;
        getGenableRaandomPos(&cumap, first,
                             owner->x > 79 ? (short)(owner->x / 20) - 3 : 0,
                             owner->xy[1] > 79 ? (short)(owner->xy[1] / 20) - 3 : 0, 6, 6);
        CallEffectSet(110, gEntity.entities[first].xy[0], gEntity.entities[first].xy[1], 0, 0);
    } else if (GetAIState(second) == 50 && gEntity.entities[second].kind == kind) {
        SetAIState(second, 0);
        SetEnemyStat(second, gEntity.entities[0].level, 1);
        gEntity.entities[second].ids[0] = getSkillVal(186) * 12;
        gEntity.entities[second].ids[1] = getSkillVal(186) * 12;
        LoadEntityKindData(second, gEntity.entities[second].kind, gEntity.entities[second].weaponKind);
        gEntity.entities[second].aggroTimer = 500;
        gEntity.entities[second].recallAttackPercent = getSkillVal(188);
        gEntity.entities[second].recallSpeedBonus = getSkillVal(187);
        gEntity.entities[second].signedUnk28 = gEntity.entities[second].signedUnk28 * getSkillVal(188) / 100;
        gEntity.entities[second].signedUnk24 = gEntity.entities[second].signedUnk24 * getSkillVal(188) / 100;
        gEntity.entities[second].speed += getSkillVal(187) / 2;
        gEntity.entities[second].baseSpeed = gEntity.entities[second].speed;
        gEntity.entities[second].unk_10e5 += getSkillVal(187) / 5;
        gEntity.entities[second].unk_10e6 += getSkillVal(187) / 5;
        gEntity.entities[second].unk_10e7 += getSkillVal(187) / 5;
        gEntity.entities[second].health = gEntity.entities[second].maximumHealth;
        gEntity.entities[second].facing = WINE_RAND(3);
        gEntity.entities[second].ids[0] = getSkillVal(186) * 12;
        gEntity.entities[second].ids[1] = getSkillVal(186) * 12;
        getGenableRaandomPos(&cumap, second,
                             owner->x > 79 ? (short)(owner->x / 20) - 3 : 0,
                             owner->xy[1] > 79 ? (short)(owner->xy[1] / 20) - 3 : 0, 6, 6);
        CallEffectSet(110, gEntity.entities[second].xy[0], gEntity.entities[second].xy[1], 0, 0);
    } else if (first == -1 || gEntity.entities[first].kind != kind) {
        LoadEntity(gEntityCount, 200, kind, variant);
        gEntity.entities[gEntityCount].ids[0] = getSkillVal(186) * 12;
        gEntity.entities[gEntityCount].ids[1] = getSkillVal(186) * 12;
        SetEnemyStat(gEntityCount, gEntity.entities[0].level, 1);
        gEntity.entities[gEntityCount].facing = WINE_RAND(3);
        getGenableRaandomPos(&cumap, gEntityCount,
                             owner->x > 79 ? (short)(owner->x / 20) - 3 : 0,
                             owner->xy[1] > 79 ? (short)(owner->xy[1] / 20) - 3 : 0, 6, 6);
        CallEffectSet(110, gEntity.entities[gEntityCount].xy[0], gEntity.entities[gEntityCount].xy[1], 0, 0);
        gEntity.entities[gEntityCount].recallAttackPercent = getSkillVal(188);
        gEntity.entities[gEntityCount].recallSpeedBonus = getSkillVal(187);
        gEntity.entities[gEntityCount].aggroTimer = 500;
        gEntity.entities[gEntityCount].signedUnk28 = gEntity.entities[gEntityCount].signedUnk28 * getSkillVal(188) / 100;
        gEntity.entities[gEntityCount].signedUnk24 = gEntity.entities[gEntityCount].signedUnk24 * getSkillVal(188) / 100;
        gEntity.entities[gEntityCount].speed += getSkillVal(187) / 2;
        gEntity.entities[gEntityCount].baseSpeed = gEntity.entities[gEntityCount].speed;
        gEntity.entities[gEntityCount].unk_10e5 += getSkillVal(187) / 5;
        gEntity.entities[gEntityCount].unk_10e6 += getSkillVal(187) / 5;
        gEntity.entities[gEntityCount].unk_10e7 += getSkillVal(187) / 5;
        gEntity.entities[gEntityCount].ids[0] = getSkillVal(186) * 12;
        gEntity.entities[gEntityCount].ids[1] = getSkillVal(186) * 12;
        gEntityCount++;
        LoadEntitysImage();
    }
}
