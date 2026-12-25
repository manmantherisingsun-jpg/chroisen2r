#ifdef C2R_PORT
#include <stdio.h>
#endif

#include "../include/map.h"
#include "../include/text.h"
#include "../include/player.h"
#include <stddef.h>

/* Flat quest record, as in QuestValCheck_MapClear (decomp/module-19/quest-val-check-map-clear.c): the
 * byte-field union in include/quest.h changes ivopts' loop base here. */
typedef struct QuestRecord {
    unsigned char unk_0000[8];
    unsigned short primaryMap;
    unsigned char unk_000a[2];
    unsigned short id;
    unsigned char unk_000e[8];
    unsigned char primaryType;
    unsigned char primaryA;
    unsigned char primaryB;
    unsigned char unk_0019[12];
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
_Static_assert(offsetof(QuestRecord, primaryType) == 22, "quest objective type");
_Static_assert(offsetof(QuestRecord, current) == 41, "quest current count");
_Static_assert(offsetof(QuestRecord, targetName) == 122, "quest target name");

extern QuestRecord Quest[8];

#ifndef C2R_PORT
extern int sprintf(char *, const char *, ...);
#endif
extern void FormalMessage2(const char *text, int unused, int color);
extern void CheckQuest(void);

/* QuestValCheck_EnemyDead 0x7fa48, 248 bytes */
void QuestValCheck_EnemyDead(unsigned kind,unsigned variant) {
    int slot;
    for (slot = 0; slot < 8; slot++) {
        if (Quest[slot].id != 65535 && Quest[slot].primaryType == 4 &&
            Quest[slot].primaryA == kind && Quest[slot].primaryB == variant &&
            cumap.id == Quest[slot].primaryMap &&
            Quest[slot].required >= Quest[slot].current) {
            Quest[slot].current++;
            if (Quest[slot].current > Quest[slot].required)
                Quest[slot].current = Quest[slot].required;
            if (!Xion.record.questAction)
                sprintf(TEMPchar.text, "%s%s %d/%d", Quest[slot].targetName, ppStr.rows[644],
                        (unsigned)Quest[slot].current, (unsigned)Quest[slot].required);
            FormalMessage2(TEMPchar.text, 0, 5);
            if (Quest[slot].current == Quest[slot].required) {
                CheckQuest();
                if (Quest[slot].alternateNpc == 255 && Quest[slot].alternateJob == 255 && slot == 0)
                    Xion.record.questAction = 36;
            }
        }
    }
}
