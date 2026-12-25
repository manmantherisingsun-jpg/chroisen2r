#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/primitive.h"
#include "../include/file.h"
#include "../include/resource.h"
#include "../include/quest.h"
#include "../include/skill.h"
#include "../include/buff.h"
#include "../include/options.h"
#include "../include/world-map.h"
#include "../include/world-state.h"
#include "../include/world-tags.h"
#include "../include/item-state.h"
#include "../include/item-tables.h"
/* LoadData (0x220b8): reads save<slot>.dat back into the player, the party leader entity,
 * the map, items, quests, skills and options. The layout mirrors SaveData: fixed fields up
 * to byte 244, then a cursor; the sections after the Alice items were added in later
 * versions and are only read while the cursor is still inside the file. */

/* Local record types without the shared headers' byte-view unions. The union views change
 * GCC's points-to result (a load through a union member points to anything, so every call
 * would clobber the address-taken loop counter); retail keeps the counter across calls, so the
 * original records were plain structs. Layouts are those of include/item.h, entity.h,
 * player.h and map.h. */
/* The five stat halfwords of an item; retail indexes them as an array. */
enum ItemStat {
    ITEM_STAT_PRIMARY,
    ITEM_STAT_SECONDARY,
    ITEM_STAT_DURATION,
    ITEM_STAT_BONUS_KIND,
    ITEM_STAT_BONUS_VALUE,
    ITEM_STAT_COUNT
};

typedef unsigned short ItemStatValues[ITEM_STAT_COUNT];

typedef struct ItemStatBytes {
    unsigned char primary[2];
    unsigned char secondary[2];
    unsigned char duration[2];
    unsigned char bonusKind[2];
    unsigned char bonusValue[2];
} ItemStatBytes;

typedef union ItemStats {
    ItemStatValues values;
    ItemStatBytes encoded;
} ItemStats;

typedef struct Item {
    unsigned price;
    ItemStats stats;
    unsigned short icon;
    unsigned short costume;
    unsigned short level;
    char name[40];
    char description[200];
    unsigned char kind;
    unsigned char grade;
    unsigned char number;
    unsigned char strengthen;
    unsigned char options[3];
    unsigned char values[3];
    unsigned char prefix;
    unsigned char prefixValue;
    unsigned char countCode;
    unsigned char flags;
    unsigned char unk_112[2];
} Item;

_Static_assert(sizeof(Item) == 276, "item stride");

typedef struct EntityPosition {
    short x;
    short y;
} EntityPosition;

typedef struct EntityTarget {
    unsigned short x;
    unsigned short y;
} EntityTarget;

typedef struct EntityPartVariant {
    unsigned char variant;
    unsigned char palette;
} EntityPartVariant;

/* Behaviour bytes below partCount. Callers address the record, not partCount. */
typedef struct EntityPartState {
    unsigned char partCount;
    union {
        signed char solid;
        unsigned char active;
    };
    unsigned char partKind;
    unsigned char aiState;
    unsigned char aiSubState;
    unsigned char actionFrame;
    unsigned char motionFrame;
} EntityPartState;

typedef union EntityRoutePoint {
    unsigned word;
    struct {
        short x;
        unsigned short y;
    } coordinates;
} EntityRoutePoint;

typedef struct Entity {
    int seed;
    unsigned char unk_4[2];
    unsigned char attackOrigin;
    unsigned char attackLength;
    unsigned char attackHalfWidth;
    unsigned char unk_9;
    unsigned char unk_a;
    unsigned char unk_b[13];
    int dialogue;
    unsigned unsignedMaximumHealth;
    unsigned unsignedHealth;
    unsigned unk_24;
    unsigned unk_28;
    unsigned unk_2c;
    unsigned unk_30;
    unsigned short shapes[30];
    short images[30];
    unsigned short costumes[10];
    unsigned short skills[36];
    unsigned char unk_108[0xfc0 - 0x108];
    EntityRoutePoint route[10];
    unsigned short targetX;
    unsigned short targetY;
    short xy[2];
    short baseX;
    short baseY;
    unsigned short unk_ff4;
    unsigned short unk_ff6;
    unsigned short aiTimer;
    short probability;
    short level;
    short aggroTimer;
    short id;
    short originalId;
    short unk_1004;
    /* Five halfwords read individually by FrameGoEntitys and DrawEntityNameScaled. */
    unsigned short unk_1006;
    unsigned short unk_1008;
    unsigned short unk_100a;
    unsigned short unk_100c;
    unsigned short unk_100e;
    unsigned short unk_1010;
    short motionState;
    short velocityX;
    short velocityY;
    EntityTarget target;
    short unk_101c;
    unsigned short unk_101e;
    unsigned short mana;
    unsigned short aiKey;
    EntityPartVariant variants[30];
    unsigned char unk_1060[31];
    char title[40];
    char name[40];
    unsigned char unk_10cf;
    unsigned char partCount;
    signed char solid;
    unsigned char partKind;
    unsigned char aiState;
    unsigned char aiSubState;
    unsigned char actionFrame;
    unsigned char motionFrame;
    unsigned char unk_10d7;
    unsigned short motionWord;
    unsigned char facing;
    unsigned char unk_10db;
    unsigned char unk_10dc;
    unsigned char unk_10dd;
    unsigned char weaponKind;
    unsigned char unk_10df;
    unsigned char unk_10e0;
    unsigned char height;
    unsigned char unk_10e2;
    unsigned char unk_10e3;
    unsigned char sightRange;
    unsigned char unk_10e5;
    unsigned char unk_10e6;
    unsigned char unk_10e7;
    unsigned char unk_10e8[2];
    unsigned char attackChoices[3];
    unsigned char selectedAttack;
    unsigned char controlQueue[7];
    unsigned char type;
    unsigned char unk_10f6;
    unsigned char targetIndex;
    unsigned char pattern;
    unsigned char phase;
    unsigned char unk_10fa;
    unsigned char subQuestCount;
    unsigned char unk_10fc[5];
    unsigned char unk_1101;
    unsigned char unk_1102[2];
} Entity;

_Static_assert(sizeof(Entity) == 0x1104, "entity stride");
_Static_assert(__builtin_offsetof(Entity, level) == 0xffc, "entity level");
_Static_assert(__builtin_offsetof(Entity, partKind) == 0x10d2, "entity part kind");
_Static_assert(__builtin_offsetof(Entity, xy) == 0xfec, "entity xy");
_Static_assert(__builtin_offsetof(Entity, facing) == 0x10da, "entity facing");
_Static_assert(__builtin_offsetof(Entity, unk_1004) == 0x1004, "entity 0x1004");
_Static_assert(__builtin_offsetof(Entity, costumes) == 0xac, "entity costumes");
_Static_assert(__builtin_offsetof(Entity, unsignedHealth) == 0x20, "entity health");

typedef struct Player {
    unsigned gold;
    int levelExperience;
    int nextLevelExperience;
    unsigned experience;
    unsigned maxMana;
    unsigned mana;
    unsigned magicalAttackMin;
    unsigned magicalAttackMax;
    unsigned criticalRate;
    unsigned hitRate;
    unsigned evasion;
    unsigned unk_2c;
    Item items[125];
    unsigned unk_86f4;
    int npc;
    unsigned eventFlags;
    unsigned event;
    short mainQuest;
    short questAction;
    unsigned short titleCounts[30];
    short stanceEnabled;
    unsigned short baseStats[5];
    unsigned short attributePoints;
    unsigned short skillPoints;
    unsigned short map;
    unsigned short bonusStats[5];
    unsigned char cameraTargetXY[4];
    unsigned short x;
    unsigned short y;
    unsigned short healthRegen;
    unsigned short manaRegen;
    unsigned short unk_876c;
    unsigned short unk_876e;
    unsigned short unk_8770;
    unsigned short unk_8772;
    unsigned short unk_8774;
    unsigned short unk_8776;
    unsigned short damageReductionPermille;
    unsigned short unk_877a;
    unsigned short guardRatePermille;
    unsigned char unk_877e[2];
    unsigned char extremeSkills[10];
    unsigned char cameraShake[3];
    unsigned char itemAttributePointsGranted;
    unsigned char itemSkillPointsGranted;
    unsigned char completedQuests[40];
    unsigned char popupQuests[40];
    unsigned char sudden[30];
    unsigned char bagCapacity[5];
    unsigned char job;
    unsigned char weaponKind;
    unsigned char jobAdvancement;
    unsigned char showDescription;
    unsigned char unk_8806[2];
    unsigned char learnedLevelBonus;
    unsigned char extreme;
    unsigned char extremePromptHandled;
    unsigned char extremePoints;
    unsigned char unk_880c[2];
    unsigned char unk_880e;
    unsigned char unk_880f[6];
    unsigned char attackBonus;
    unsigned char unk_8816[5];
    unsigned char rebirth;
    unsigned char rebirthLevel;
    unsigned char unk_881d[6];
    unsigned char simulationIntervalTenths;
    unsigned char fadeFramesRemaining;
    signed char fade;
    unsigned char direction;
    unsigned char mapX;
    unsigned char mapY;
    unsigned char fadeIntensity;
    unsigned char unk_882a;
    unsigned char minimapMode;
    unsigned char selectedTitle;
    unsigned char deathSelection;
    unsigned char equipment[10];
    unsigned char criticalCameraShake[3];
    unsigned char graper[3];
    unsigned char townIndex;
    unsigned char baseSpriteVariant;
    unsigned char unk_8840[4];
} Player;

_Static_assert(sizeof(Player) == 34884, "player allocation");
_Static_assert(__builtin_offsetof(Player, job) == 0x8802, "player job");
_Static_assert(__builtin_offsetof(Player, graper) == 0x883b, "player graper");
_Static_assert(__builtin_offsetof(Player, mainQuest) == 0x8704, "player main quest");

typedef struct MapObject {
    unsigned char kind;
    unsigned char flags;
    short x;
    short y;
} MapObject;

typedef struct MapEffect {
    unsigned char kind;
    unsigned char frame;
    unsigned short x;
    unsigned short y;
} MapEffect;

typedef struct Map {
    unsigned short id;
    unsigned short width;
    unsigned short height;
    unsigned short exitCount;
    FileAllocation exits;
    union {
        FileAllocation tileAllocation;
        struct {
            unsigned char *tiles;
            void *tileOwner;
            int tileBytes;
        };
    };
    unsigned char unk_20[12];
    union {
        FileAllocation effectAllocation;
        struct {
            MapEffect *effects;
            void *effectOwner;
            int effectBytes;
        };
    };
    union {
        FileAllocation objectAllocation;
        struct {
            union {
                MapObject *objects;
                unsigned char *objectBytes;
            };
            void *objectOwner;
            int objectSize;
        };
    };
    union {
        FileAllocation depthAllocation;
        struct {
            signed char *heightAdjust;
            void *depthOwner;
            int depthBytes;
        };
    };
    FileAllocation foreground;
    union {
        FileAllocation collisionAllocation;
        struct {
            unsigned char *collision;
            void *collisionOwner;
            int collisionBytes;
        };
    };
    unsigned char unk_68[12];
    unsigned short objectCount;
    unsigned short foregroundCount;
    unsigned short effectCount;
    char name[40];
    unsigned char imageSets[9];
    unsigned char metadata[3];
    unsigned char kind;
    unsigned char hideMap;
} Map;


extern Player Xion;
extern Entity gEntity[25];
extern Map cumap;
extern Item TempSavedItem[10];
extern int tempsaveditemcount;

#define LOG_SIZE 9999

extern int gEntityCount;
extern Item AliceItem[4];
extern unsigned alicebufftime;
extern unsigned long long GlobalTimer;
extern unsigned char TelePortTag;
extern unsigned char SelectedShortCut;
extern unsigned short ShortCutIconNum[10];

extern void InitGameData(void);
/* Implicitly declared in the original (C90 implicit int): retail schedules the argument setup of an
 * int-returning call (the "~2" log line loads the length before the buffer). The definition is an empty stub. */
extern int SystemOut();
extern intptr_t MC_fsOpen(const char *, int, int);
extern int MC_fsRead(intptr_t , void *, unsigned);
extern int MC_fsSeek(intptr_t , int, int);
extern void MC_fsClose(intptr_t );
extern unsigned long long MC_knlCurrentTime(void);
extern void Alloc(unsigned, FileAllocation *);
extern void LoadEntity(int index, int type, unsigned kind, unsigned variant);
extern int SetValENCODE(unsigned *, int);
extern void SetCorrectTotalExp(void);
extern void FreeEntityData(void);
extern void SetCostumeData(int, int);
extern void LoadEntitysImage(void);
extern void SetBalance(void);
extern void LoadMap(Map *, int, int, int);
extern void SetItCount(Item *, int);
extern int IsCountableItem(unsigned kind);
extern int IsExistItem(Item *);
extern void SetItemDataInLoadData(void);
extern int ItemOptionCheck(int);
extern void LoadMainQuest(void);
extern int LoadSubQuest(int id);
extern void LoadSkill(int job, int sourceGroup, unsigned char group);
extern void FreeSkill(int);
extern void LoadExtSkill(void);
extern unsigned GetTag(const unsigned char *, int);
extern void SetTag(unsigned char *, int, unsigned);
extern void SetEnemyStat(int, int, int);
extern void LoadBuffImage(void);
extern void LoadAliceItemIcon(void);
extern int GetLevelExp(int);
extern void LoadShortCutImage(int);
extern void CorrectSuddenQuest(void);
extern void CheckQuest(void);
extern void UpdateCharacterData(void);
extern int GetExp(int);
extern int IsDontMoveEntity(int);
extern int WINE_RAND(int);
extern int IsMovable(const Map *, int, int);
extern int IsCompleteSubQuest(int);
extern int IsHasQuest(unsigned);
extern void UnSetCompleteSubQuest(int);
extern void CallPopup(int kind, int first, int second);
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned);
extern void *memset(void *, int, unsigned);
extern int sprintf(char *, const char *, ...);
extern char *strcpy(char *, const char *);
#endif

/* Returns 1: retail leaves r0 = 1 for the caller, and KeyTitleMenu/KeyPopup declare int LoadData(). */
int LoadData(int slot) {
    FileAllocation file;
    unsigned char *data;
    int i;
    int size;
    intptr_t fp;
    int pos;
    int group;
    unsigned short id;
    char path[20];
    char log[256];

    InitGameData();
    strcpy(log, "~~~~~~~~~~~~~~~~~~~~~~~~~~0");
    SystemOut(log, LOG_SIZE);
    sprintf(path, "save%d.dat", slot);
    fp = MC_fsOpen(path, 1, 1);
    MC_fsRead(fp, &size, 4);
    Alloc(size, &file);
    MC_fsSeek(fp, 0, 0);
    MC_fsRead(fp, file.data, size);
    MC_fsClose(fp);
    GlobalTimer = MC_knlCurrentTime();
    strcpy(log, "~~~~~~~~~~~~~~~~~~~~~~~~~~1");
    SystemOut(log, LOG_SIZE);

    memcpy(&size, file.data, 4);
    memcpy(&GlobalTimer, file.data + 4, 8);
    memcpy(&Xion.job, file.data + 12, 1);
    memcpy(&Xion.weaponKind, file.data + 13, 1);
    memcpy(&Xion.jobAdvancement, file.data + 14, 1);
    memcpy(&gEntity[0].level, file.data + 15, 2);
    gEntityCount = 1;
    LoadEntity(0, 0, 0, Xion.weaponKind);
    memcpy(gEntity[0].costumes, file.data + 17, 20);
    memcpy(&gEntity[0].unsignedHealth, file.data + 37, 4);
    /* Retail reads the decoded gold into the later loop counter's slot. */
    memcpy(&i, file.data + 41, 4);
    MyGoldKey = SetValENCODE(&Xion.gold, i);
    memcpy(&Xion.experience, file.data + 45, 4);
    SetCorrectTotalExp();
    memcpy(&Xion.mana, file.data + 49, 4);
    memcpy(&Xion.unk_2c, file.data + 53, 4);
    memcpy(&Xion.mainQuest, file.data + 57, 2);
    memcpy(Xion.baseStats, file.data + 59, 10);
    memcpy(&Xion.attributePoints, file.data + 69, 2);
    memcpy(&Xion.skillPoints, file.data + 71, 2);
    memcpy(Xion.completedQuests, file.data + 73, 40);
    memcpy(Xion.popupQuests, file.data + 113, 40);
    memcpy(Xion.bagCapacity, file.data + 153, 5);
    memcpy(&TelePortTag, file.data + 158, 1);
    memcpy(EnemyTownTelePortTag, file.data + 159, 3);
    memcpy(DungeonTelePortTag, file.data + 162, 2);
    memcpy(Xion.equipment, file.data + 164, 10);
    memcpy(Xion.titleCounts, file.data + 174, 60);
    memcpy(&Xion.selectedTitle, file.data + 234, 1);
    memcpy(&gEntity[0].xy[0], file.data + 235, 2);
    memcpy(&gEntity[0].xy[1], file.data + 237, 2);
    memcpy(&cumap.id, file.data + 239, 2);
    strcpy(log, "~~~~~~~~~~~~~~~~~~~~~~~~~~2");
    SystemOut(log, LOG_SIZE);
    FreeEntityData();
    SetCostumeData(0, gEntity[0].partKind);
    LoadEntitysImage();
    SetBalance();
    memcpy(&gEntity[0].facing, file.data + 241, 1);
    LoadMap(&cumap, cumap.id, 255, 0);
    memcpy(&WMap.region, file.data + 242, 2);
    strcpy(log, "~~~~~~~~~~~~~~~~~~~~~~~~~~3");
    SystemOut(log, LOG_SIZE);

    pos = 244;
    for (i = 0; i < 125; i++) {
        data = file.data;
        memcpy(&Xion.items[i].kind, data + pos, 1);
        memcpy(&Xion.items[i].number, data + pos + 1, 1);
        memcpy(&Xion.items[i].stats, data + pos + 2, 10);
        memcpy(&Xion.items[i].strengthen, data + pos + 12, 1);
        memcpy(Xion.items[i].options, data + pos + 13, 3);
        memcpy(Xion.items[i].values, data + pos + 16, 3);
        memcpy(&Xion.items[i].prefix, data + pos + 19, 1);
        memcpy(&Xion.items[i].prefixValue, data + pos + 20, 1);
        SetItCount(&Xion.items[i], (signed char)data[pos + 21]);
        pos += 22;
        if (IsCountableItem(Xion.items[i].kind) == 0) {
            SetItCount(&Xion.items[i], 1);
        }
        if (IsExistItem(&Xion.items[i]) == 0) {
            Xion.items[i].kind = 0;
        }
    }
    SetItemDataInLoadData();
    for (i = 0; i < 125; i++) {
        ItemOptionCheck(i);
    }
    LoadMainQuest();
    for (i = 1; i < 8; i++) {
        memset(&Quest.records[i], 0, sizeof(QuestRecord));
        Quest.records[i].id = 0xffff;
        memcpy(&id, file.data + pos, 2);
        pos += 2;
        if (id != 0xffff) {
            LoadSubQuest(id);
        }
    }
    for (i = 0; i < 8; i++) {
        Quest.records[i].current = file.data[pos++];
    }
    LoadSkill(Xion.job, 0, 0);
    if (Xion.jobAdvancement != 0) {
        LoadSkill(Xion.job, 1, 1);
    } else {
        FreeSkill(1);
    }
    if (Xion.jobAdvancement > 1) {
        LoadSkill(Xion.job, 2, 2);
    } else {
        FreeSkill(2);
    }
    memcpy(ShortCutInfoNumber, file.data + pos, 10);
    pos += 10;
    for (group = 0; group < 3; group++) {
        for (i = 0; i < gSkillCount[group]; i++) {
            memcpy(&pSkill.groups[group][i].level, file.data + pos, 1);
            pos++;
        }
    }
    for (i = 0; i < 4; i++) {
        memcpy(&AliceItem[i].kind, file.data + pos, 1);
        memcpy(&AliceItem[i].number, file.data + pos + 1, 1);
        memcpy(&AliceItem[i].icon, file.data + pos + 2, 2);
        memcpy(&AliceItem[i].stats.values[ITEM_STAT_PRIMARY], file.data + pos + 4, 2);
        memcpy(&AliceItem[i].stats.values[ITEM_STAT_SECONDARY], file.data + pos + 6, 2);
        memcpy(&AliceItem[i].stats.values[ITEM_STAT_DURATION], file.data + pos + 8, 2);
        pos += 10;
    }
    data = file.data;
    memcpy(&alicebufftime, data + pos, 4);
    memcpy(&Xion.eventFlags, data + pos + 4, 4);
    memcpy(&SelectedShortCut, data + pos + 8, 1);
    memcpy(&Xion.rebirth, data + pos + 9, 1);
    memcpy(&Xion.itemAttributePointsGranted, data + pos + 10, 1);
    memcpy(&Xion.itemSkillPointsGranted, data + pos + 11, 1);
    memcpy(&Xion.rebirthLevel, data + pos + 12, 1);
    pos += 13;
    if (size > pos) {
        memcpy(Buff.records, data + pos, 96);
        pos += 96;
        /* The shortcut icons follow the buff block (an older save ends after the buffs). */
        if (size > pos) {
            memcpy(ShortCutIconNum, data + pos, 20);
            pos += 20;
        }
    } else {
        memset(Buff.records, 0, 96);
    }
    if (size > pos) {
        memcpy(Xion.sudden, data + pos, 30);
        pos += 30;
    } else {
        memset(Xion.sudden, 0, 30);
    }
    if (size > pos) {
        Xion.extreme = data[pos++];
        Xion.extremePoints = data[pos];
        pos++;
    } else {
        Xion.extreme = 0;
        Xion.extremePoints = 0;
    }
    if (size > pos) {
        memcpy(Xion.extremeSkills, file.data + pos, 10);
        memcpy(ShortCutInfoKind, file.data + pos + 10, 10);
        LoadExtSkill();
        pos += 20;
        /* The fourth skill list always reserves ten bytes in the save. */
        for (i = 0; i < 10; i++) {
            if (i < gSkillCount[3]) {
                memcpy(&pSkill.groups[3][i].level, file.data + pos, 1);
            }
            pos++;
        }
    } else {
        memset(Xion.extremeSkills, 0, 10);
        memset(ShortCutInfoKind, 0, 10);
        for (i = 0; i < gSkillCount[3]; i++) {
            pSkill.groups[3][i].level = 0;
        }
    }
    if (size > pos) {
        memcpy(&Xion.stanceEnabled, file.data + pos, 2);
        memcpy(&gEntity[0].unk_1004, file.data + pos + 2, 2);
        pos += 4;
    } else {
        Xion.stanceEnabled = 0;
        gEntity[0].unk_1004 = 0;
    }
    if (size > pos) {
        memcpy(&Xion.baseSpriteVariant, file.data + pos, 1);
        pos++;
    } else {
        Xion.baseSpriteVariant = 2;
    }
    if (size > pos) {
        memcpy(Xion.graper, file.data + pos, 3);
    } else {
        Xion.graper[0] = 1;
        Xion.graper[1] = 1;
        Xion.graper[2] = 1;
    }
    if (Xion.extreme != 0) {
        Xion.rebirthLevel = 250;
    }
    if (Xion.rebirth != 0 && GetTag(&TelePortTag, 6) == 0) {
        SetTag(&TelePortTag, 6, 1);
    }
    for (i = 1; i < gEntityCount; i++) {
        SetEnemyStat(i, gEntity[i].level, 0);
    }
    LoadBuffImage();
    LoadAliceItemIcon();
    Xion.nextLevelExperience = GetLevelExp(gEntity[0].level);
    LoadShortCutImage(255);
    CorrectSuddenQuest();
    CheckQuest();
    UpdateCharacterData();
    GetExp(0);
    Xion.x = gEntity[0].xy[0];
    Xion.y = gEntity[0].xy[1];
    Xion.event = -1;
    tempsaveditemcount = 0;
    memset(TempSavedItem, 0, sizeof(TempSavedItem));
    LoadEntitysImage();
    if (IsDontMoveEntity(0) != 0) {
        do {
            gEntity[0].xy[0] = WINE_RAND(cumap.width * 20 - 1);
            gEntity[0].xy[1] = WINE_RAND(cumap.height * 20 - 1);
        } while (IsMovable(&cumap, gEntity[0].xy[0], gEntity[0].xy[1]) != 1);
    }
    if (Xion.jobAdvancement < 2 && IsCompleteSubQuest(192) == 1 && IsCompleteSubQuest(193) == 1 &&
        IsHasQuest(193) == 0) {
        UnSetCompleteSubQuest(192);
        UnSetCompleteSubQuest(193);
    }
    if (GetTag(&MyOption.record.grabberNoticeSeen, 0) == 0) {
        CallPopup(250, 0, 0);
    }
    prevMapKind = 1;
    return 1;
}
