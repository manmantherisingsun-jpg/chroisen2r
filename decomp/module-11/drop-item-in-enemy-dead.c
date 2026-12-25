#ifdef C2R_PORT
#include <stdlib.h>
#endif

#include "../include/map.h"
#include "../include/dungeon.h"
#include "../include/quest.h"
#include "../include/entity.h"
#include "../include/player.h"
#include "../include/drop-tables.h"

#ifndef C2R_PORT
extern int abs(int value);
#endif


extern int getEnemyKindNum(int kind);
extern int WINE_RAND(int limit);
extern void DropEquipItem(unsigned kind, int level, unsigned grade, int x, int y);
extern void AddDropItemKind(unsigned kind, int selected, int x, int y);
extern int GetItemCount(unsigned kind, unsigned number);
extern int MapDropItemCount(int kind, int item);

/* DropItemInEnemyDead 0x50390, 1556 bytes */
void DropItemInEnemyDead(Entity *enemy, int chance)
{
    int group;
    int grade;
    int roll;
    int i;
    int count;
    int first;
    int offset;
    int rate;

    group = getEnemyKindNum(enemy->type);
    if (enemy->suppressLoot == 1)
        return;
    if (MyDungeon.active == 1 && MyDungeon.mode == 0) {
        if (enemy->type == 13)
            group = getEnemyKindNum(6);
        else if (enemy->type >= 4 && enemy->type <= 8)
            group = getEnemyKindNum(2);
    }
    if (WINE_RAND(enemy->level) == 0 && enemy->level < 20) {
        WINE_RAND(12); /* result unused in retail too: the call is kept, nothing reads r0 */
        grade = WINE_RAND(1);
        DropEquipItem(30, enemy->level + WINE_RAND(3), grade, enemy->x + WINE_RAND(40) - 20,
                      enemy->y + WINE_RAND(40) - 20);
    }
    if (WINE_RAND(99) <= NDrop1[group].chance) {
        roll = WINE_RAND(499);
        for (i = 0; i < 15; i++) {
            if (roll <= NDrop1[group].weights[i]) {
                if (i < 7 || i > 14) {
                    if (Xion.record.extreme && WINE_RAND(50) == 25 && i == 4)
                        DropEquipItem(WINE_RAND(30) + 1, enemy->level + WINE_RAND(3), 6,
                                      enemy->x + WINE_RAND(40) - 20, enemy->y + WINE_RAND(40) - 20);
                    else
                        DropEquipItem(WINE_RAND(30) + 1, enemy->level + WINE_RAND(3), i + 1,
                                      enemy->x + WINE_RAND(40) - 20, enemy->y + WINE_RAND(40) - 20);
                } else
                    AddDropItemKind(33, i + 173, enemy->x + WINE_RAND(40) - 20, enemy->y + WINE_RAND(40) - 20);
                i = 15;
            } else
                roll -= NDrop1[group].weights[i];
        }
    }
    if (WINE_RAND(99) <= NDrop2[group].chance) {
        roll = WINE_RAND(499);
        for (i = 0; i < 11; i++) {
            if (roll <= NDrop2[group].weights[i]) {
                switch (i) {
                default:
                    if (enemy->level < 25) {
                        AddDropItemKind(32, i * 3, enemy->x + WINE_RAND(40) - 20, enemy->y + WINE_RAND(40) - 20);
                        break;
                    }
                    if (enemy->level < 55) {
                        AddDropItemKind(32, i * 3 + 1, enemy->x + WINE_RAND(40) - 20, enemy->y + WINE_RAND(40) - 20);
                        break;
                    }
                    AddDropItemKind(32, i * 3 + 2, enemy->x + WINE_RAND(40) - 20, enemy->y + WINE_RAND(40) - 20);
                    break;
                case 6:
                    AddDropItemKind(32, 25, enemy->x + WINE_RAND(40) - 20, enemy->y + WINE_RAND(40) - 20);
                    break;
                case 7:
                    AddDropItemKind(32, 26, enemy->x + WINE_RAND(40) - 20, enemy->y + WINE_RAND(40) - 20);
                    break;
                case 8:
                    AddDropItemKind(32, 28, enemy->x + WINE_RAND(40) - 20, enemy->y + WINE_RAND(40) - 20);
                    break;
                case 9:
                    AddDropItemKind(32, 30, enemy->x + WINE_RAND(40) - 20, enemy->y + WINE_RAND(40) - 20);
                    break;
                case 10:
                    AddDropItemKind(32, 32, enemy->x + WINE_RAND(40) - 20, enemy->y + WINE_RAND(40) - 20);
                    break;
                }
                i = 11;
            } else
                roll -= NDrop2[group].weights[i];
        }
    }
    if (WINE_RAND(99) <= MDrop.chance[group]) {
        count = MDrop.count[enemy->kind];
        if (count != 0) {
            first = MDrop.firstItem[enemy->kind];
            if (count <= (count - 1) * (WINE_RAND(enemy->level) + enemy->level) * (WINE_RAND(group) + 2 + group) / 1400)
                offset = MDrop.count[enemy->kind] - 1;
            else
                offset = (MDrop.count[enemy->kind] - 1) * (WINE_RAND(enemy->level) + enemy->level) *
                         (WINE_RAND(group) + 2 + group) / 1400;
            AddDropItemKind(33, first + offset, enemy->x + WINE_RAND(40) - 20, enemy->y + WINE_RAND(40) - 20);
        }
    }
    if (MyDungeon.active == 1) {
        rate = abs(gEntity.entities[0].level - enemy->level);
        if (rate < 15)
            rate = 1000;
        else if (rate < 30)
            rate = 500;
        else
            rate = 0;
        if (MyDungeon.mode == 0)
            rate = rate * 400 / 1000;
        else if (MyDungeon.mode == 1)
            rate = rate * 750 / 1000;
        if (enemy->type >= 4 && enemy->type <= 12)
            rate /= 5;
        else if (enemy->type < 4)
            rate /= 20;
        if (WINE_RAND(999) < rate) {
            if (enemy->level < 100)
                AddDropItemKind(33, 221, enemy->x + WINE_RAND(40) - 20, enemy->y + WINE_RAND(40) - 20);
            else
                AddDropItemKind(33, 222, enemy->x + WINE_RAND(40) - 20, enemy->y + WINE_RAND(40) - 20);
        }
    }
    for (i = 0; i < 8; i++) {
        if (Quest.records[i].id != 0xffff && Quest.records[i].primaryType == 5 &&
            Quest.records[i].primaryD == enemy->kind &&
            (cumap.id == Quest.records[i].primaryMap ||
             (MyDungeon.active == 1 && MyDungeon.index + 1100 == Quest.records[i].primaryMap))) {
            if (GetItemCount(Quest.records[i].primaryA, Quest.records[i].primaryB) +
                        MapDropItemCount(Quest.records[i].primaryA, Quest.records[i].primaryB) <
                    Quest.records[i].primaryC &&
                WINE_RAND(99) <= Quest.records[i].primaryE)
                AddDropItemKind(Quest.records[i].primaryA, Quest.records[i].primaryB, enemy->x + WINE_RAND(40) - 20,
                                enemy->y + WINE_RAND(40) - 20);
        }
    }
    chance -= 100;
    if (chance > 0 && WINE_RAND(99) < chance)
        DropItemInEnemyDead(enemy, chance);
}
