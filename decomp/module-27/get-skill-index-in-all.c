#include "../include/skill.h"

/* getSkillIndexInAll 0x92f30, 84 bytes */
int getSkillIndexInAll(int kind, int offset) {
    int group;
    for (group = 0; group < 4; group++) {
        int index;
        for (index = 0; index < gSkillCount[group]; index++) {
            if (pSkill.groups[group][index].family == kind) {
                return (index + offset) + (group << 16);
            }
        }
    }
    return -1;
}
