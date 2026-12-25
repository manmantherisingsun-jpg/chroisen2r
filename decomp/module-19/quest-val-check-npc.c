#include "../include/map.h"
/* Flat quest record, as in QuestValCheck_MapClear (decomp/module-19/quest-val-check-map-clear.c); member
 * names follow include/quest.h, whose byte-field union changes the address bases. */
typedef struct QuestRecord {
    unsigned char unk_0000[8];
    unsigned short primaryMap;
    unsigned char unk_000a[2];
    unsigned short id;
    unsigned char unk_000e[8];
    unsigned char primaryType;
    unsigned char primaryA;
    unsigned char primaryB;
    unsigned char primaryC;
    unsigned char unk_001a[11];
    unsigned char alternateNpc;
    unsigned char alternateJob;
    unsigned char required;
    unsigned char unk_0028;
    unsigned char current;
    unsigned char unk_002a[80];
    char targetName[40];
    unsigned char unk_00a2[366];
} QuestRecord;
_Static_assert(sizeof(QuestRecord) == 528, "quest record stride");
_Static_assert(__builtin_offsetof(QuestRecord, primaryType) == 22, "quest objective type");
_Static_assert(__builtin_offsetof(QuestRecord, alternateNpc) == 37, "quest completion NPC");
_Static_assert(__builtin_offsetof(QuestRecord, current) == 41, "quest current count");
extern QuestRecord Quest[8];
#include "../include/entity.h"
#include "../include/player.h"
/* QuestValCheck_NPC (0x80304), called when interacting with a quest NPC. */

_Static_assert(sizeof(Entity) == 4356, "entity stride");

extern int IsCompleteQuestCondition(int slot, int npc);
extern int IsCorrectQuestNPC(void *, unsigned char, unsigned char);
extern int QuestInvenCheck(int), GetPopup(void);
extern void TrashItemKind(unsigned kind, unsigned index, int count);
extern int QuestValCheck_GetItem(unsigned kind, unsigned item, int unused);
extern int LoadEvent(int event);
extern int LoadSubQuestEvent(int index, int bank);
extern void CheckQuest(void);
extern void CallPopupFirst(int, int, int);
int QuestValCheck_NPC(int npc) {
    int slot;
    for (slot = 0; slot < 8; slot++) {
        if (Quest[slot].id != 65535 && IsCompleteQuestCondition(slot, cumap.id) == 1 &&
            IsCorrectQuestNPC(&gEntity.entities[npc], Quest[slot].alternateNpc, Quest[slot].alternateJob) == 1) {
            if (Quest[slot].primaryType == 1) {
                Quest[slot].current = 1;
            }
            if (QuestInvenCheck(slot) == 0) {
                if (GetPopup() != 95) {
                    CallPopupFirst(95, 5, 0);
                }
            } else {
                if (slot == 0) {
                    if (Quest[0].primaryType == 5) {
                        TrashItemKind(Quest[0].primaryA, Quest[0].primaryB, Quest[0].primaryC);
                        QuestValCheck_GetItem(Quest[0].primaryA, Quest[0].primaryB, 0);
                    }
                    Xion.record.mainQuest++;
                    LoadEvent(Xion.record.mainQuest);
                } else {
                    if (Quest[slot].primaryType == 5) {
                        TrashItemKind(Quest[slot].primaryA, Quest[slot].primaryB, Quest[slot].primaryC);
                        QuestValCheck_GetItem(Quest[slot].primaryA, Quest[slot].primaryB, 0);
                    }
                    LoadSubQuestEvent(Quest[slot].id, 1);
                }
                CheckQuest();
                return 1;
            }
        }
    }
    return 0;
}
