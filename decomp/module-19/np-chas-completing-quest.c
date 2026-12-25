#include "../include/port-integer.h"
#include "../include/entity.h"
#include "../include/map.h"
#include "../include/quest.h"
#include "../include/world-globals.h"

/* NPChasCompletingQuest 0x7de18, 176 bytes.
   The outer index is stored before the entity cursor advances. */
extern int IsCompleteQuestCondition(int, unsigned short);
extern int IsCorrectQuestNPC(intptr_t, unsigned char, unsigned char);

void NPChasCompletingQuest(void) {
    intptr_t entity = (intptr_t)&gEntity.entities[1];
    int index = 1;
    while (index < gEntityCount) {
        if (*(unsigned char *)(entity + 0x10f5) == 255) {
            int quest;
            unsigned char *marker = (unsigned char *)(entity + 0x10fa);
            *marker = 0;
            for (quest = 0; quest < 8; quest++) {
                intptr_t row = (intptr_t)Quest.unsignedWords + quest * 528;
                if (*(unsigned short *)(row + 12) != 65535 &&
                    IsCompleteQuestCondition(quest, cumap.id) == 1 &&
                    IsCorrectQuestNPC(entity, *(unsigned char *)(row + 37),
                        *(unsigned char *)(row + 38)) == 1) {
                    *marker = 1;
                }
            }
        }
        index++;
        entity += 0x1104;
    }
}
