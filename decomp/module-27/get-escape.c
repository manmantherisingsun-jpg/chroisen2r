#include "../include/balance.h"
#include "../include/entity.h"
#include "../include/player.h"
/* Original stat leaves, 0x91f60, 0x91f90,
   0x92164, 0x921bc, 0x92218, 0x92f18, 0x9485c. */



#include "../include/skill.h"
/* getEscape 0x91f08, 88 bytes */
int getEscape(int agility, int unused1, int unused2, const int *options) {
    int value = (gEntity.entities[0].level * BAL_T.values[9] + 5 + BAL_T.values[10] * agility + BAL_T.values[11]) / 10;
    value = value * (options[38] + 100) / 100 + options[8];
    return value > 999 ? 999 : value;
}
/* getHitRate 0x91f60, 48 bytes */
int getHitRate(int first, int second, int unused1, int unused2, const int *options) {
    return ((first * 28 + second * 6) / 10 + 1000) * (options[40] + 100) / 100 + options[10];
}
/* getCriticalRate 0x91f90, 96 bytes */
int getCriticalRate(int first, int second, int third, int unused, const int *options) {
    int value = (gEntity.entities[0].level * BAL_T.values[15] + 5 + BAL_T.values[16] * second + BAL_T.values[17] + first * 8 + third) / 10;
    value = value * (options[39] + 100) / 100 + options[9];
    return value > 999 ? 999 : value;
}
/* getMaxHitPoint 0x92164, 88 bytes */
int getMaxHitPoint(int vitality, const int *options) {
    int value = gEntity.entities[0].level * BAL_T.values[21] / 10 + vitality * BAL_T.values[22] / 10 + BAL_T.values[23] / 10;
    return (value * (options[63] + 100) + 99) / 100;
}
/* getMaxManaPoint 0x921bc, 92 bytes */
int getMaxManaPoint(int intelligence, const int *options) {
    int value = gEntity.entities[0].level * BAL_T.values[24] / 10 + intelligence * BAL_T.values[25] / 10 + BAL_T.values[26] / 10;
    return ((value * (options[64] + 100) + 99) / 100) << 1;
}
/* GetLevelExp 0x92218, 88 bytes */
int GetLevelExp(int level) {
    int result;
    if (level >= 100) result = level * level * BAL_T.values[27] / 5 + level * BAL_T.values[28] / 5 + BAL_T.values[29] / 5;
    else result = level * level * BAL_T.values[27] / 10 + level * BAL_T.values[28] / 10 + BAL_T.values[29] / 10;
    return result;
}
/* getSkillIndex 0x92f18, 24 bytes */
int getSkillIndex(int group, int slot) { return pSkill.groups[group][slot].family; }
/* GetSkillLevel 0x9485c, 56 bytes */
int GetSkillLevel(int group, int slot) {
    int result = 0;
    int level = pSkill.groups[group][slot].level;
    if (level) result = level + Xion.record.learnedLevelBonus;
    return result;
}
