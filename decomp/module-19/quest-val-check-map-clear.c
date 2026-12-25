#ifdef C2R_PORT
#include <stdio.h>
#endif

#include "../include/map.h"
#include "../include/text.h"
#include "../include/player.h"
#include <stddef.h>

/* Local field names describe the map-clear quest checks; other fields stay unknown. */
typedef struct QuestRecord {
    unsigned char unk_0000[8];
    unsigned short map;
    unsigned char unk_000a[2];
    unsigned short id;
    unsigned char unk_000e[8];
    unsigned char kind;
    unsigned char itemKind;
    unsigned char itemIndex;
    unsigned char itemCount;
    unsigned char unk_001a[2];
    unsigned char requestType;
    unsigned char unk_001d[8];
    unsigned char nextKind;
    unsigned char nextIndex;
    unsigned char required;
    unsigned char unk_0028;
    unsigned char current;
    unsigned char unk_002a[80];
    char targetName[40];
    unsigned char unk_00a2[366];
} QuestRecord;



_Static_assert(sizeof(QuestRecord) == 528, "quest record stride");
_Static_assert(offsetof(QuestRecord, targetName) == 122, "quest target name offset");
_Static_assert(offsetof(Player, questAction) == 0x8706, "quest action offset");

extern QuestRecord Quest[8];




#ifndef C2R_PORT
extern int sprintf(char *, const char *, ...);
#endif
extern void FormalMessage2(const char *text, int unused, int color);
extern void CheckQuest(void);

/* QuestValCheck_MapClear 0x7fb40, 216 bytes */
void QuestValCheck_MapClear(void) {
    int slot;
    for (slot = 0; slot < 8; slot++) {
        if (Quest[slot].id != 65535 && Quest[slot].kind == 6 &&
            Quest[slot].map == cumap.id && Quest[slot].current < Quest[slot].required) {
            Quest[slot].current++;
            sprintf(TEMPchar.text, "%s%s %d/%d", Quest[slot].targetName, ppStr.rows[645],
                    (unsigned)Quest[slot].current, (unsigned)Quest[slot].required);
            FormalMessage2(TEMPchar.text, 0, 5);
            if (Quest[slot].current == Quest[slot].required) {
                CheckQuest();
                if (Quest[slot].nextKind == 255 && Quest[slot].nextIndex == 255 && slot == 0)
                    Xion.record.questAction = 36;
            }
        }
    }
}
