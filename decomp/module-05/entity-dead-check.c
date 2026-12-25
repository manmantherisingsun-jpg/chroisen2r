#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/enemy-town.h"
#include "../include/text.h"
#include "../include/entity.h"
#include "../include/player.h"

#define AI_STATE_DOWN 3
#define AI_STATE_GUARD_BROKEN 35
#define AI_STATE_DEAD 50
#define AI_STATE_DYING 61       /* invented reading: knocked out, falls to 35 first */
#define ENTITY_TYPE_NO_REWARD 200
#define NO_WAVE 255             /* gEnemyTown.wave outside an enemy-town fight */

#ifdef C2R_PORT
extern int GetAIState(int), WINE_RAND(int), GetExp(int);
#else
extern int GetAIState(int), WINE_RAND(int), GetExp(int), sprintf(char *, const char *, ...);
#endif
#ifndef C2R_PORT
extern char *strcpy(char *, const char *);
#endif
extern int SetAIState(int, int);
extern void UpdateCharacterData(void), SetAISubState(int, int, int, int), AddGold(int);
extern void FormalMessage2(const char *text, int unused, int color);
extern void DropItemInEnemyDead(Entity *, int);
extern void QuestValCheck_EnemyDead(unsigned, unsigned), QuestValCheck_MapClear(void);
extern void CheckTitleName(unsigned kind, unsigned variant, int amount);
extern void EnemyTownClear(void);

/* EntityDeadCheck 0x3669c, 456 bytes: once an entity's health is gone, pay out gold, experience and drops,
   count it for the quests and titles, and put it into the down state. */
void EntityDeadCheck(int index)
{
    Entity *entity = &gEntity.entities[index];
    int level;
    int gold;
    int goldBonus;
    int exp;

    if (entity->health > 0 || GetAIState(index) == AI_STATE_DEAD)
        return;
    if (GetAIState(index) == AI_STATE_DYING) {
        SetAIState(index, AI_STATE_GUARD_BROKEN);
        return;
    }
    if (GetAIState(index) == AI_STATE_DOWN || GetAIState(index) == AI_STATE_GUARD_BROKEN)
        return;
    if (Xion.record.unk_880f[5] > Xion.record.attackBonus) {
        Xion.record.attackBonus++;
        UpdateCharacterData();
    }
    SetAISubState(index, 0, 0, 0);
    level = entity->level;
    gold = WINE_RAND(level * 13);
    goldBonus = Xion.record.unk_881d[3];
    if (entity->type != ENTITY_TYPE_NO_REWARD) {
        if (gEnemyTown.wave == NO_WAVE) {
            gold = (level * 8 + gold) * (goldBonus + 100) / 100;
            if (gold > 0) {
                AddGold(gold);
                sprintf(TEMPchar.text, "%d Gold", gold);
                FormalMessage2(TEMPchar.text, 0, 6);
            }
            level = entity->level;
            exp = level * (WINE_RAND(9) + 13) * (Xion.record.unk_881d[4] + 100) / 100;
            if (exp > 0) {
                if (GetExp(exp)) {
                    sprintf(TEMPchar.text, "%d Exp", exp);
                    FormalMessage2(TEMPchar.text, 0, 2);
                } else {
                    strcpy(TEMPchar.text, "Max Exp");
                    FormalMessage2(TEMPchar.text, 0, 2);
                }
            }
#ifdef C2R_PORT
            extern void port_game_enemy(int);
            port_game_enemy(index);
#endif
            DropItemInEnemyDead(entity, Xion.record.unk_881d[2] + 100);
        }
        QuestValCheck_EnemyDead(entity->kind, entity->weaponKind);
        QuestValCheck_MapClear();
        CheckTitleName(2, entity->kind, 1);
    }
    if (gEnemyTown.wave != NO_WAVE
        && gEntity.entities[index].type >= 9 && gEntity.entities[index].type <= 12)
        EnemyTownClear();
    SetAIState(index, AI_STATE_DOWN);
}
