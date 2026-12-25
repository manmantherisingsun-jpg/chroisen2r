#include "../include/primitive.h"
#include "../include/item.h"
#include "../include/resource.h"
#include "../include/entity.h"
#include "../include/event.h"
#include "../include/enemy-town.h"
#include "../include/map.h"
#include "../include/geometry.h"
#include "../include/options.h"
#include "../include/menu-state.h"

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
    unsigned short unk_8760[2];         /* camera target x, y (map pixels) */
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
    signed char unk_878a[3];            /* [0], [1] screen offset x, y; [2] its frames left */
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
    signed char unk_8838[3];            /* [0], [1] shake offset x, y; [2] shake state */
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

extern int GetMenuStateVal(int);
extern int GetScreenSizeX(void), GetScreenSizeY(void), GetHScreenSizeX(void), GetHScreenSizeY(void);
extern int WINE_RAND(int);

/* The pair of coordinates the scroll position is derived from. */
typedef struct CameraRef {
    unsigned short *x;
    unsigned short *y;
} CameraRef;

/* Leave the player's camera in place unless this is an enemy-town wave intro;
   then use the caller's wave-intro pair. Shipped quirk: nothing fills that
   pair, so the scroll is derived from whatever the stack holds; retail's first
   writes to it are the clamps at 0x3227e and 0x32294, and the second menu-state
   read has no effect. */
static void SelectCamera(CameraRef *camera, unsigned short *introCamera)
{
    if (gEnemyTown.wave == 0 || gEnemyTown.transitionTimer > 29 || GetMenuStateVal(0) != 2)
        return;
    if (gEnemyTown.transitionTimer < 10)
        GetMenuStateVal(0);
    camera->x = &introCamera[0];
    camera->y = &introCamera[1];
}

/* DecideRelPos 0x32144, 1168 bytes: move the camera toward its target and
   derive the map scroll (RelPos), with the screen shake and recoil. */
void DecideRelPos(void)
{
    CameraRef camera = { &Xion.record.x, &Xion.record.y };
    unsigned short introCamera[2];
    int offset;

#ifdef C2R_PORT
    /* Port only: retail never writes introCamera before SelectCamera may point the camera at it, so during an
       enemy-town wave intro the scroll comes from leftover ARM stack. A host stack holds other leftovers on i386
       and x86_64 (30-tick camera jumps that differ by arch), so the port keeps the player's camera. */
    introCamera[0] = Xion.record.x;
    introCamera[1] = Xion.record.y;
#endif

    if (DecideRelPosDelay > 0) {
        DecideRelPosDelay--;
        return;
    }
    switch (gEntity.entities[0].facing) {
    case 0:
        Xion.record.unk_8760[0] = gEntity.entities[0].xy[0];
        offset = gEntity.entities[0].xy[1] - 30;
        if (offset < 0)
            offset = 0;
        Xion.record.unk_8760[1] = offset;
        break;
    case 1:
        Xion.record.unk_8760[0] = gEntity.entities[0].xy[0] + 30;
        Xion.record.unk_8760[1] = gEntity.entities[0].xy[1];
        break;
    case 2:
        Xion.record.unk_8760[0] = gEntity.entities[0].xy[0];
        Xion.record.unk_8760[1] = gEntity.entities[0].xy[1] + 30;
        break;
    case 3:
        offset = gEntity.entities[0].xy[0] - 30;
        if (offset < 0)
            offset = 0;
        Xion.record.unk_8760[0] = offset;
        Xion.record.unk_8760[1] = gEntity.entities[0].xy[1];
        break;
    }
    if (DESet.record.sightFix != DESet.record.sightMark || DESet.record.sightMark == 255) {
        Xion.record.unk_8760[0] = DESet.record.cameraX;
        Xion.record.unk_8760[1] = DESet.record.cameraY;
    } else if (GetMenuStateVal(0) == 7) {
        DESet.record.cameraX = gEntity.entities[DESet.record.sightMark].xy[0];
        DESet.record.cameraY = gEntity.entities[DESet.record.sightMark].xy[1];
        Xion.record.unk_8760[0] = DESet.record.cameraX;
        Xion.record.unk_8760[1] = DESet.record.cameraY;
    }
    if (Xion.record.unk_8760[0] != Xion.record.x)
        Xion.record.x = (Xion.record.unk_8760[0] + Xion.record.x) / 2;
    if (Xion.record.unk_8760[1] != Xion.record.y)
        Xion.record.y = (Xion.record.unk_8760[1] + Xion.record.y) / 2;
    SelectCamera(&camera, introCamera);
    if (*camera.x > cumap.width * 20)
        *camera.x = cumap.width * 20 - 1;
    if (*camera.y > cumap.height * 20)
        *camera.y = cumap.height * 20 - 1;
    if (cumap.width * 20 <= GetScreenSizeX())
        RelPos.values[0] = (cumap.width * 20 - GetScreenSizeX()) / 2;
    else if (*camera.x <= GetHScreenSizeX())
        RelPos.values[0] = 0;
    else if (*camera.x >= cumap.width * 20 - GetHScreenSizeX())
        RelPos.values[0] = (unsigned short)(cumap.width * 20 - 1 - GetScreenSizeX());
    else
        RelPos.values[0] = (unsigned short)(*camera.x - GetHScreenSizeX());
    if (cumap.height * 20 <= GetScreenSizeY())
        RelPos.values[1] = (cumap.height * 20 - GetScreenSizeY()) / 2;
    else if (*camera.y <= GetHScreenSizeY())
        RelPos.values[1] = 0;
    else if (*camera.y >= cumap.height * 20 - GetHScreenSizeY())
        RelPos.values[1] = (unsigned short)(cumap.height * 20 - 1 - GetScreenSizeY());
    else
        RelPos.values[1] = (unsigned short)(*camera.y - GetHScreenSizeY());
    if (Xion.record.unk_8838[2] == 1) {
        if (RelPos.values[0] == 0)
            Xion.record.unk_8838[0] = WINE_RAND(MyOption.record.shakeScale * 2 * Xion.record.unk_882a);
        else if (RelPos.values[0] == cumap.width * 20 - GetScreenSizeX() - 1)
            Xion.record.unk_8838[0] = -WINE_RAND(MyOption.record.shakeScale * 2 * Xion.record.unk_882a);
        else
            Xion.record.unk_8838[0] = WINE_RAND(MyOption.record.shakeScale * 4) - MyOption.record.shakeScale * Xion.record.unk_882a * 2;
        if (RelPos.values[1] == 0)
            Xion.record.unk_8838[1] = WINE_RAND(MyOption.record.shakeScale * 2 * Xion.record.unk_882a);
        else if (RelPos.values[1] == cumap.height * 20 - GetScreenSizeY() - 1)
            Xion.record.unk_8838[1] = -WINE_RAND(MyOption.record.shakeScale * 2 * Xion.record.unk_882a);
        else
            Xion.record.unk_8838[1] = WINE_RAND(MyOption.record.shakeScale * 4) - MyOption.record.shakeScale * Xion.record.unk_882a * 2;
        RelPos.values[0] += Xion.record.unk_8838[0] + Xion.record.unk_878a[0];
        RelPos.values[1] += Xion.record.unk_8838[1] + Xion.record.unk_878a[1];
        Xion.record.unk_8838[2] = 2;
    } else if (Xion.record.unk_8838[2] == 2) {
        Xion.record.unk_8838[0] /= 2;
        Xion.record.unk_8838[1] /= 2;
        RelPos.values[0] += Xion.record.unk_8838[0] + Xion.record.unk_878a[0];
        RelPos.values[1] += Xion.record.unk_8838[1] + Xion.record.unk_878a[1];
        if (Xion.record.unk_8838[0] == 0 && Xion.record.unk_8838[1] == 0)
            Xion.record.unk_8838[2] = 0;
    } else {
        RelPos.values[0] += Xion.record.unk_878a[0];
        RelPos.values[1] += Xion.record.unk_878a[1];
    }
    if ((GetMenuStateVal(0) == 2 || GetMenuStateVal(0) == 11) && Xion.record.unk_878a[2] > 0) {
        /* Recoil decay: step each offset one toward zero, then flip its sign. */
        Xion.record.unk_878a[0] -= Xion.record.unk_878a[0] > 0 ? 1 : Xion.record.unk_878a[0] < 0 ? -1 : 0;
        Xion.record.unk_878a[1] -= Xion.record.unk_878a[1] > 0 ? 1 : Xion.record.unk_878a[1] < 0 ? -1 : 0;
        Xion.record.unk_878a[0] = -Xion.record.unk_878a[0];
        Xion.record.unk_878a[1] = -Xion.record.unk_878a[1];
        Xion.record.unk_878a[2]--;
    }
}
