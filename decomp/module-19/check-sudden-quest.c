#include "../include/player.h"
/* CheckSuddenQuest (0x80b08), updates the event counters for sudden quests. */
struct SuddenRow {
    unsigned char kind, target, count, event;
};
_Static_assert(sizeof(struct SuddenRow) == 4, "sudden quest stride");
extern struct SuddenRow SuddenQuestData[];

extern int LoadSubQuestEvent(int index, int bank);
/* CheckSuddenQuest 0x80b08, 96 bytes */
void CheckSuddenQuest(int unused, unsigned target, int amount) {
    int index = 0;
    do {
        struct SuddenRow *row = SuddenQuestData + index;
        if (row->kind == 2 && row->target == target) {
            unsigned char *counter = &Xion.bytes[index + 0x87df];
            if (*counter < row->count && *counter + amount <= row->count) {
                LoadSubQuestEvent(row->event, 0);
            }
            if (*counter + amount < 255) {
                *counter += amount;
            }
        }
        index++;
    } while (index != 30);
}
