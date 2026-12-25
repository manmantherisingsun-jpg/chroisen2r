#include "../include/item-banks.h"
#include "../include/skill.h"
#include "../include/quest.h"
#include "../include/player.h"
extern unsigned char SuddenQuestData[];





extern int LoadSubQuestEvent(int index, int bank);
extern void LoadSkill(int job, int sourceGroup, unsigned char group);
extern void LoadSkillIcon(int);
extern int GetMenuStateVal(int);
extern void KeyETCMart(int);
extern void SetMenuStateVal(int, int);
extern int GetMenuStateVal2(int);
extern void SetpSelectedItem(Item *);
extern int GetItemCount(int, int);
extern void MC_knlFree(void *);
extern int SetXionStatFirst(int);
extern int SetCompareXion(int);

/* CheckSuddenQuest 0x80b08, 96 bytes */
void CheckSuddenQuest(int unused, int map, int amount) {
    (void)unused;
    unsigned char *record = SuddenQuestData;
    int index = 0;
    do {
        if (record[0] == 2 && record[1] == map) {
            unsigned char *flag = Xion.bytes + 0x87df + index;
            if (*flag < record[2] && (int)*flag + amount <= record[2]) LoadSubQuestEvent(record[3], 0);
            int sum = *flag + amount;
            if (sum <= 254) *flag = (unsigned char)sum;
        }
        index++;
        record += 4;
    } while (index != 30);
}

/* LoadExtreamSkillSelect 0x96554, 60 bytes */
void LoadExtreamSkillSelect(void) {
    unsigned char mod = (unsigned char)(Xion.bytes[0x8802] % 12u);
    unsigned quot = (unsigned char)(mod / 3u);
    LoadSkill(quot * 3u, 2, 4);
    LoadSkillIcon(4);
}

/* TouchETCMart 0x77a4c, 84 bytes */
void TouchETCMart(int area) {
    if ((unsigned)area > 24u) return;
    if (area == GetMenuStateVal(2)) {
        KeyETCMart(-5);
        return;
    }
    SetMenuStateVal(area, 2);
    int state = GetMenuStateVal(2);
    int page = GetMenuStateVal2(2);
    SetpSelectedItem(&MartItem.records[state + page * -5]);
}

/* QuestValCheck_GetItemTotal 0x7f9c4, 84 bytes */
void QuestValCheck_GetItemTotal(void) {
    unsigned char *record = Quest.bytes + 23;
    unsigned char *end = Quest.bytes + 0x1097;
    do {
        if (*(unsigned short *)(record - 11) != 0xffff && record[-1] == 5) {
            int count = GetItemCount(record[0], record[1]);
            if (count >= 0) {
                if (count > record[16]) count = record[16];
                record[18] = (unsigned char)count;
            }
        }
        record += 528;
    } while (record != end);
}

/* FreeSkill 0x9261c, 92 bytes */
void FreeSkill(int group) {
    SkillRecord *table = pSkill.groups[group];
    if (table) {
        int index = 0;
        int count = gSkillCount[group];
        while (index < count) {
            MC_knlFree(table[index].name);
            MC_knlFree(table[index].description);
            index++;
        }
        MC_knlFree(table);
    }
    pSkill.groups[group] = 0;
    gSkillCount[group] = 0;
}

/* ResetStat 0x95de0, 100 bytes */
int ResetStat(void) {
    unsigned sum = *(unsigned short *)(Xion.bytes + 0x8746);
    sum += *(unsigned short *)(Xion.bytes + 0x8750);
    sum += *(unsigned short *)(Xion.bytes + 0x8748);
    sum += *(unsigned short *)(Xion.bytes + 0x874a);
    sum += *(unsigned short *)(Xion.bytes + 0x874c);
    sum += *(unsigned short *)(Xion.bytes + 0x874e);
    sum &= 0xffffu;
    *(unsigned short *)(Xion.bytes + 0x8750) = (unsigned short)sum;
    sum -= (unsigned)SetXionStatFirst(Xion.bytes[0x8802]);
    *(unsigned short *)(Xion.bytes + 0x8750) = (unsigned short)sum;
    return SetCompareXion(0);
}
