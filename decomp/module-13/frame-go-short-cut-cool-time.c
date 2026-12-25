#include "../include/buff.h"
#include "../include/skill.h"







extern void LoadBuffImage(void);
extern void UpdateCharacterData(void);
extern void runAliceBuff(void);
extern int GetMenuStateVal(int slot);

/* The same field copy occurs in SetBuff; the tooltip byte is never copied. */
static inline void CopyBuff(BuffRecord *dest, const BuffRecord *source)
{
    dest->values[0] = source->values[0];
    dest->kinds[0] = source->kinds[0];
    dest->values[1] = source->values[1];
    dest->kinds[1] = source->kinds[1];
    dest->values[2] = source->values[2];
    dest->kinds[2] = source->kinds[2];
    dest->duration = source->duration;
    dest->remaining = source->remaining;
    dest->icon = source->icon;
}

/*
====================
FrameGoShortCutCoolTime
====================
*/
void FrameGoShortCutCoolTime(void)
{
    int group;
    int index;
    for (group = 0; group < 4; group++) {
        for (index = 0; index < (int)gSkillCount[group]; index++) {
            if (pSkill.groups[group][index].cooldown != 0) {
                pSkill.groups[group][index].cooldown--;
            }
        }
    }
    for (index = 0; index < 4; index++) {
        if (ItemCoolTime.records[index].cooldown != 0) {
            ItemCoolTime.records[index].cooldown--;
        }
    }
    for (index = 0; index < 6; index++) {
        if (Buff.records[index].remaining != 0) {
            Buff.records[index].remaining--;
            if (Buff.records[index].remaining == 0) {
                int next;
                for (next = index + 1; next < 6; next++) {
                    CopyBuff(&Buff.records[next - 1], &Buff.records[next]);
                }
                LoadBuffImage();
                UpdateCharacterData();
            }
        }
    }
    if (GetMenuStateVal(0) == 2) {
        runAliceBuff();
    }
}
