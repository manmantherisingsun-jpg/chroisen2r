#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/quest.h"
#include "../include/player.h"
/* Quest/menu/skill leaves, original ELF symbols below. */

_Static_assert(sizeof(QuestRecord) == 528, "quest record stride");

struct ExtremeSkillView { unsigned unknown_0000[0x8780 / 4]; unsigned skill : 8; };

#ifndef C2R_PORT
extern void *memset(void *, int, unsigned);
#endif
extern void SetMenuStateVal(int, int), SquestShift(void);
extern int GetMenuStateDepth(void), GetMenuStateVal(int), GetMenuStateVal2(int);
extern void KeyDungeonRecordSearch(int);

/* SubQuestDrop (0x809d0), called by quest abandonment. */
/* SubQuestDrop 0x809d0, 80 bytes */
void SubQuestDrop(int slot) {
    QuestRecord *row = Quest.records + slot;
    memset(row, 0, 528);
    row->id = 65535;
    if (slot == 7 || Quest.records[slot + 1].id == 65535)
        SetMenuStateVal(slot - 1, 2);
    SquestShift();
}

/* IsCompleteQuestCondition (0x7dd9c), called by NPC quest checks. */
/* IsCompleteQuestCondition 0x7dd9c, 68 bytes */
int IsCompleteQuestCondition(int slot, int npc) {
    unsigned char *row = (unsigned char *)(Quest.records + slot);
    if (row[22] == 1) {
        unsigned id = *(unsigned short *)(row + 8);
        if (id == npc || id - 996U <= 3) return 1;
    }
    struct CountView { unsigned char unknown_0000[7]; unsigned char value; };
    struct LimitView { unsigned char unknown_0000; unsigned char value; };
    return ((struct CountView *)((unsigned char *)(Quest.records + slot) + 32))->value ==
           ((struct LimitView *)((unsigned char *)(Quest.records + slot) + 40))->value;
}

/* TouchDungeonRecordSearch (0x6a178), called by the record search touch handler. */
/* TouchDungeonRecordSearch 0x6a178, 84 bytes */
void TouchDungeonRecordSearch(int area) {
    int depth = GetMenuStateDepth();
    if (depth == 3) {
        if (area + GetMenuStateVal2(depth) * 2 == GetMenuStateVal(depth))
            KeyDungeonRecordSearch(-5);
        else
            SetMenuStateVal(area + GetMenuStateVal2(depth) * 2, depth);
    } else {
        if (area == GetMenuStateVal(4)) KeyDungeonRecordSearch(-5);
        else SetMenuStateVal(GetMenuStateVal(4) ^ 1, 4);
    }
}

/* SetExtreamSkill (0x9690c), called by extreme skill selection. */
/* SetExtreamSkill 0x9690c, 76 bytes */
int SetExtreamSkill(int kind) {
    int index;
    for (index = 0; index < 10; index++) {
        if (((struct ExtremeSkillView *)((uintptr_t)Xion.bytes + index))->skill == kind) return -1;
    }
    for (index = 0; index < 10; index++) {
        if (((struct ExtremeSkillView *)((uintptr_t)Xion.bytes + index))->skill == 0) {
            ((struct ExtremeSkillView *)((uintptr_t)Xion.bytes + index))->skill = kind;
            return 1;
        }
    }
    return -2;
}
