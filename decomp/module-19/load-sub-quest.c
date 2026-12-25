#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/quest.h"
#include "../include/primitive.h"
#include "../include/file.h"
#include "../include/language.h"
/* LoadSubQuest (0x7fff4), called by NPC quest acceptance and event dispatch. */
#include <stddef.h>

extern int FileOpen(const char *, int), FileClose(void), setQuestData(int);
extern int QuestValCheck_GetItem(unsigned kind, unsigned item, int unused);
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned), *memset(void *, int, unsigned);
extern char *strcpy(char *, const char *);
#endif
_Static_assert(sizeof(QuestRecord) == 528, "quest stride");
_Static_assert(offsetof(QuestRecord, name) == 222, "quest name offset");
int LoadSubQuest(int id) {
    int slot;
    Byte *source;
    unsigned short length;
    for (slot = 1; slot < 8; slot++) {
        if (Quest.records[slot].id == 65535) {
            break;
        }
    }
    if (slot == 8) {
        return -1;
    }
    FileOpen("data/squest.dat", 1);
    source = FilePoint.data + (FilePoint.data[id * 4 + 2] * 256 + FilePoint.data[id * 4 + 1]);
    if (source[1] == 255) {
        FileClose();
        Quest.records[slot].id = 65535;
        return -1;
    }
    memset(&Quest.records[slot], 0, sizeof(QuestRecord));
    Quest.records[slot].id = id;
    Quest.records[slot].mainQuest = source[0];
    Quest.records[slot].repeatPolicy = source[1];
    Quest.records[slot].preceding = source[2] + source[3] * 256;
    Quest.records[slot].nextQuest = source[4] + source[5] * 256;
    Quest.records[slot].primaryType = source[9];
    Quest.records[slot].primaryMap = source[10] + source[11] * 256;
    Quest.records[slot].primaryA = source[12];
    Quest.records[slot].primaryB = source[13];
    Quest.records[slot].primaryC = source[14];
    Quest.records[slot].primaryD = source[15];
    Quest.records[slot].primaryE = source[16];
    Quest.records[slot].packedA = source[17] + (source[18] << 8) + (source[19] << 16) + (source[20] << 24);
    Quest.records[slot].packedB = source[21] + (source[22] << 8) + (source[23] << 16) + (source[24] << 24);
    Quest.records[slot].rewardKind = source[25];
    Quest.records[slot].rewardIndex = source[26];
    Quest.records[slot].rewardCount = source[27];
    Quest.records[slot].npc = source[28];
    Quest.records[slot].job = source[29];
    Quest.records[slot].alternateNpc = source[30];
    Quest.records[slot].alternateJob = source[31];
    if (!nLanguage) {
        Byte *text;
        length = source[32] + source[33] * 256;
        memset(Quest.records[slot].name, 0, 50);
        if (length > 50) {
            strcpy(Quest.records[slot].name, "Quest NameLen Over");
        } else {
            memcpy(Quest.records[slot].name, source + 34, length);
        }
        text = source + length + 34;
        length = text[0] + text[1] * 256;
        memset(Quest.records[slot].description, 0, 256);
        if (length > 255) {
            strcpy(Quest.records[slot].description, "Quest DescLen Over");
        } else {
            memcpy(Quest.records[slot].description, text + 2, length);
        }
    }
    FileClose();
    if (nLanguage) {
        int entries = 0;
        int size;
        int offset;
        Byte fields;
        int stride;
        int textStart;
        int field;
        int consumed;
        Byte *data;
        if (nLanguage == 1) {
            FileOpen("data/ko/squest.dat", 1);
        } else if (nLanguage == 2) {
            FileOpen("data/jp/squest.dat", 1);
        } else if (nLanguage == 4) {
            FileOpen("data/ch1/squest.dat", 1);
        } else if (nLanguage == 5) {
            FileOpen("data/ch2/squest.dat", 1);
        } else if (nLanguage == 3) {
            FileOpen("data/tha/squest.dat", 1);
        }
        data = FilePoint.data;
        memcpy(&entries, data, 4);
        fields = data[4];
        stride = (fields + 1) * 4;
        textStart = entries * stride + 5;
        consumed = 0;
        for (field = 0; field < fields; field++) {
            memcpy(&size, data + 9 + id * stride + field * 4, 4);
            memcpy(&offset, data + id * stride + 5, 4);
            offset = textStart + offset + consumed;
            if (field == 0) {
                memset(Quest.records[slot].name, 0, 50);
                if (size > 50) {
                    strcpy(Quest.records[slot].name, "Quest NameLen Over");
                } else {
                    memcpy(Quest.records[slot].name, data + offset, size);
                }
            } else if (field == 1) {
                memset(Quest.records[slot].description, 0, 256);
                if (size > 255) {
                    strcpy(Quest.records[slot].description, "Quest DescLen Over");
                } else {
                    memcpy(Quest.records[slot].description, data + offset, size);
                }
            }
            consumed += size;
        }
    }
    setQuestData(slot);
    if (Quest.records[slot].primaryType == 5) {
        QuestValCheck_GetItem(Quest.records[slot].primaryA, Quest.records[slot].primaryB, 0);
    }
    return slot;
}
