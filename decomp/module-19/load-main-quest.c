#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/quest.h"
#include "../include/primitive.h"
#include "../include/file.h"
#include "../include/player.h"
#include "../include/language.h"
/* LoadMainQuest (0x7e2b0): reads the current main quest from data/quest.dat (and the
 * translated name and description from the language file) into Quest.records[0]. */

/* The finished quest kept for the reward popup (setXionFirst pays gold and exp from it). */
typedef struct PrevQuestRecord {
    int gold;
    int exp;
    Byte unk_8[2];
    char name[50];
    Byte rewardKind;
    Byte rewardIndex;
    Byte rewardCount;
    Byte unk_3f;
} PrevQuestRecord;
_Static_assert(sizeof(PrevQuestRecord) == 64, "previous quest record");
extern PrevQuestRecord PrevQuest;

extern _Bool FileOpen(const char *path, int mode);
extern void FileClose(void);
extern void NPChasCompletingQuest(void);
extern void SystemOut(const char *, unsigned);
extern void setQuestData(int);
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned);
extern void *memset(void *, int, unsigned);
extern int sprintf(char *, const char *, ...);
extern char *strcpy(char *, const char *);
extern unsigned strlen(const char *);
#endif

void LoadMainQuest(void) {
    unsigned char *p;
    unsigned short length;
    short quest;
    char log[256];

    memset(PrevQuest.name, 0, 50);
    if (Xion.record.mainQuest > 190) {
        Xion.record.mainQuest = 50;
    }
    quest = Xion.record.mainQuest;
    if (quest != 0) {
        memcpy(PrevQuest.name, Quest.records[0].name, strlen(Quest.records[0].name));
        if (quest > 168 && Xion.record.extreme != 0) {
            Xion.record.mainQuest = 171;
        }
    }
    PrevQuest.gold = Quest.records[0].packedA;
    PrevQuest.exp = Quest.records[0].packedB;
    PrevQuest.rewardKind = Quest.records[0].rewardKind;
    PrevQuest.rewardIndex = Quest.records[0].rewardIndex;
    PrevQuest.rewardCount = Quest.records[0].rewardCount;
    if (Xion.record.mainQuest > 170 && Xion.record.extreme == 0) {
        memset(&Quest.records[0], 0, sizeof(QuestRecord));
        return;
    }
    if (FileOpen("data/quest.dat", 1) == 0) {
        return;
    }
    p = FilePoint.data + (FilePoint.data[Xion.record.mainQuest * 4 + 2] * 256 +
                          FilePoint.data[Xion.record.mainQuest * 4 + 1]);
    Quest.records[0].mainQuest = p[0];
    Quest.records[0].primaryType = p[1];
    Quest.records[0].primaryMap = p[2] + p[3] * 256;
    Quest.records[0].primaryA = p[4];
    Quest.records[0].primaryB = p[5];
    Quest.records[0].primaryC = p[6];
    Quest.records[0].primaryD = p[7];
    Quest.records[0].primaryE = p[8];
    if (p[9] == 0) {
        Quest.records[0].alternateType = Quest.records[0].primaryType;
        Quest.records[0].alternateMap = Quest.records[0].primaryMap;
        Quest.records[0].alternateA = Quest.records[0].primaryA;
        Quest.records[0].alternateB = Quest.records[0].primaryB;
        Quest.records[0].alternateC = Quest.records[0].primaryC;
    } else {
        Quest.records[0].alternateType = p[9];
        Quest.records[0].alternateMap = p[10] + p[11] * 256;
        Quest.records[0].alternateA = p[12];
        Quest.records[0].alternateB = p[13];
        Quest.records[0].alternateC = p[14];
    }
    Quest.records[0].packedA = p[15] + p[16] * 0x100 + p[17] * 0x10000 + p[18] * 0x1000000;
    Quest.records[0].packedB = p[19] + p[20] * 0x100 + p[21] * 0x10000 + p[22] * 0x1000000;
    Quest.records[0].rewardKind = p[23];
    Quest.records[0].rewardIndex = p[24];
    Quest.records[0].rewardCount = p[25];
    Quest.records[0].npc = p[26];
    Quest.records[0].job = p[27];
    Quest.records[0].alternateNpc = p[28];
    Quest.records[0].alternateJob = p[29];
    Quest.records[0].exitMap = p[30] + p[31] * 256;
    Quest.records[0].current = 0;
    strcpy(Quest.records[0].name, "1");
    if (nLanguage == 0) {
        length = p[32] + p[33] * 256;
        memset(Quest.records[0].name, 0, 50);
        if (length > 50) {
            strcpy(Quest.records[0].name, "Quest NameLen Over");
        } else {
            memcpy(Quest.records[0].name, p + 34, length);
        }
        p += length + 34;
        length = p[0] + p[1] * 256;
        memset(Quest.records[0].description, 0, 256);
        if (length > 255) {
            strcpy(Quest.records[0].description, "Quest DescLen Over");
        } else {
            memcpy(Quest.records[0].description, p + 2, length);
        }
    }
    FileClose();
    if (nLanguage != 0) {
        unsigned char *data;
        int count;
        int stride;
        int row;
        int fields;
        int i;
        int size;
        int offset;
        int start;
        int total;

        count = 0;
        if (nLanguage == 1) {
            FileOpen("data/ko/quest.dat", 1);
        } else if (nLanguage == 2) {
            FileOpen("data/jp/quest.dat", 1);
        } else if (nLanguage == 4) {
            FileOpen("data/ch1/quest.dat", 1);
        } else if (nLanguage == 5) {
            FileOpen("data/ch2/quest.dat", 1);
        } else if (nLanguage == 3) {
            FileOpen("data/tha/quest.dat", 1);
        }
        data = FilePoint.data;
        memcpy(&count, data, 4);
        fields = data[4];
        stride = (fields + 1) * 4;
        start = stride * count + 5;
        total = 0;
        for (i = 0; i < fields; i++) {
            data = FilePoint.data;
            row = Xion.record.mainQuest * stride;
            memcpy(&size, data + row + 9 + i * 4, 4);
            memcpy(&offset, data + row + 5, 4);
            offset = start + offset + total;
            if (i == 0) {
                memset(Quest.records[0].name, 0, 50);
                if (size > 50) {
                    strcpy(Quest.records[0].name, "Quest NameLen Over");
                } else {
                    memcpy(Quest.records[0].name, data + offset, size);
                }
                sprintf(log, "~%s~", Quest.records[0].name);
                SystemOut(log, strlen(Quest.records[0].name));
            } else if (i == 1) {
                memset(Quest.records[0].description, 0, 256);
                if (size > 255) {
                    strcpy(Quest.records[0].description, "Quest DescLen Over");
                } else {
                    memcpy(Quest.records[0].description, data + offset, size);
                }
            }
            total += size;
        }
    }
    sprintf(log, "00~%s~", Quest.records[0].name);
    SystemOut(log, strlen(Quest.records[0].name));
    setQuestData(0);
    sprintf(log, "11~%s~", Quest.records[0].name);
    SystemOut(log, strlen(Quest.records[0].name));
    NPChasCompletingQuest();
    sprintf(log, "22~%s~", Quest.records[0].name);
    SystemOut(log, strlen(Quest.records[0].name));
}
