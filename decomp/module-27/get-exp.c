#include "../include/geometry.h"
#include "../include/entity.h"
#include "../include/player.h"
#include "../include/world-globals.h"
#include <stddef.h>








extern int GetLevelExp(int level);
extern int IsHeatableEntity(int slot);
extern int GetEntityDMG(int slot, int kind, int flag);
extern void CheckAchieve(int kind, int value);
extern void UpdateCharacterData(void);
extern void CheckTitleName(unsigned kind, unsigned variant, int amount);
extern void CallEffectSet(int kind, int x, int y, int mode, int extra);
extern void SetAttack(int attacker, int target, int damage, int flag);

_Static_assert(sizeof(struct Player) == 34884, "player allocation");
_Static_assert(sizeof(Entity) == 4356, "entity stride");
_Static_assert(offsetof(struct Player, extreme) == 0x8809, "extreme level-cap flag");

/*
====================
GetExp
====================
*/
int GetExp(int amount)
{
    int remaining = Xion.record.totalExperience + amount;
    int level = gEntity.entities[0].level;
    int levelIndex;
    int required;
    Xion.record.totalExperience = remaining;
    /* Below 250 the extreme cap is unreachable, so the two returns are separate tests. */
    if (level >= 250 && !Xion.record.extreme) return 0;
    if (level >= 350) return 0;
    for (levelIndex = 1; levelIndex < gEntity.entities[0].level; levelIndex++) {
        remaining -= GetLevelExp(levelIndex);
    }
    required = GetLevelExp(gEntity.entities[0].level);
    Xion.record.nextLevelExperience = required;
    Xion.record.levelExperience = remaining;
    /* Retail requires strictly more experience than the threshold. */
    if (remaining > required) {
        int entityIndex;
        short next = gEntity.entities[0].level + 1;
        gEntity.entities[0].level = next;
        CheckAchieve(0, next);
        Xion.record.attributePoints += 3;
        Xion.record.skillPoints++;
        UpdateCharacterData();
        gEntity.entities[0].health = gEntity.entities[0].maximumHealth;
        Xion.record.mana = Xion.record.maxMana;
        CheckTitleName(1, -1, 1);
        CallEffectSet(27, ScreenSize_Scoped.values[0] / 2, ScreenSize_Scoped.values[1] / 2 - 60, 1, 1);
        for (entityIndex = 1; entityIndex < gEntityCount; entityIndex++) {
            if (IsHeatableEntity(entityIndex)) {
                int damage = GetEntityDMG(0, 0, 0);
                SetAttack(0, entityIndex, damage / 2, 1);
            }
        }
        GetExp(0);
    }
    return 1;
}
