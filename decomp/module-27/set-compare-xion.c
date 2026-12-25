#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/entity.h"
#include "../include/player.h"
#include "../include/comparison.h"

#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned);
#endif

/* SetCompareXion 0x917f4, 260 bytes */
void SetCompareXion(int restore) {
    struct Comparison *snapshot;
    struct Player *xion;
    Entity *entity;

    if (restore == 0) {
        snapshot = &CompareXion;
        xion = &Xion.record;
        snapshot->maxMana = xion->maxMana;
        snapshot->mana = xion->mana;
        entity = &gEntity.entities[0];
        snapshot->maxHealth = entity->unsignedMaximumHealth;
        snapshot->health = entity->unsignedHealth;
        snapshot->physicalAttackMin = entity->minimumAttack;
        snapshot->physicalAttackMax = entity->maximumAttack;
        snapshot->magicalAttackMin = xion->magicalAttackMin;
        snapshot->magicalAttackMax = xion->magicalAttackMax;
        snapshot->criticalRate = xion->criticalRate;
        snapshot->defense = entity->defense;
        snapshot->evasion = xion->evasion;
        snapshot->hitRate = xion->hitRate;
        memcpy(snapshot->baseStats, xion->baseStats, sizeof(snapshot->baseStats));
        memcpy(snapshot->bonusStats, xion->bonusStats, sizeof(snapshot->bonusStats));
        snapshot->statPoints = xion->attributePoints;
        memcpy(snapshot->equipmentSlots, xion->equipment, sizeof(snapshot->equipmentSlots));
        return;
    } else {
        if (restore != 1) {
            return;
        }
        xion = &Xion.record;
        snapshot = &CompareXion;
        xion->maxMana = snapshot->maxMana;
        xion->mana = snapshot->mana;
        entity = &gEntity.entities[0];
        entity->unsignedMaximumHealth = snapshot->maxHealth;
        entity->unsignedHealth = snapshot->health;
        entity->minimumAttack = snapshot->physicalAttackMin;
        entity->maximumAttack = snapshot->physicalAttackMax;
        xion->magicalAttackMin = snapshot->magicalAttackMin;
        xion->magicalAttackMax = snapshot->magicalAttackMax;
        xion->criticalRate = snapshot->criticalRate;
        entity->defense = snapshot->defense;
        xion->evasion = snapshot->evasion;
        xion->hitRate = snapshot->hitRate;
        memcpy(xion->baseStats, snapshot->baseStats, sizeof(snapshot->baseStats));
        memcpy(xion->bonusStats, snapshot->bonusStats, sizeof(snapshot->bonusStats));
        xion->attributePoints = snapshot->statPoints;
        memcpy(xion->equipment, snapshot->equipmentSlots, sizeof(snapshot->equipmentSlots));
    }
}
