#include "../include/buff.h"
#include "../include/item-tables.h"
#include "../include/runtime-globals.h"
#include "../include/skill.h"
#include "../include/selected-items.h"
#include "../include/text.h"
#include "../include/entity.h"
#include "../include/player.h"

extern unsigned char SelectedShortCut;
extern unsigned short ShortCutIconNum[10];

extern int GetAIState(int slot);
extern int GetItemSlotNum(int kind, int number);
extern int GetItCount(const Item *item);
extern void CallPopup(int kind, int first, int second);
extern void UseItem(Item *item, int icon);
extern void FormalMessage2(const char *text, int unused, int color);
extern int RecallIsLoaded(void);
extern int GetSkillLevel(int group, int index);
extern int getFormalEquationVal(int level, int power, int base, int scale);
extern int getSkillValIndex(int kind, int group, int index);
extern int GetDerivativeCount(int kind, int unk_1);
extern int GetEntityKind(int kind, int ordinal);
extern void SetBuff(int kind1, int value1, int kind2, int value2, int kind3, int value3, int duration, int icon);
extern void SetSound(unsigned char value);
extern void SetLastRunSkill(int number);
extern void AddControlStack(int value);
extern int getSkillVal(int kind);
extern void UseMana(int cost);

/* RunShortCut -- , 1556 bytes: runs shortcut slot `slot` of the selected shortcut bar
   (kind 1 = skill, kind 2 = item). SelectedShortCut is a 1-byte .dynsym object, read as a scalar. */
void RunShortCut(int slot)
{
    unsigned char group;
    unsigned char skill;
    int kind;
    int cost;
    int cooldown;
    int rate;
    int first;
    int second;
    int itemSlot;
    Item *item;

    if (ShortCutInfoKind[SelectedShortCut * 5 + slot] == 0)
        return;
    if (gEntity.entities[0].stepFlagFirst != 0)
        return;
    if (GetAIState(0) == 4)
        return;
    kind = ShortCutInfoKind[slot + (SelectedShortCut & 1) * 5];
    if (kind == 1) {
        group = ShortCutInfoNumber[(SelectedShortCut & 1) * 5 + slot] / 50;
        skill = ShortCutInfoNumber[(SelectedShortCut & 1) * 5 + slot] % 50;
        gEntity.entities[0].repeatActive = 0;
        gEntity.entities[0].repeatCount = 0;
        if (pSkill.groups[group][skill].cooldown != 0) {
            FormalMessage2(ppStr.text + 659000, 0, 6);
            ShortCutState[(SelectedShortCut & 1) * 5 + slot] = 10;
            return;
        }
        if (Xion.record.weaponKind == 4 && group == 1 && skill == 4 && RecallIsLoaded() < 0) {
            ShortCutState[(SelectedShortCut & 1) * 5 + slot] = 10;
            FormalMessage2(ppStr.text + 660000, 0, 4);
            return;
        }
        if (pSkill.groups[group][skill].family > 9 &&
            (pSkill.groups[group][skill].family + 10) / 20 != Xion.record.weaponKind % 3 + 1 && group != 3) {
            FormalMessage2(ppStr.text + 661000, 0, 4);
            ShortCutState[(SelectedShortCut & 1) * 5 + slot] = 10;
            return;
        }
        if (pSkill.groups[group][skill].unk_28[1] == 255)
            cost = Xion.record.manaResource.current;
        else
            cost = getFormalEquationVal(GetSkillLevel(group, skill), pSkill.groups[group][skill].unk_28[0],
                                        pSkill.groups[group][skill].unk_28[1], pSkill.groups[group][skill].unk_28[2]);
        if (Xion.record.manaResource.current < cost) {
            ShortCutState[(SelectedShortCut & 1) * 5 + slot] = 10;
            FormalMessage2(ppStr.text + 662000, 0, 4);
            return;
        }
        if (getSkillValIndex(184, group, skill) && GetDerivativeCount(93, 0)) {
            ShortCutState[(SelectedShortCut & 1) * 5 + slot] = 10;
            FormalMessage2(ppStr.text + 663000, 0, 4);
            return;
        }
        if (getSkillValIndex(185, group, skill) &&
            GetDerivativeCount(92, 0) >= getSkillValIndex(185, group, skill) / 10) {
            ShortCutState[(SelectedShortCut & 1) * 5 + slot] = 10;
            FormalMessage2(ppStr.text + 664000, 0, 4);
            return;
        }
        /* A summon that is still doing its job blocks the skill. Slot 1 reports group 1 kinds 10 and 36
           and group 2 kind 37; slot 2 reports group 2 kind 37 and group 1 kind 10. */
        if (getSkillValIndex(186, group, skill)) {
            first = GetEntityKind(200, 0);
            second = GetEntityKind(200, 1);
            if (first != -1 && GetAIState(first) != 50) {
                if ((group == 2 && gEntity.entities[first].kind == 37) ||
                    (group == 1 && (gEntity.entities[first].kind == 10 ||
                                    gEntity.entities[first].kind == 36))) {
                    ShortCutState[(SelectedShortCut & 1) * 5 + slot] = 10;
                    FormalMessage2(ppStr.text + 663000, 0, 4);
                    return;
                }
            }
            if (second != -1 && GetAIState(second) != 50) {
                if ((group == 2 && gEntity.entities[second].kind == 37) ||
                    (group == 1 && gEntity.entities[second].kind == 10)) {
                    ShortCutState[(SelectedShortCut & 1) * 5 + slot] = 10;
                    FormalMessage2(ppStr.text + 663000, 0, 4);
                    return;
                }
            }
        }
        if (pSkill.groups[group][skill].unk_1a[0] == 4) {
            SetBuff(pSkill.groups[group][skill].kinds[0],
                    getFormalEquationVal(GetSkillLevel(group, skill), pSkill.groups[group][skill].equations[0],
                                         pSkill.groups[group][skill].values[0],
                                         pSkill.groups[group][skill].parameters[0]),
                    pSkill.groups[group][skill].kinds[1],
                    getFormalEquationVal(GetSkillLevel(group, skill), pSkill.groups[group][skill].equations[1],
                                         pSkill.groups[group][skill].values[1],
                                         pSkill.groups[group][skill].parameters[1]),
                    pSkill.groups[group][skill].kinds[2],
                    getFormalEquationVal(GetSkillLevel(group, skill), pSkill.groups[group][skill].equations[2],
                                         pSkill.groups[group][skill].values[2],
                                         pSkill.groups[group][skill].parameters[2]),
                    getSkillValIndex(171, group, skill) * 12 * (Xion.record.unk_881d[5] + 100) / 100,
                    ShortCutIconNum[(SelectedShortCut & 1) * 5 + slot]);
            SetSound(122);
        }
        SetLastRunSkill(ShortCutInfoNumber[(SelectedShortCut & 1) * 5 + slot]);
        AddControlStack(pSkill.groups[group][skill].aiKey);
        cooldown = getFormalEquationVal(GetSkillLevel(group, skill), 0, pSkill.groups[group][skill].baseCooldown * 12,
                                        pSkill.groups[group][skill].unk_28[3]);
        if (getSkillVal(173) + Xion.record.skillCooldownReductionPermille != 0) {
            rate = 500;
            if (1000 - getSkillVal(173) * 10 - Xion.record.skillCooldownReductionPermille > 500)
                rate = 1000 - getSkillVal(173) * 10 - Xion.record.skillCooldownReductionPermille;
            cooldown = cooldown * rate / 1000;
        }
        pSkill.groups[group][skill].cooldown = cooldown;
        pSkill.groups[group][skill].totalCooldown = cooldown;
        UseMana(cost);
        return;
    }
    if (kind == 2) {
        itemSlot = GetItemSlotNum(32, ShortCutInfoNumber[(SelectedShortCut & 1) * 5 + slot]);
        item = &Xion.record.items[itemSlot];
        pSelectedItem.items[0] = item;
        if ((unsigned short)(Xion.record.items[itemSlot].stats.values[ITEM_STAT_BONUS_KIND] - 1) < 4 &&
            ItemCoolTime.records[Xion.record.items[itemSlot].stats.values[ITEM_STAT_BONUS_KIND] - 1].cooldown != 0) {
            FormalMessage2(ppStr.text + 659000, 0, 6);
            ShortCutState[(SelectedShortCut & 1) * 5 + slot] = 10;
        } else if (GetItCount(item) <= 0) {
            ShortCutState[(SelectedShortCut & 1) * 5 + slot] = 10;
        } else if (Xion.record.items[itemSlot].costume == 1) {
            pSelectedItem.items[0] = item;
            CallPopup(75, 0, 1);
        } else
            UseItem(item, Xion.record.items[itemSlot].icon);
    }
}
