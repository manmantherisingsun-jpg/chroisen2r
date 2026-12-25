#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/item.h"
#include "../include/resource.h"
#include "../include/buff.h"
#include "../include/entity.h"
#include "../include/skill.h"
#include "../include/item-state.h"

/*
 * Local copy of include/player.h's Player: retail stores a halfword at 0x877e
 * (the capped option 52), which the header models as unsigned char[2].
 * Every other member is unchanged.
 */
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
    unsigned short unk_876c;
    unsigned short unk_876e;
    unsigned short unk_8770;
    unsigned short unk_8772;
    unsigned short unk_8774;
    unsigned short unk_8776;
    unsigned short damageReductionPermille;
    unsigned short unk_877a;
    unsigned short guardRatePermille;
    unsigned short skillCooldownReductionPermille;   /* retail stores it as a halfword (header has unsigned char[2]) */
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

typedef union PlayerStorage {
    Player record;
    unsigned char bytes[0x8844];
} PlayerStorage;

_Static_assert(sizeof(Player) == 0x8844, "player allocation");
_Static_assert(__builtin_offsetof(Player, skillCooldownReductionPermille) == 0x877e, "player option 52 cap");

extern PlayerStorage Xion;

/*
 * Local copy of include/comparison.h's record: retail compares mana and health
 * signed (bge), so the four resource words are int here.
 */
struct Comparison {
    int maxMana;
    int mana;
    int maxHealth;
    int health;
    unsigned physicalAttackMin;
    unsigned physicalAttackMax;
    unsigned magicalAttackMin;
    unsigned magicalAttackMax;
    unsigned criticalRate;
    unsigned defense;
    unsigned evasion;
    unsigned hitRate;
    unsigned short baseStats[5];
    unsigned short statPoints;
    unsigned short bonusStats[5];
    unsigned char equipmentSlots[10];
};

_Static_assert(sizeof(struct Comparison) == 80, "comparison record extent");

extern struct Comparison CompareXion;

/* ptitleval: same owner model as LoadTitleNameVal and DrawTitleName. */
typedef struct {
    unsigned char kind;
    unsigned char unknown_0001;
    unsigned short value;
    unsigned char fields[4];
} TitleValue;

typedef struct {
    TitleValue *data;
    void *allocation;
    unsigned int byteSize;
} TitleAllocation;

extern TitleAllocation ptitleval;
extern Item AliceItem[4];

#ifndef C2R_PORT
extern void *memset(void *, int, unsigned);
#endif
extern void SetBalance(void);
extern void SetPassiveStat(void);
extern void SetRecallStat(void);
extern void AddOptionVal(int, int, int *, int);
extern int GetMagicGiveCount(Item *);
extern int GetSkillLevel(int, int);
extern int GetTitlenameIndex(unsigned title);
extern int getTitleNameLevel(unsigned title);
extern int getFormalEquationVal(int level, int power, int base, int scale);
extern int getSetItemEff(int *, int *);
extern int StrengthenVal(int value, int level);
extern int getMaxHitPoint(int, int *);
extern int getMaxManaPoint(int, int *);
extern int getPhisicalMinAtt(int, unsigned char *, int *);
extern int getPhisicalMaxAtt(int, unsigned char *, int *);
extern int getMagicalMinAtt(int, unsigned char *, int *);
extern int getMagicalMaxAtt(int, unsigned char *, int *);
extern int getDefense(int, unsigned char *, int *);
extern int getEscape(int, int, unsigned char *, int *);
extern int getHitRate(int, int, int, unsigned char *, int *);
extern int getCriticalRate(int, int, int, unsigned char *, int *);

enum {
    OPTION_COUNT = 255,      /* option accumulators filled by AddOptionVal */
    EQUIP_SLOTS = 9,
    SKILL_GROUPS = 4,
    NO_EQUIPMENT = 0xff,
    DOUBLE_OPTIONS = 21      /* magic option kind that doubles the item's other options */
};

/* UpdateCharacterData 0x94894, 2652 bytes: recompute the player's (and the comparison
   character's) derived stats from buffs, Alice, title, passive skills, set bonus and equipment. */
void UpdateCharacterData(void)
{
    int playerOptions[OPTION_COUNT];
    int compareOptions[OPTION_COUNT];
    int value, setValue, level;
    int i, j, k, multiplier;
    int weaponKind, compareWeaponKind;

    SetBalance();
    memset(Xion.record.bonusStats, 0, sizeof(Xion.record.bonusStats));
    memset(CompareXion.bonusStats, 0, sizeof(CompareXion.bonusStats));
    memset(playerOptions, 0, sizeof(playerOptions));
    memset(compareOptions, 0, sizeof(compareOptions));

    for (i = 0; i < 6; i++) {
        if (Buff.records[i].remaining == 0) {
            break;
        }
        for (j = 0; j < 3; j++) {
            AddOptionVal(Buff.records[i].kinds[j], Buff.records[i].values[j], playerOptions, 1);
            AddOptionVal(Buff.records[i].kinds[j], Buff.records[i].values[j], compareOptions, 1);
        }
    }
    if (AliceItem[0].kind != 0) {
        AddOptionVal(AliceItem[0].stats.values[ITEM_STAT_PRIMARY], AliceItem[0].stats.values[ITEM_STAT_SECONDARY] * (alicebuffboost + 1), playerOptions, 1);
        AddOptionVal(AliceItem[0].stats.values[ITEM_STAT_PRIMARY], AliceItem[0].stats.values[ITEM_STAT_SECONDARY] * (alicebuffboost + 1), compareOptions, 1);
    }
    if (Xion.record.selectedTitle != 0) {
        /* One scratch word holds the title row here, the passive-skill
           option value below and the set-option kind (getSetItemEff's out-parameter): retail
           keeps all three in the same stack slot; separate locals give 2196 differing bytes. */
        level = getTitleNameLevel(Xion.record.selectedTitle);
        value = GetTitlenameIndex(Xion.record.selectedTitle) + level - 1;
        AddOptionVal(ptitleval.data[value].fields[2], ptitleval.data[value].fields[3], playerOptions, 1);
        AddOptionVal(ptitleval.data[value].fields[2], ptitleval.data[value].fields[3], compareOptions, 1);
    }
    for (i = 0; i < SKILL_GROUPS; i++) {
        for (j = 0; j < gSkillCount[i]; j++) {
            if (GetSkillLevel(i, j) != 0 && pSkill.groups[i][j].unk_1a[0] == 1) {
                for (k = 0; k < 3; k++) {
                    if (pSkill.groups[i][j].kinds[k] != 0) {
                        value = getFormalEquationVal(GetSkillLevel(i, j), pSkill.groups[i][j].equations[k], pSkill.groups[i][j].values[k], pSkill.groups[i][j].parameters[k]);
                        AddOptionVal(pSkill.groups[i][j].kinds[k], value, playerOptions, 1);
                        AddOptionVal(pSkill.groups[i][j].kinds[k], value, compareOptions, 1);
                    }
                }
            }
        }
    }
    if (getSetItemEff(&value, &setValue) != -1) {
        AddOptionVal(value, setValue, playerOptions, 1);
        AddOptionVal(value, setValue, compareOptions, 1);
    }

    for (i = 0; i < EQUIP_SLOTS; i++) {
        if (Xion.record.equipment[i] != NO_EQUIPMENT) {
            AddOptionVal(Xion.record.items[Xion.record.equipment[i]].stats.values[ITEM_STAT_BONUS_KIND], Xion.record.items[Xion.record.equipment[i]].stats.values[ITEM_STAT_BONUS_VALUE], playerOptions, 1);
            AddOptionVal(Xion.record.items[Xion.record.equipment[i]].prefix, Xion.record.items[Xion.record.equipment[i]].prefixValue, playerOptions, 1);
            switch (GetMagicGiveCount(&Xion.record.items[Xion.record.equipment[i]])) {
            case 0:
                Xion.record.items[Xion.record.equipment[i]].options[0] = 0;
            case 1:
                Xion.record.items[Xion.record.equipment[i]].options[1] = 0;
            case 2:
                Xion.record.items[Xion.record.equipment[i]].options[2] = 0;
            }
            multiplier = 1;
            if (Xion.record.items[Xion.record.equipment[i]].options[0] == DOUBLE_OPTIONS) {
                multiplier *= 2;
            }
            if (Xion.record.items[Xion.record.equipment[i]].options[1] == DOUBLE_OPTIONS) {
                multiplier *= 2;
            }
            if (Xion.record.items[Xion.record.equipment[i]].options[2] == DOUBLE_OPTIONS) {
                multiplier *= 2;
            }
            if (Xion.record.items[Xion.record.equipment[i]].options[0] != DOUBLE_OPTIONS) {
                AddOptionVal(Xion.record.items[Xion.record.equipment[i]].options[0], Xion.record.items[Xion.record.equipment[i]].values[0], playerOptions, multiplier);
            }
            if (Xion.record.items[Xion.record.equipment[i]].options[1] != DOUBLE_OPTIONS) {
                AddOptionVal(Xion.record.items[Xion.record.equipment[i]].options[1], Xion.record.items[Xion.record.equipment[i]].values[1], playerOptions, multiplier);
            }
            if (Xion.record.items[Xion.record.equipment[i]].options[2] != DOUBLE_OPTIONS) {
                AddOptionVal(Xion.record.items[Xion.record.equipment[i]].options[2], Xion.record.items[Xion.record.equipment[i]].values[2], playerOptions, multiplier);
            }
        }
        if (CompareXion.equipmentSlots[i] != NO_EQUIPMENT) {
            AddOptionVal(Xion.record.items[CompareXion.equipmentSlots[i]].stats.values[ITEM_STAT_BONUS_KIND], Xion.record.items[CompareXion.equipmentSlots[i]].stats.values[ITEM_STAT_BONUS_VALUE], compareOptions, 1);
            AddOptionVal(Xion.record.items[CompareXion.equipmentSlots[i]].prefix, Xion.record.items[CompareXion.equipmentSlots[i]].prefixValue, compareOptions, 1);
            multiplier = 1;
            if (Xion.record.items[CompareXion.equipmentSlots[i]].options[0] == DOUBLE_OPTIONS) {
                multiplier *= 2;
            }
            if (Xion.record.items[CompareXion.equipmentSlots[i]].options[1] == DOUBLE_OPTIONS) {
                multiplier *= 2;
            }
            if (Xion.record.items[CompareXion.equipmentSlots[i]].options[2] == DOUBLE_OPTIONS) {
                multiplier *= 2;
            }
            if (Xion.record.items[CompareXion.equipmentSlots[i]].options[0] != DOUBLE_OPTIONS) {
                AddOptionVal(Xion.record.items[CompareXion.equipmentSlots[i]].options[0], Xion.record.items[CompareXion.equipmentSlots[i]].values[0], compareOptions, multiplier);
            }
            if (Xion.record.items[CompareXion.equipmentSlots[i]].options[1] != DOUBLE_OPTIONS) {
                AddOptionVal(Xion.record.items[CompareXion.equipmentSlots[i]].options[1], Xion.record.items[CompareXion.equipmentSlots[i]].values[1], compareOptions, multiplier);
            }
            if (Xion.record.items[CompareXion.equipmentSlots[i]].options[2] != DOUBLE_OPTIONS) {
                AddOptionVal(Xion.record.items[CompareXion.equipmentSlots[i]].options[2], Xion.record.items[CompareXion.equipmentSlots[i]].values[2], compareOptions, multiplier);
            }
        }
    }

    /* Flat stat bonuses (options 0..4), then the percentage bonuses (options 30..34). */
    for (i = 0; i < 5; i++) {
        Xion.record.bonusStats[i] += playerOptions[i];
        Xion.record.bonusStats[i] = Xion.record.bonusStats[i] * (playerOptions[i + 30] + 100) / 100;
        CompareXion.bonusStats[i] += compareOptions[i];
        CompareXion.bonusStats[i] = CompareXion.bonusStats[i] * (compareOptions[i + 30] + 100) / 100;
    }

    /* Strengthened accessories in slots 0, 2 and 8. */
    for (i = 0; i < 3; i++) {
        unsigned char slots[3] = {0, 2, 8};

        if (Xion.record.equipment[slots[i]] != NO_EQUIPMENT) {
            if (Xion.record.items[Xion.record.equipment[slots[i]]].kind == 27) {
                Xion.record.bonusStats[1] += StrengthenVal(Xion.record.items[Xion.record.equipment[slots[i]]].stats.values[ITEM_STAT_PRIMARY], Xion.record.items[Xion.record.equipment[slots[i]]].strengthen);
            } else if (Xion.record.items[Xion.record.equipment[slots[i]]].kind == 28) {
                Xion.record.bonusStats[0] += StrengthenVal(Xion.record.items[Xion.record.equipment[slots[i]]].stats.values[ITEM_STAT_PRIMARY], Xion.record.items[Xion.record.equipment[slots[i]]].strengthen);
            } else if (Xion.record.items[Xion.record.equipment[slots[i]]].kind == 29) {
                Xion.record.bonusStats[2] += StrengthenVal(Xion.record.items[Xion.record.equipment[slots[i]]].stats.values[ITEM_STAT_PRIMARY], Xion.record.items[Xion.record.equipment[slots[i]]].strengthen);
            } else if (Xion.record.items[Xion.record.equipment[slots[i]]].kind == 30) {
                Xion.record.bonusStats[3] += StrengthenVal(Xion.record.items[Xion.record.equipment[slots[i]]].stats.values[ITEM_STAT_PRIMARY], Xion.record.items[Xion.record.equipment[slots[i]]].strengthen);
            } else if (Xion.record.items[Xion.record.equipment[slots[i]]].kind == 31) {
                playerOptions[6] += StrengthenVal(Xion.record.items[Xion.record.equipment[slots[i]]].stats.values[ITEM_STAT_PRIMARY], Xion.record.items[Xion.record.equipment[slots[i]]].strengthen);
            }
        }
        if (CompareXion.equipmentSlots[slots[i]] != NO_EQUIPMENT) {
            if (Xion.record.items[CompareXion.equipmentSlots[slots[i]]].kind == 27) {
                CompareXion.bonusStats[1] += StrengthenVal(Xion.record.items[CompareXion.equipmentSlots[slots[i]]].stats.values[ITEM_STAT_PRIMARY], Xion.record.items[CompareXion.equipmentSlots[slots[i]]].strengthen);
            } else if (Xion.record.items[CompareXion.equipmentSlots[slots[i]]].kind == 28) {
                CompareXion.bonusStats[0] += StrengthenVal(Xion.record.items[CompareXion.equipmentSlots[slots[i]]].stats.values[ITEM_STAT_PRIMARY], Xion.record.items[CompareXion.equipmentSlots[slots[i]]].strengthen);
            } else if (Xion.record.items[CompareXion.equipmentSlots[slots[i]]].kind == 29) {
                CompareXion.bonusStats[2] += StrengthenVal(Xion.record.items[CompareXion.equipmentSlots[slots[i]]].stats.values[ITEM_STAT_PRIMARY], Xion.record.items[CompareXion.equipmentSlots[slots[i]]].strengthen);
            } else if (Xion.record.items[CompareXion.equipmentSlots[slots[i]]].kind == 30) {
                CompareXion.bonusStats[3] += StrengthenVal(Xion.record.items[CompareXion.equipmentSlots[slots[i]]].stats.values[ITEM_STAT_PRIMARY], Xion.record.items[CompareXion.equipmentSlots[slots[i]]].strengthen);
            }
        }
    }

    /* Weapon-kind attack bonuses (options 153..164 add to 60 and 61), then options 165..169 add to 62. */
    weaponKind = Xion.record.items[Xion.record.equipment[3]].kind;
    compareWeaponKind = Xion.record.items[CompareXion.equipmentSlots[3]].kind;
    for (i = 153; i < 165; i++) {
        if (weaponKind == i - 152) {
            playerOptions[60] += playerOptions[i];
            playerOptions[61] += playerOptions[i];
        }
        if (compareWeaponKind == i - 152) {
            compareOptions[60] += compareOptions[i];
            compareOptions[61] += compareOptions[i];
        }
    }
    for (; i < 170; i++) {
        playerOptions[62] += playerOptions[i];
        compareOptions[62] += compareOptions[i];
    }

    gEntity.entities[0].maximumHealth = getMaxHitPoint(Xion.record.baseStats[3] + Xion.record.bonusStats[3], playerOptions);
    Xion.record.manaResource.maximum = getMaxManaPoint(Xion.record.baseStats[1] + Xion.record.bonusStats[1], playerOptions);
    if (Xion.record.manaResource.maximum < Xion.record.manaResource.current) {
        Xion.record.manaResource.current = Xion.record.manaResource.maximum;
    }
    if (gEntity.entities[0].maximumHealth < gEntity.entities[0].health) {
        gEntity.entities[0].health = gEntity.entities[0].maximumHealth;
    }
    gEntity.entities[0].minimumAttack = getPhisicalMinAtt(Xion.record.baseStats[0] + Xion.record.bonusStats[0], Xion.record.equipment, playerOptions);
    gEntity.entities[0].maximumAttack = getPhisicalMaxAtt(Xion.record.baseStats[0] + Xion.record.bonusStats[0], Xion.record.equipment, playerOptions);
    Xion.record.magicalAttackMin = getMagicalMinAtt(Xion.record.baseStats[1] + Xion.record.bonusStats[1], Xion.record.equipment, playerOptions);
    Xion.record.magicalAttackMax = getMagicalMaxAtt(Xion.record.baseStats[1] + Xion.record.bonusStats[1], Xion.record.equipment, playerOptions);
    gEntity.entities[0].defense = getDefense(Xion.record.baseStats[3] + Xion.record.bonusStats[3], Xion.record.equipment, playerOptions);
    Xion.record.evasion = getEscape(Xion.record.baseStats[2] + Xion.record.bonusStats[2], Xion.record.baseStats[4] + Xion.record.bonusStats[4], Xion.record.equipment, playerOptions);
    Xion.record.hitRate = getHitRate(Xion.record.baseStats[2] + Xion.record.bonusStats[2], Xion.record.baseStats[4] + Xion.record.bonusStats[4], Xion.record.baseStats[0] + Xion.record.bonusStats[0], Xion.record.equipment, playerOptions);
    Xion.record.criticalRate = getCriticalRate(Xion.record.baseStats[2] + Xion.record.bonusStats[2], Xion.record.baseStats[4] + Xion.record.bonusStats[4], Xion.record.baseStats[0] + Xion.record.bonusStats[0], Xion.record.equipment, playerOptions);
    SetPassiveStat();

    Xion.record.healthRegen += playerOptions[13];
    Xion.record.manaRegen += playerOptions[14];
    Xion.record.unk_876c += playerOptions[30];
    Xion.record.unk_876e += playerOptions[31];
    Xion.record.unk_8770 += playerOptions[32];
    Xion.record.unk_8772 += playerOptions[33];
    Xion.record.unk_8774 += playerOptions[50];
    Xion.record.unk_8776 += playerOptions[51];
    Xion.record.damageReductionPermille += playerOptions[53];
    Xion.record.simulationIntervalTenths += playerOptions[176];
    Xion.record.unk_881d[0] = playerOptions[190] + playerOptions[6];
    Xion.record.unk_881d[1] = playerOptions[75];
    Xion.record.guardRatePermille = playerOptions[7];
    Xion.record.learnedLevelBonus = playerOptions[20] > 5 ? 5 : playerOptions[20];
    Xion.record.skillCooldownReductionPermille = playerOptions[52] > 500 ? 500 : playerOptions[52];
    Xion.record.unk_881d[2] = playerOptions[72] > 200 ? 200 : playerOptions[72];
    Xion.record.unk_881d[3] = playerOptions[73] > 200 ? 200 : playerOptions[73];
    Xion.record.unk_881d[4] = playerOptions[74] > 200 ? 200 : playerOptions[74];
    Xion.record.unk_881d[5] = playerOptions[76] > 100 ? 100 : playerOptions[76];
    Xion.record.unk_880c[0] = playerOptions[65] > 50 ? 50 : playerOptions[65];
    Xion.record.unk_880f[0] = playerOptions[67] > 50 ? 50 : playerOptions[67];
    Xion.record.unk_880f[1] = playerOptions[68] > 50 ? 50 : playerOptions[68];
    Xion.record.unk_880f[2] = playerOptions[69] > 50 ? 50 : playerOptions[69];
    Xion.record.unk_880f[3] = playerOptions[70] > 50 ? 50 : playerOptions[70];
    Xion.record.unk_880f[4] = playerOptions[71] > 50 ? 50 : playerOptions[71];
    Xion.record.unk_880f[5] = playerOptions[173];
    Xion.record.unk_8816[0] = playerOptions[84];
    Xion.record.unk_8816[1] = playerOptions[82];
    Xion.record.unk_880c[1] = playerOptions[80];
    Xion.record.unk_880e = playerOptions[81];
    Xion.record.unk_8816[2] = playerOptions[190];
    Xion.record.unk_8816[3] = playerOptions[191];
    Xion.record.unk_8816[4] = playerOptions[192];
    gEntity.entities[0].hitCooldown = playerOptions[194];

    CompareXion.maxHealth = getMaxHitPoint(CompareXion.baseStats[3] + CompareXion.bonusStats[3], compareOptions);
    CompareXion.maxMana = getMaxManaPoint(CompareXion.baseStats[1] + CompareXion.bonusStats[1], compareOptions);
    if (CompareXion.maxMana < CompareXion.mana) {
        CompareXion.mana = CompareXion.maxMana;
    }
    if (CompareXion.maxHealth < CompareXion.health) {
        CompareXion.maxHealth = CompareXion.health;   /* shipped: raises the maximum instead of clamping */
    }
    CompareXion.physicalAttackMin = getPhisicalMinAtt(CompareXion.baseStats[0] + CompareXion.bonusStats[0], CompareXion.equipmentSlots, compareOptions);
    CompareXion.physicalAttackMax = getPhisicalMaxAtt(CompareXion.baseStats[0] + CompareXion.bonusStats[0], CompareXion.equipmentSlots, compareOptions);
    CompareXion.magicalAttackMin = getMagicalMinAtt(CompareXion.baseStats[1] + CompareXion.bonusStats[1], CompareXion.equipmentSlots, compareOptions);
    CompareXion.magicalAttackMax = getMagicalMaxAtt(CompareXion.baseStats[1] + CompareXion.bonusStats[1], CompareXion.equipmentSlots, compareOptions);
    CompareXion.defense = getDefense(CompareXion.baseStats[3] + CompareXion.bonusStats[3], CompareXion.equipmentSlots, compareOptions);
    CompareXion.evasion = getEscape(CompareXion.baseStats[2] + CompareXion.bonusStats[2], CompareXion.baseStats[4] + CompareXion.bonusStats[4], CompareXion.equipmentSlots, compareOptions);
    CompareXion.hitRate = getHitRate(CompareXion.baseStats[2] + CompareXion.bonusStats[2], CompareXion.baseStats[4] + CompareXion.bonusStats[4], CompareXion.baseStats[0] + CompareXion.bonusStats[0], CompareXion.equipmentSlots, compareOptions);
    CompareXion.criticalRate = getCriticalRate(CompareXion.baseStats[2] + CompareXion.bonusStats[2], CompareXion.baseStats[4] + CompareXion.bonusStats[4], CompareXion.baseStats[0] + CompareXion.bonusStats[0], CompareXion.equipmentSlots, compareOptions);
    SetRecallStat();
}
