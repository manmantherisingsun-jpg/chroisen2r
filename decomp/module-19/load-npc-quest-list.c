#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/quest.h"
#include "../include/primitive.h"
#include "../include/file.h"
#include "../include/entity.h"
#include "../include/player.h"
#include "../include/world-state.h"
#include "../include/language.h"

typedef struct NpcQuest {
    unsigned short id;
    char name[50];
} NpcQuest;

extern NpcQuest NPCSubQuest[];

extern _Bool FileOpen(const char *path, int mode);
extern void FileClose(void);
extern int IsCompleteSubQuest(int), IsCompletePrecedeQuest(int), IsHasQuest(int);
extern int IsCorrectQuestNPC(Entity *, int, int);
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned), *memset(void *, int, unsigned);
extern char *strcpy(char *, const char *);
#endif

/* LoadNPCQuestList 0x7ecd4, 760 bytes */
void LoadNPCQuestList(int entityIndex) {
    int questIds[125];
    QuestRecord record;
    int id;
    int questCount;
    int count;
    int index;
    int enabled;
    Byte *source;
    Byte *file;
    int stride;
    int textBase;
    unsigned short length;
    int nameLength;
    unsigned nameOffset;
    for (index = 0; index < 125; index++)
        questIds[index] = 9999;
    NPCSubQuestcount = 0;
    if (gEntity.entities[entityIndex].type != 255)
        return;
    FileOpen("data/squest.dat", 1);
    questCount = (FilePoint.data[1] + FilePoint.data[2] * 256) >> 2;
    for (id = 0; id < questCount; id++) {
        source = FilePoint.data + FilePoint.data[id * 4 + 2] * 256 + FilePoint.data[id * 4 + 1];
        memset(&record, 0, sizeof(record));
        record.id = id;
        record.mainQuest = source[0];
        record.repeatPolicy = source[1];
        record.preceding = source[2] + source[3] * 256;
        record.nextQuest = source[4] + source[5] * 256;
        enabled = source[6];
        record.npc = source[28];
        record.job = source[29];
        length = source[32] + source[33] * 256;
        memset(NPCSubQuest[NPCSubQuestcount].name, 0, 50);
        questIds[NPCSubQuestcount] = id;
        if (nLanguage == 0) {
            if (length > 50)
                strcpy(NPCSubQuest[NPCSubQuestcount].name, "Quest NameLen Over");
            else
                memcpy(NPCSubQuest[NPCSubQuestcount].name, source + 34, length);
        }
        if (enabled == 1 && record.repeatPolicy != 255 && record.mainQuest < Xion.record.mainQuest &&
            (record.repeatPolicy != 1 || IsCompleteSubQuest(id) != 1) &&
            IsCompletePrecedeQuest(record.preceding) != 0 && IsHasQuest(id) != 1 &&
            IsCorrectQuestNPC(&gEntity.entities[entityIndex], record.npc, record.job) != 0) {
            NPCSubQuest[NPCSubQuestcount].id = record.id;
            NPCSubQuestcount++;
        }
    }
    FileClose();
    if (nLanguage == 0)
        return;
    if (nLanguage == 1)
        FileOpen("data/ko/squest.dat", 1);
    else if (nLanguage == 2)
        FileOpen("data/jp/squest.dat", 1);
    else if (nLanguage == 4)
        FileOpen("data/ch1/squest.dat", 1);
    else if (nLanguage == 5)
        FileOpen("data/ch2/squest.dat", 1);
    else if (nLanguage == 3)
        FileOpen("data/tha/squest.dat", 1);
    file = FilePoint.data;
    memcpy(&count, file, 4);
    stride = (file[4] + 1) * 4;
    textBase = stride * count + 5;
    for (index = 0; index < 125; index++) {
        if (questIds[index] != 9999) {
            int offset = stride * questIds[index];
            memcpy(&nameLength, file + offset + 9, 4);
            memcpy(&nameOffset, file + offset + 5, 4);
            nameOffset += textBase;
            if (nameLength > 50)
                strcpy(NPCSubQuest[index].name, "Quest NameLen Over");
            else
                memcpy(NPCSubQuest[index].name, file + nameOffset, nameLength);
        }
    }
    FileClose();
}
