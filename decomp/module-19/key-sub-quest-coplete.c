#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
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
#include "../include/graphics-globals.h"
#include "../include/popup.h"

extern int GetExp(int), GetHScreenSizeX(void), GetHScreenSizeY(void);
extern int SetQuestPrizeSelectedItem(int, int, int);
extern void CallPopup(int kind, int first, int second);
extern void AddGold(int), CheckNCallNewSubQuest(int);
extern void FormalMessage2(const char *text, int unused, int color);
extern void CheckQuest(void), LoadMainUI(void);
extern int LoadSubQuestEvent(int index, int bank);
extern void SetCompleteSubQuest(int), SquestShift(void);
extern int getItemKind(int kind,unsigned number,int count);
extern void setDescript(int, int, int, int, int, int, int, int, int, unsigned short *, int *);
#ifndef C2R_PORT
extern void *memset(void *, int, unsigned);
extern int sprintf(char *, const char *, ...);
extern char *strcpy(char *, const char *);
#endif

/* KeySubQuestCoplete 0x80760, 608 bytes */
/* Grant the selected sub-quest rewards, then remove the finished record. */
void KeySubQuestCoplete(int key)
{
    int index;
    int next;
    int completed;
    if (key != -5) return;
#ifdef C2R_PORT
    extern int port_game_quest(int,unsigned);
    extern void port_game_rewarded(int);
    int reward = 0;
#endif
    for (index = 1; index < 8; index++) {
        if (Quest.records[index].id == PopupState.unsignedValues[0]) break;
    }
    if (index == 8) index = -1;
    if (index != -1) {
#ifdef C2R_PORT
        reward = port_game_quest(1,Quest.records[index].id);
        if (!reward) return;
#endif
        if (Quest.records[index].packedA != 0) {
            AddGold(Quest.records[index].packedA);
            sprintf(TEMPchar.text, "%d Gold", Quest.records[index].packedA);
            FormalMessage2(TEMPchar.text, 0, 6);
        }
        if (Quest.records[index].packedB != 0) {
            if (GetExp(Quest.records[index].packedB)) {
                sprintf(TEMPchar.text, "%d Exp", Quest.records[index].packedB);
                FormalMessage2(TEMPchar.text, 0, 2);
            } else {
                strcpy(TEMPchar.text, "Max Exp");
                FormalMessage2(TEMPchar.text, 0, 2);
            }
        }
        if (Quest.records[index].rewardKind < 34) {
            getItemKind(Quest.records[index].rewardKind, Quest.records[index].rewardIndex,
                        Quest.records[index].rewardCount);
        } else {
            switch (Quest.records[index].rewardKind) {
            case 50:
                CallPopup(160, 0, SetQuestPrizeSelectedItem(1, Quest.records[index].rewardIndex,
                                                            Quest.records[index].rewardCount));
                break;
            case 51:
                CallPopup(161, 0, SetQuestPrizeSelectedItem(2, Quest.records[index].rewardIndex,
                                                            Quest.records[index].rewardCount));
                break;
            case 52:
                CallPopup(162, 0, SetQuestPrizeSelectedItem(1, Quest.records[index].rewardIndex,
                                                            Quest.records[index].rewardCount));
                break;
            case 53:
                CallPopup(163, 0, SetQuestPrizeSelectedItem(2, Quest.records[index].rewardIndex,
                                                            Quest.records[index].rewardCount));
                break;
            case 54:
                CallPopup(164, 0, 0);
                break;
            case 55:
                CallPopup(165, 0, 0);
                break;
            case 56: {
                unsigned char job;
                int x;
                CallPopup(166, 0, 0);
                LoadMainUI();
                job = Xion.record.job / 3 * 3;
                x = GetHScreenSizeX() - 95 * m_scale;
                setDescript(4, job, x, GetHScreenSizeY() - 40 * m_scale, 187 * m_scale,
                            140 * m_scale, 15 * m_scale, 1, 10, 0, &PopupState.values[1]);
                break;
            }
            case 57:
                CallPopup(167, 0, 0);
                break;
            }
        }
        next = Quest.records[index].nextQuest;
        SetCompleteSubQuest(Quest.records[index].id);
        completed = Quest.records[index].id;
    }
    /* As shipped, a missing quest clears record -1 with next/completed unset. */
    memset(&Quest.records[index], 0, sizeof(QuestRecord));
    Quest.records[index].id = 0xffff;
    SquestShift();
    if (next != 10000) LoadSubQuestEvent(next, 0);
    CheckQuest();
    if (completed != 0 && next == 10000) CheckNCallNewSubQuest(completed);
#ifdef C2R_PORT
    if (reward) port_game_rewarded(reward);
#endif
}
