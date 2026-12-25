#include "../include/map.h"
#include "../include/quest.h"
#include "../include/entity.h"
#include "../include/player.h"
/* Quest condition updates: QuestValCheck_Map (0x8041c), QuestValCheck_Location (0x80498).
   Called by map entry and player movement. */

_Static_assert(sizeof(QuestRecord) == 528, "quest stride");
_Static_assert(__builtin_offsetof(QuestRecord, id) == 12, "quest id");
_Static_assert(__builtin_offsetof(QuestRecord, primaryType) == 22, "quest kind");
_Static_assert(__builtin_offsetof(QuestRecord, required) == 39, "quest required count");
_Static_assert(__builtin_offsetof(QuestRecord, current) == 41, "quest current count");




extern int LoadEvent(int event);
extern int LoadSubQuestEvent(int index, int bank);

/* QuestValCheck_Map 0x8041c, 124 bytes */
void QuestValCheck_Map(int map) {
    int slot;
    for (slot = 0; slot < 8; slot++) {
        QuestRecord *row = Quest.records + slot;
        if (row->id != 65535 && row->primaryType == 2 && row->primaryMap == map) {
            unsigned current = row->current;
            unsigned required = row->required;
            if (required <= current) {
                continue;
            }
            row->current++;
            if (row->required == row->current) {
                if (slot == 0) {
                    (*(unsigned short *)(Xion.bytes + 0x8704))++;
                    LoadEvent(*(short *)(Xion.bytes + 0x8704));
                } else LoadSubQuestEvent(row->id, 1);
            }
        }
    }
}
/* QuestValCheck_Location 0x80498, 192 bytes */
void QuestValCheck_Location(void) {
    int slot;
    for (slot = 0; slot < 8; slot++) {
        QuestRecord *row = Quest.records + slot;
        if (row->id != 65535 && row->primaryType == 3 && row->primaryMap == cumap.id) {
            int rh = row->primaryD, rx = row->primaryA, rw = row->primaryC, ry = row->primaryB;
            int x = gEntity.entities[0].x;
            if (rx * 20 < x && x < (rx + rw) * 20) {
                int y = gEntity.entities[0].y;
                if (ry * 20 < y && y < (ry + rh) * 20) {
                    row->current++;
                    (*(unsigned short *)(Xion.bytes + 0x8704))++;
                    LoadEvent(*(short *)(Xion.bytes + 0x8704));
                }
            }
        }
    }
}
