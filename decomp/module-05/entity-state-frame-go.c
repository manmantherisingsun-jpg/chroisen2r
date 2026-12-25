#include "../include/event.h"
#include "../include/enemy-town.h"
#include "../include/entity.h"
#include "../include/entity-motion.h"
#include "../include/item.h"
#include "../include/resource.h"
/* Local copy of include/player.h with signed unk_8770/unk_8772. */
#define MATCHING_PLAYER_H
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
    short unk_8770;
    short unk_8772;
    unsigned short unk_8774;
    unsigned short unk_8776;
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

extern unsigned char LastRunSkill[3];

extern int GetAIState(int slot);
extern void SetAIState(int slot, int state);
extern int GetAISubState(int slot);
extern void SetAISubState(int slot, int state, int unk_2, int unk_3);
extern int WINE_RAND(int limit);
extern void CreateParticle(int kind, int x, int y, int z, int vx, int vy, int vz, int unk_7, int image, int unk_9,
                           int unk_10);
extern void CreateParticle2(int kind, int x, int y, int z, int vx, int vy, int vz, int unk_7, int image, int unk_9,
                            int unk_10, int value);
extern int GetMotionState(int entity);
extern int GetStanceChangeSkillIndex(int entity, int motion, int facing);
extern void SetEntityMotionFrame(int frame, int slot);
extern int GetMenuStateVal(int depth);
extern int GetNextControlStack(int slot);

/* The player's skill-chain reset; retail inlines it (no symbol). */
static void ResetLastRunSkill(void)
{
    LastRunSkill[0] = 255;
    LastRunSkill[1] = 255;
    LastRunSkill[2] = 255;
    DESet.record.motions[0] = -1;
    DESet.record.motions[1] = -1;
    DESet.record.motions[2] = -1;
    DESet.record.motions[3] = -1;
}

/* EntityStateFrameGo 0x36864, 1900 bytes */
void EntityStateFrameGo(int index)
{
    Entity *entity = &gEntity.entities[index];
    unsigned char kind = entity->partKind;
    int state;
    int i;
    int velocityX;
    int velocityY;
    EntityKindDataRecord *data;

    /* The delay counter is read through gEntity and written through entity, as retail's
       schedule shows. */
    if (gEntity.entities[index].frameAttributes[5] > 1) {
        entity->frameAttributes[5] = gEntity.entities[index].frameAttributes[5] - 1;
        return;
    }
    if (gEntity.entities[index].frameAttributes[5] == 1)
        entity->frameAttributes[5] = 0;
    gEntity.entities[index].actionFrame++;
    if (GetAIState(index) == 50)
        return;
    gEntity.entities[index].motionFrame++;
    if (gEntity.entities[index].aiSubState == 20 && --gEntity.entities[index].aiSubFrame < 0)
        SetAISubState(index, 0, 0, 0);
    state = GetAIState(index);
    if (state == 3 && index != 0) {
        if (gEntity.entities[index].motionFrame < 19)
            return;
        if (Xion.record.unk_8770 != 0)
            CreateParticle2(6, gEntity.entities[index].xy[0] + WINE_RAND(30) - 15, gEntity.entities[index].xy[1] - WINE_RAND(15), 0,
                            WINE_RAND(10) - 5, WINE_RAND(10) - 5, -10, 1, 453, 3, 0,
                            (Xion.record.unk_8770 * gEntity.entities[index].maximumHealth + 999) / 1000);
        if (Xion.record.unk_8772 != 0)
            CreateParticle2(7, gEntity.entities[index].xy[0] + WINE_RAND(30) - 15, gEntity.entities[index].xy[1] - WINE_RAND(15), 0,
                            WINE_RAND(10) - 5, WINE_RAND(10) - 5, -10, 1, 453, 3, 1,
                            (Xion.record.unk_8772 * gEntity.entities[index].maximumHealth + 999) / 1000);
        for (i = 0; i < 20; i++)
            CreateParticle(2, gEntity.entities[index].xy[0] + WINE_RAND(30) - 15, gEntity.entities[index].xy[1] - WINE_RAND(15), 0,
                           WINE_RAND(10) - 5, WINE_RAND(10) - 5, -10, 1, WINE_RAND(2) + 491, 5, 0);
        SetAIState(index, 50);
        return;
    }
    if (GetAIState(index) == 35 && index != 0) {
        if (gEntity.entities[index].actionFrame < 4)
            return;
        velocityX = gEntity.entities[index].velocity[0];
        velocityY = gEntity.entities[index].velocity[1];
        if (Xion.record.unk_8770 != 0)
            CreateParticle2(6, gEntity.entities[index].xy[0] + WINE_RAND(30) - 15,
                            gEntity.entities[index].xy[1] - WINE_RAND(15) + gEntity.entities[index].seed / -10000, 0,
                            WINE_RAND(10) - 5, WINE_RAND(10) - 5, -10, 1, 453, 3, 0,
                            (Xion.record.unk_8770 * gEntity.entities[index].maximumHealth + 999) / 1000);
        if (Xion.record.unk_8772 != 0)
            CreateParticle2(7, gEntity.entities[index].xy[0] + WINE_RAND(30) - 15,
                            gEntity.entities[index].xy[1] - WINE_RAND(15) + gEntity.entities[index].seed / -10000, 0,
                            WINE_RAND(10) - 5, WINE_RAND(10) - 5, -10, 1, 453, 3, 1,
                            (Xion.record.unk_8772 * gEntity.entities[index].maximumHealth + 999) / 1000);
        for (i = 0; i < 20; i++)
            CreateParticle(2, gEntity.entities[index].xy[0] + WINE_RAND(30) - 15,
                           gEntity.entities[index].xy[1] - WINE_RAND(15) + gEntity.entities[index].seed / -10000, 0,
                           WINE_RAND(10) - 5 + velocityX, WINE_RAND(10) - 5 + velocityY, -10, 1, WINE_RAND(2) + 491,
                           5, 0);
        SetAIState(index, 50);
        return;
    }
    if (gEntity.entities[index].aiSubState == 13) {
        if (gEntity.entities[index].aiSubFrame < 5) {
            gEntity.entities[index].motionFrame--;
            gEntity.entities[index].actionFrame--;
            gEntity.entities[index].aiSubFrame++;
            return;
        }
        SetAIState(index, 0);
        SetAISubState(index, 0, 0, 0);
        return;
    }
    if (GetAIState(index) == 57 || GetAISubState(index) == 14) {
        gEntity.entities[index].motionFrame--;
        gEntity.entities[index].actionFrame--;
        return;
    }
    if (GetAISubState(index) == 2 || GetAISubState(index) == 6) {
        gEntity.entities[index].motionFrame--;
        gEntity.entities[index].actionFrame--;
        gEntity.entities[index].aiSubFrame--;
        return;
    }
    data = &gEntityKindData[kind];
    if (gEntity.entities[index].motionFrame <
        data->sets[GetStanceChangeSkillIndex(index, GetMotionState(index), entity->facing)].count)
        return;
    if (GetAISubState(index) == 16 && gEntity.entities[index].aiSubValue != 0) {
        SetEntityMotionFrame(0, index);
        return;
    }
    if (GetAIState(index) == 4) {
        SetEntityMotionFrame(0, index);
    } else if (GetMenuStateVal(0) == 7 && gEnemyTown.wave == 255) {
        if (DESet.record.motionRepeats[index] == 0 && DESet.record.hidden[index] != 1) {
            SetAIState(index, DESet.record.nextAI[index]);
            DESet.record.motionRepeats[index]--;
        } else if (DESet.record.motionRepeats[index] != 255 && DESet.record.hidden[index] != 1)
            DESet.record.motionRepeats[index]--;
        SetEntityMotionFrame(0, index);
    } else if (GetAIState(index) == 2 && index == 0) {
        if (gEntity.entities[0].actionFrame == 5) {
            SetEntityMotionFrame(0, 0);
            SetAIState(0, GetNextControlStack(0));
        } else
            SetEntityMotionFrame(
                data->sets[GetStanceChangeSkillIndex(0, GetMotionState(0), entity->facing)].count - 1, 0);
    } else {
        if (GetMotionState(index) % 40 != 0 && GetMotionState(index) % 40 != 1 && GetAIState(index) != 58 &&
            GetAIState(index) != 59 && GetAIState(index) != 60 && GetAIState(index) != 61 &&
            GetAIState(index) != 3 && GetAIState(index) != 35 && GetAIState(index) != 50)
            SetAIState(index, GetNextControlStack(index));
        SetEntityMotionFrame(0, index);
    }
    if (index == 0)
        ResetLastRunSkill();
}
