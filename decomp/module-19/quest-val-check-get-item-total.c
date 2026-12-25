#include "../include/quest.h"

#define QUEST_UNUSED_ID 65535
#define QUEST_COLLECT_ITEM 5

extern int GetItemCount(unsigned kind, unsigned number);

static void UpdateQuestItemCount(unsigned kind, unsigned number,
                                const Byte *required, Byte *current)
{
    int count = GetItemCount(kind, number);
    if (count >= 0) {
        if (count > *required) {
            count = *required;
        }
        *current = count;
    }
}

/* QuestValCheck_GetItemTotal 0x7f9c4, 84 bytes */
void QuestValCheck_GetItemTotal(void)
{
    QuestRecord *quest = Quest.records;
    QuestRecord *end = Quest.records + 8;
    do {
        if (quest->id != QUEST_UNUSED_ID && quest->primaryType == QUEST_COLLECT_ITEM) {
            UpdateQuestItemCount(quest->primaryA, quest->primaryB,
                                 &quest->required, &quest->current);
        }
        quest++;
    } while (quest != end);
}
