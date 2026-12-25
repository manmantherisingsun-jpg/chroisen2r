#include "../include/entity.h"
#include "../include/player.h"




extern int GetLevelExp(int);
extern int SetXionStatFirst();
extern void SetCompareXion();

/* SetCorrectTotalExp 0x92270, 96 bytes */
void SetCorrectTotalExp(void) {
    int level = 1;
    int total = 0;
    while (level < gEntity.entities[0].level) {
        total += GetLevelExp(level);
        level++;
    }
    if (total > Xion.record.totalExperience ||
        total + GetLevelExp(gEntity.entities[0].level) <= Xion.record.totalExperience) {
        total += GetLevelExp(gEntity.entities[0].level) / 2;
        Xion.record.totalExperience = total;
    }
}

/* ResetStat 0x95de0, 100 bytes */
void ResetStat(void) {
    unsigned short total = Xion.record.baseStats[0];
    total += Xion.record.attributePoints;
    total += Xion.record.baseStats[1];
    total += Xion.record.baseStats[2];
    total += Xion.record.baseStats[3];
    total += Xion.record.baseStats[4];
    int job = Xion.record.job;
    Xion.record.attributePoints = total;
    Xion.record.attributePoints -= SetXionStatFirst(job);
    SetCompareXion(0);
}
