#ifndef MATCHING_QUEST_H
#define MATCHING_QUEST_H

#include "primitive.h"

typedef struct QuestRecord {
    int packedA; /* reward gold (LoadMainQuest copies it to PrevQuest.gold) */
    int packedB; /* reward experience (PrevQuest.exp) */
    unsigned short primaryMap;
    unsigned short alternateMap;
    unsigned short id;
    unsigned short preceding;
    unsigned short nextQuest;
    unsigned short exitMap;
    Byte mainQuest;
    Byte repeatPolicy;
    Byte primaryType;
    Byte primaryA;
    Byte primaryB;
    Byte primaryC;
    Byte primaryD;
    Byte primaryE;
    Byte alternateType;
    Byte alternateA;
    Byte alternateB;
    Byte alternateC;
    Byte rewardKind;
    Byte rewardIndex;
    Byte rewardCount;
    Byte npc;
    Byte job;
    Byte alternateNpc;
    Byte alternateJob;
    Byte required;
    Byte alternateRequired;
    Byte current;
    char mapName[40];
    Byte unk_52[40];
    char targetName[40];
    char rewardName[60];
    char name[50];
    char description[256];
} QuestRecord;

typedef union QuestStorage {
    QuestRecord records[8];
    Byte bytes[4224];
    Byte rows[8][528];
    char text[4224];
    unsigned short halves[2112];
    unsigned unsignedWords[1056];
} QuestStorage;

_Static_assert(sizeof(QuestRecord) == 528, "quest record stride");
_Static_assert(sizeof(QuestStorage) == 4224, "quest bank allocation");
_Static_assert(__builtin_offsetof(QuestRecord, packedB) == 4, "quest reward experience");
_Static_assert(__builtin_offsetof(QuestRecord, primaryMap) == 8, "quest map");
_Static_assert(__builtin_offsetof(QuestRecord, id) == 12, "quest identifier");
_Static_assert(__builtin_offsetof(QuestRecord, exitMap) == 18, "quest exit map");
_Static_assert(__builtin_offsetof(QuestRecord, mainQuest) == 20, "quest byte fields");
_Static_assert(__builtin_offsetof(QuestRecord, primaryType) == 22, "quest objective type");
_Static_assert(__builtin_offsetof(QuestRecord, alternateType) == 28, "quest completion type");
_Static_assert(__builtin_offsetof(QuestRecord, rewardKind) == 32, "quest reward fields");
_Static_assert(__builtin_offsetof(QuestRecord, alternateNpc) == 37, "quest completion NPC");
_Static_assert(__builtin_offsetof(QuestRecord, required) == 39, "quest required count");
_Static_assert(__builtin_offsetof(QuestRecord, current) == 41, "quest current count");
_Static_assert(__builtin_offsetof(QuestRecord, targetName) == 122, "quest target name");
_Static_assert(__builtin_offsetof(QuestRecord, name) == 222, "quest title");
_Static_assert(__builtin_offsetof(QuestRecord, description) == 272, "quest description");

extern QuestStorage Quest;

#endif
