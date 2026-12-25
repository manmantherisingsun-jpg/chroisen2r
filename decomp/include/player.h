#ifndef MATCHING_PLAYER_H
#define MATCHING_PLAYER_H

#include "item.h"
#include "resource.h"

typedef struct Player {
    unsigned gold;
    int levelExperience;
    int nextLevelExperience;
    union {
        int totalExperience;
        unsigned experience;
    };
    union {
        struct {
            unsigned maxMana;
            unsigned mana;
        };
        Resource manaResource;
    };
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
    union {
        short mainQuest;
        unsigned char storyBytes[2];
    };
    short questAction;
    union {
        unsigned short titleCounts[30];
        unsigned char titleCountBytes[30][2];
    };
    union {
        short stanceEnabled;
        unsigned char stanceBytes[2];
    };
    union {
        unsigned short baseStats[5];
        unsigned char attributeBytes[5][2];
    };
    union {
        unsigned short attributePoints;
        unsigned char attributePointBytes[2];
    };
    union {
        unsigned short skillPoints;
        unsigned char skillPointBytes[2];
    };
    unsigned short map;
    unsigned short bonusStats[5];
    unsigned char cameraTargetXY[4];
    unsigned short x;
    unsigned short y;
    unsigned short healthRegen;
    unsigned short manaRegen;
    unsigned short healthLeechPermille;
    unsigned short manaLeechPermille;
    unsigned short healthOnKillPermille;
    unsigned short manaOnKillPermille;
    unsigned short enemyAttackReductionPermille;
    unsigned short enemyDefenseReductionPermille;
    unsigned short damageReductionPermille;
    unsigned short unk_877a;
    unsigned short guardRatePermille;
    unsigned short skillCooldownReductionPermille;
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
    unsigned char stiffenChance;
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
    unsigned char criticalEffectFrames;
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

typedef union PlayerStorage {
    Player record;
    unsigned char bytes[0x8844];
    char text[0x8844];
    unsigned short halves[0x8844 / 2];
    short signedHalves[0x8844 / 2];
    int words[0x8844 / 4];
} PlayerStorage;

_Static_assert(sizeof(Player) == 0x8844, "player allocation");
_Static_assert(sizeof(PlayerStorage) == 0x8844, "player storage views");
_Static_assert(__builtin_offsetof(Player, items) == 0x30, "player inventory");
_Static_assert(__builtin_offsetof(Player, npc) == 0x86f8, "player NPC selection");
_Static_assert(__builtin_offsetof(Player, eventFlags) == 0x86fc, "player event flags");
_Static_assert(__builtin_offsetof(Player, mainQuest) == 0x8704, "player main quest");
_Static_assert(__builtin_offsetof(Player, titleCounts) == 0x8708, "player title counts");
_Static_assert(__builtin_offsetof(Player, baseStats) == 0x8746, "player base stats");
_Static_assert(__builtin_offsetof(Player, attributePoints) == 0x8750, "player attribute points");
_Static_assert(__builtin_offsetof(Player, extremeSkills) == 0x8780, "player extreme skills");
_Static_assert(__builtin_offsetof(Player, completedQuests) == 0x878f, "completed quest bits");
_Static_assert(__builtin_offsetof(Player, popupQuests) == 0x87b7, "quest popup bits");
_Static_assert(__builtin_offsetof(Player, bagCapacity) == 0x87fd, "player bag capacities");
_Static_assert(__builtin_offsetof(Player, job) == 0x8802, "player job");
_Static_assert(__builtin_offsetof(Player, weaponKind) == 0x8803, "player weapon kind");
_Static_assert(__builtin_offsetof(Player, extreme) == 0x8809, "player extreme flag");
_Static_assert(__builtin_offsetof(Player, attackBonus) == 0x8815, "player attack bonus");
_Static_assert(__builtin_offsetof(Player, rebirth) == 0x881b, "player rebirth");
_Static_assert(__builtin_offsetof(Player, fade) == 0x8825, "player map fade");
_Static_assert(__builtin_offsetof(Player, equipment) == 0x882e, "player equipment indices");
_Static_assert(__builtin_offsetof(Player, graper) == 0x883b, "player pickup options");

extern PlayerStorage Xion;

#endif
