#ifdef C2R_PORT
#include <stdio.h>
#endif

#include "../include/primitive.h"

/* Quest record (528 bytes). Local flat copy of include/quest.h's QuestRecord:
   retail addresses the reward bytes as (record + 0x20) + 0/1/2, which GCC emits only
   when they are direct members. The header's nested `fields` union at 0x14
   makes GCC split the offset into (record + 24) + 8/9/10. */
typedef struct QuestRecord {
    unsigned packedA;
    unsigned packedB;
    unsigned short primaryMap;
    unsigned short alternateMap;
    unsigned short id;
    unsigned short preceding;
    unsigned short nextQuest;
    unsigned short exitMap;
    Byte mainQuest;
    Byte repeatPolicy;
    Byte primaryType;
    Byte primaryA;
    Byte primaryB;
    Byte primaryC;
    Byte primaryD;
    Byte primaryE;
    Byte alternateType;
    Byte alternateA;
    Byte alternateB;
    Byte alternateC;
    Byte rewardKind;
    Byte rewardIndex;
    Byte rewardCount;
    Byte npc;
    Byte job;
    Byte alternateNpc;
    Byte alternateJob;
    Byte required;
    Byte alternateRequired;
    Byte current;
    char mapName[40];
    Byte unk_52[40];
    char targetName[40];
    char rewardName[60];
    char name[50];
    char description[256];
} QuestRecord;

_Static_assert(sizeof(QuestRecord) == 528, "quest record stride");
_Static_assert(__builtin_offsetof(QuestRecord, id) == 12, "quest identifier");
_Static_assert(__builtin_offsetof(QuestRecord, rewardKind) == 32, "quest reward kind");

typedef union QuestStorage {
    QuestRecord records[8];
    Byte bytes[4224];
} QuestStorage;

extern QuestStorage Quest;
#include "../include/text.h"
#include "../include/player.h"
#include <stddef.h>

/* Local field names describe the map-clear quest checks; other fields stay unknown. */




_Static_assert(sizeof(QuestRecord) == 528, "quest record stride");
_Static_assert(offsetof(QuestRecord, targetName) == 122, "quest target name offset");
_Static_assert(offsetof(Player, questAction) == 0x8706, "quest action offset");





extern int GetItemCount(int, int);
extern void TrashItemKind(unsigned kind, unsigned index, int count);
#ifndef C2R_PORT
extern int sprintf(char *, const char *, ...);
#endif
extern void FormalMessage2(const char *text, int unused, int color);
extern void CheckQuest(void);

/* QuestValCheck_GetItem 0x7fef0, 260 bytes */
int QuestValCheck_GetItem(unsigned kind, unsigned item, int unused) {
    int slot;
    int count = GetItemCount(kind, item);
    int changed = 0;
    for (slot = 0; slot < 8; slot++) {
        if (Quest.records[slot].id != 65535 && Quest.records[slot].primaryType == 5 &&
            Quest.records[slot].primaryA == kind && Quest.records[slot].primaryB == item &&
            Quest.records[slot].current < Quest.records[slot].required) {
            int oldCount = Quest.records[slot].current;
            Quest.records[slot].current = count;
            if (Quest.records[slot].current > Quest.records[slot].required)
                Quest.records[slot].current = Quest.records[slot].required;
            if (oldCount < Quest.records[slot].current) {
                changed = 1;
                if (Quest.records[slot].alternateType == 5) {
                    sprintf(TEMPchar.text, "%s%s %d/%d", Quest.records[slot].targetName, ppStr.rows[655],
                            Quest.records[slot].current, Quest.records[slot].required);
                    FormalMessage2(TEMPchar.text, 0, 5);
                }
            }
            if (Quest.records[slot].current == Quest.records[slot].required) {
                CheckQuest();
                if (Quest.records[slot].alternateNpc == 255 && Quest.records[slot].alternateJob == 255 && slot == 0) {
                    TrashItemKind(Quest.records[0].primaryA, Quest.records[0].primaryB, Quest.records[0].primaryC);
                    QuestValCheck_GetItem(Quest.records[0].primaryA, Quest.records[0].primaryB, 0);
                    Xion.record.questAction = 36;
                }
            }
        }
    }
    return changed;
}
