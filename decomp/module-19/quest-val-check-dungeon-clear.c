#ifdef C2R_PORT
#include <stdio.h>
#endif

#include "../include/text.h"
#include "../include/player.h"
/* QuestValCheck_DungeonClear (0x80558), QuestValCheck_EnemyTownClear (0x80630).
 * Completion events call these to advance active quest counters. */
#include <stddef.h>
typedef struct {
    unsigned char unknown_0000[8];
    unsigned short location;
    unsigned char unknown_000a[2];
    unsigned short id;
    unsigned char unknown_000e[8];
    unsigned char kind;
    unsigned char unknown_0017[14];
    unsigned char completion;
    unsigned char unknown_0026;
    unsigned char required;
    unsigned char unknown_0028;
    unsigned char current;
    unsigned char unknown_002a[80];
    char name[40];
    unsigned char unknown_00a2[366];
} QuestRecord;
extern QuestRecord Quest[];


#ifndef C2R_PORT
extern int sprintf(char *, const char *, ...);
#endif
extern void FormalMessage2(const char *text, int unused, int color);
extern int LoadEvent(int event);
extern int LoadSubQuestEvent(int index, int bank);
_Static_assert(sizeof(QuestRecord) == 528, "quest record stride");
_Static_assert(offsetof(QuestRecord, completion) == 37, "quest completion offset");
_Static_assert(offsetof(QuestRecord, name) == 122, "quest name offset");
#ifdef ENEMY_TOWN_QUEST
/* QuestValCheck_EnemyTownClear 0x80630, 208 bytes */
void QuestValCheck_EnemyTownClear(unsigned code) {
#else
/* QuestValCheck_DungeonClear 0x80558, 216 bytes */
void QuestValCheck_DungeonClear(int code) {
#endif
    int slot;
    for (slot = 0; slot < 8; slot++) {
        QuestRecord *row = Quest + slot;
#ifdef ENEMY_TOWN_QUEST
        if (row->id != 65535 && row->kind == 11 && row->location == code) {
#else
        if (row->id != 65535 && row->kind == 10 && row->location == code + 1100) {
#endif
            unsigned current = (unsigned char)(row->current + 1);
            row->current = current;
            sprintf(TEMPchar.text, "%s %s %d/%d", row->name, ppStr.text + 0x9f6c8, current, row->required);
            FormalMessage2(TEMPchar.text, 0, 5);
            if (row->required <= row->current) {
                row->current = row->required;
                if (row->completion == 255) {
                    if (slot == 0) {
                        short next = Xion.record.mainQuest + 1;
                        Xion.record.mainQuest = next;
                        LoadEvent(next);
                    } else {
                        LoadSubQuestEvent(row->id, 1);
                    }
                }
            }
        }
    }
}
