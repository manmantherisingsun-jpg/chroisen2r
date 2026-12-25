#include "../include/enemy-town.h"
#include "../include/primitive.h"
#include "../include/geometry.h"
#include "../include/entity.h"
#include "../include/player.h"

extern int GetAIState(int), WINE_RAND(int);
extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern void SetAttackedEffect(int x, int y, int kind);
extern void SetSound(unsigned char value);
extern void SetAniDigit(int number, int x, int y, int kind, int flag);
extern void CallEffectSet(int, int, int, int, int);

/* SetAttackRecall 0x348fc, 536 bytes */
UInt SetAttackRecall(int attackerIndex, int targetIndex, int damage)
{
    Entity *attacker;
    Entity *target;
    short impactX;
    short impactY;
    int scatterX;
    int scatterY;
    int seed;
    int levelDifference;
    int penalty;
    int hitRoll;
    int chance;
    int criticalRoll;
    int critical;
    int elevation;

    if (GetAIState(targetIndex) == 50 || GetAIState(targetIndex) == 3 ||
        GetAIState(targetIndex) == 35) {
        return 0;
    }
    attacker = &gEntity.entities[attackerIndex];
    target = &gEntity.entities[targetIndex];
    target->nameAlpha = 5;
    impactX = target->x;
    scatterX = WINE_RAND(25);
    impactY = target->y;
    scatterY = WINE_RAND(50);
    seed = target->seed;
    WINE_RAND(5);
    penalty = 0;
    levelDifference = target->level - attacker->level;
    if (levelDifference > 9) {
        penalty = levelDifference - 10;
    }
    hitRoll = WINE_RAND(100);
    chance = 100 - penalty * penalty;
    chance = chance < 50 ? 50 : chance;
    if (hitRoll > chance) {
        SetAniDigit(damage, target->x, target->y - target->height - 20, 0, 7);
        return 0;
    }
    SetSound(108);
    if (damage < 1) {
        damage = WINE_RAND(2);
    }
    if (attacker->aggroTimer <= 9999) {
        attacker->aggroTimer += 100;
    }
    criticalRoll = WINE_RAND(1000);
    critical = 0;
    if (criticalRoll < (int)Xion.record.criticalRate) {
        critical = 3;
        damage <<= 1;
    }
    if (Xion.record.criticalEffectFrames == 0) {
        Xion.record.criticalEffectFrames = critical;
    }
    elevation = seed / 10000;
    if (critical) {
        int digitX = target->x;
        int digitY = target->y - target->height - 20 - elevation;
        int digitKind = WINE_RAND(3);
        int effect;
        int effectX;
        int effectY;

        SetAniDigit(damage, digitX, digitY, 0, digitKind + 10);
        effect = WINE_RAND(3);
        effectX = GetHScreenSizeX();
        effectX += RelPos.values[0];
        effectY = GetHScreenSizeY() + RelPos.values[1];
        CallEffectSet(effect + 101, effectX, effectY, 0, 1);
    } else {
        SetAttackedEffect(impactX - 12 + scatterX, impactY - scatterY - elevation, 0);
        SetAniDigit(damage, target->x, target->y - target->height - 20 - elevation, 0, 5);
    }
    if (gEnemyTown.wave != 255) {
        gEnemyTown.signedUnk10++;
        gEnemyTown.damageTotal = damage + gEnemyTown.damageTotal;
    }
    attacker->repeatActive = 1;
    target->health -= damage;
    if (target->health < 0) {
        target->health = 0;
    }
    return target->health >= 0;
}
