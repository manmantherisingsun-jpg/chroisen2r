#include "../include/port-integer.h"
#include "../include/skill.h"
#include "../include/quest.h"
/* Skill release and quest inventory totals, called by reset and quest checks. */



extern void MC_knlFree(void *);

extern int GetItemCount(int, int);

/* FreeSkill (0x9261c), called by skill reload/reset. */
/* FreeSkill 0x9261c, 92 bytes */
void FreeSkill(int group) {
    if (pSkill.groups[group]) {
        int index;
        for (index = 0; index < gSkillCount[group]; index++) {
            MC_knlFree(pSkill.groups[group][index].name);
            MC_knlFree(pSkill.groups[group][index].description);
        }
        MC_knlFree(pSkill.groups[group]);
    }
    pSkill.groups[group] = 0;
    gSkillCount[group] = 0;
}

/* QuestValCheck_GetItemTotal (0x7f9c4), called by CheckQuest. */
/* QuestValCheck_GetItemTotal 0x7f9c4, 84 bytes */
void QuestValCheck_GetItemTotal(void) {
    unsigned char *row = Quest.bytes + 23;
    unsigned char *end = Quest.bytes + 0x1097;
    do {
        if (*(unsigned short *)(row - 11) != 65535 && row[-1] == 5) {
            int count = GetItemCount(row[0], row[1]);
            if (count >= 0) {
                if (count > row[16]) count = row[16];
                row[18] = count;
            }
        }
        row += 528;
    } while (row != end);
}
