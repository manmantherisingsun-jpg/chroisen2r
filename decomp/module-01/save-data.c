#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/buff.h"
#include "../include/item-state.h"
#include "../include/world-tags.h"
#include "../include/item-tables.h"
#include "../include/skill-counts.h"
#include "../include/primitive.h"
#include "../include/text.h"
#include "../include/entity.h"
#include "../include/item.h"
#include <stddef.h>

/* Local record types without the shared headers' byte-view unions (as in the registered
 * LoadData unit). A load through a union view points to anything in GCC 4.8's points-to
 * result, the saved bytes escape through MC_fsWrite, and every call would then clobber the
 * address-taken loop counter; retail keeps the counter across GetItCount, so the original
 * Player and Quest records were plain structs. Layouts are those of include/player.h and
 * include/quest.h. */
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

extern Player Xion;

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

typedef struct QuestBank {
    QuestRecord records[8];
} QuestBank;

extern QuestBank Quest;

#define SAVE_BUFFER_SIZE 6000
#define SAVE_BASE_SIZE 3265
#define ITEM_COUNT 125




extern struct Item AliceItem[4];

#include "../include/skill.h"
#include "../include/world-map.h"

extern unsigned long long GlobalTimer;

extern unsigned char TelePortTag;
extern unsigned char cumap[176];
extern unsigned char SelectedShortCut;
extern unsigned alicebufftime;

/* Halfword icon numbers (RunShortCut and SetpSelectedItem index them as halfwords). */
extern unsigned short ShortCutIconNum[10];

extern int CanSave(void);
extern void FormalMessage2(const char *text, int unused, int color);
extern int GetItCount(const struct Item *item);
extern unsigned GetValDECODE(unsigned value, unsigned key);
extern unsigned long long MC_knlCurrentTime(void);
extern intptr_t MC_fsOpen(const char *name, int mode, int flags);
extern void MC_fsWrite(intptr_t  file, const void *data, unsigned size);
extern void MC_fsClose(intptr_t  file);
#ifndef C2R_PORT
extern void *memcpy(void *dest, const void *source, size_t size);
extern void *memset(void *dest, int value, size_t size);
extern int sprintf(char *dest, const char *format, ...);
#endif

_Static_assert(sizeof(struct Item) == 276, "item stride");
_Static_assert(sizeof(Player) == 34884, "player allocation");
_Static_assert(sizeof(Entity) == 4356, "entity stride");
_Static_assert(sizeof(QuestRecord) == 528, "quest stride");
_Static_assert(offsetof(Player, job) == 0x8802, "player job");
_Static_assert(offsetof(Entity, levelBytes) == 0xffc, "actor level");

/* SaveData 0x1877c, 1676 bytes */
int SaveData(int slot)
{
    unsigned char data[SAVE_BUFFER_SIZE];
    int size;
    char name[20];
    int pos;
    int index = 0;
    int group;
    intptr_t file;
    switch (CanSave()) {
    case 1:
        FormalMessage2(ppStr.rows[243], 0, 2);
        return 0;
    case 2:
        FormalMessage2(ppStr.rows[244], 0, 2);
        return 0;
    case 3:
        FormalMessage2(ppStr.rows[245], 0, 2);
        return 0;
    }
    memset(data, 0, sizeof(data));
    GlobalTimer = MC_knlCurrentTime();
    size = gSkillCount[0] + gSkillCount[1] + gSkillCount[2] + SAVE_BASE_SIZE;
    memcpy(data, &size, 4);
    memcpy(data + 4, &GlobalTimer, 8);
    memcpy(data + 12, &Xion.job, 1);
    memcpy(data + 13, &Xion.weaponKind, 1);
    memcpy(data + 14, &Xion.jobAdvancement, 1);
    memcpy(data + 15, &gEntity.entities[0].level, 2);
    memcpy(data + 17, gEntity.entities[0].costumeBytes, 20);
    memcpy(data + 37, &gEntity.entities[0].unsignedHealth, 4);
    /* Retail decodes the gold into the later loop counter (one stack slot). */
    index = GetValDECODE(Xion.gold, MyGoldKey);
    memcpy(data + 41, &index, 4);
    memcpy(data + 45, &Xion.experience, 4);
    memcpy(data + 49, &Xion.mana, 4);
    memcpy(data + 53, &Xion.unk_2c, 4);
    memcpy(data + 57, &Xion.mainQuest, 2);
    memcpy(data + 59, Xion.baseStats, 10);
    memcpy(data + 69, &Xion.attributePoints, 2);
    memcpy(data + 71, &Xion.skillPoints, 2);
    memcpy(data + 73, Xion.completedQuests, 40);
    memcpy(data + 113, Xion.popupQuests, 40);
    memcpy(data + 153, Xion.bagCapacity, 5);
    memcpy(data + 158, &TelePortTag, 1);
    memcpy(data + 159, EnemyTownTelePortTag, 3);
    memcpy(data + 162, DungeonTelePortTag, 2);
    memcpy(data + 164, Xion.equipment, 10);
    memcpy(data + 174, Xion.titleCounts, 60);
    memcpy(data + 234, &Xion.selectedTitle, 1);
    memcpy(data + 235, &gEntity.entities[0].x, 2);
    memcpy(data + 237, &gEntity.entities[0].y, 2);
    memcpy(data + 239, cumap, 2);
    memcpy(data + 241, &gEntity.entities[0].facing, 1);
    memcpy(data + 242, &WMap.region, 2);
    pos = 244;
    for (index = 0; index < ITEM_COUNT; index++) {
        memcpy(data + pos, &Xion.items[index].kind, 1);
        memcpy(data + pos + 1, &Xion.items[index].number, 1);
        memcpy(data + pos + 2, &Xion.items[index].stats, 10);
        memcpy(data + pos + 12, &Xion.items[index].strengthen, 1);
        memcpy(data + pos + 13, Xion.items[index].options, 3);
        memcpy(data + pos + 16, Xion.items[index].values, 3);
        memcpy(data + pos + 19, &Xion.items[index].prefix, 1);
        memcpy(data + pos + 20, &Xion.items[index].prefixValue, 1);
        data[pos + 21] = GetItCount(&Xion.items[index]);
        pos += 22;
    }
    for (index = 1; index < 8; index++) {
        memcpy(data + pos, &Quest.records[index].id, 2);
        pos += 2;
    }
    for (index = 0; index < 8; index++)
        data[pos++] = Quest.records[index].current;
    memcpy(data + pos, ShortCutInfoNumber, 10);
    pos += 10;
    for (group = 0; group < 3; group++) {
        for (index = 0; index < gSkillCount[group]; index++) {
            memcpy(data + pos, &pSkill.groups[group][index].level, 1);
            pos++;
        }
    }
    for (index = 0; index < 4; index++) {
        memcpy(data + pos, &AliceItem[index].kind, 1);
        memcpy(data + pos + 1, &AliceItem[index].number, 1);
        memcpy(data + pos + 2, &AliceItem[index].icon, 2);
        memcpy(data + pos + 4, &AliceItem[index].stats.values[ITEM_STAT_PRIMARY], 2);
        memcpy(data + pos + 6, &AliceItem[index].stats.values[ITEM_STAT_SECONDARY], 2);
        memcpy(data + pos + 8, &AliceItem[index].stats.values[ITEM_STAT_DURATION], 2);
        pos += 10;
    }
    memcpy(data + pos, &alicebufftime, 4);
    memcpy(data + pos + 4, &Xion.eventFlags, 4);
    memcpy(data + pos + 8, &SelectedShortCut, 1);
    memcpy(data + pos + 9, &Xion.rebirth, 1);
    memcpy(data + pos + 10, &Xion.itemAttributePointsGranted, 1);
    memcpy(data + pos + 11, &Xion.itemSkillPointsGranted, 1);
    memcpy(data + pos + 12, &Xion.rebirthLevel, 1);
    memcpy(data + pos + 13, Buff.records, 96);
    memcpy(data + pos + 109, ShortCutIconNum, 20);
    memcpy(data + pos + 129, Xion.sudden, 30);
    memcpy(data + pos + 159, &Xion.extreme, 1);
    memcpy(data + pos + 160, &Xion.extremePoints, 1);
    memcpy(data + pos + 161, Xion.extremeSkills, 10);
    memcpy(data + pos + 171, ShortCutInfoKind, 10);
    pos += 181;
    /* The fourth skill list always reserves ten bytes in the save. */
    for (index = 0; index < 10; index++) {
        if (index < gSkillCount[3])
            memcpy(data + pos, &pSkill.groups[3][index].level, sizeof(pSkill.groups[3][index].level));
        pos += sizeof(pSkill.groups[3][index].level);
    }
    memcpy(data + pos, &Xion.stanceEnabled, 2);
    memcpy(data + pos + 2, &gEntity.entities[0].invulnerabilityTimer, 2);
    memcpy(data + pos + 4, &Xion.baseSpriteVariant, 1);
    memcpy(data + pos + 5, Xion.graper, 3);
    sprintf(name, "save%d.dat", slot);
#ifdef C2R_PORT
    {
        extern int port_game_publish_save(const char *,const void *,unsigned);
        int result = port_game_publish_save(name,data,pos + 8);
        if (result >= 0) return result;
    }
#endif
    file = MC_fsOpen(name, 8, 1);
    MC_fsWrite(file, data, pos + 8);
    MC_fsClose(file);
    return 1;
}
