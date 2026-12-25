#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/wine-drawing.h"
/* Retail block 0xa2abc ends with
   SetAttack's rate table at +60, after GetStanceChangeSkillIndex's skills at +44. */
/* SetRecallTraceSet (0x34160), DrawEntityInfo (0x34de8) and GetStanceChangeSkillIndex
   (0x3553c) from one file, in retail address order. Retail block 0xa2abc: recall offsets at +0 (8 B),
   DrawEntityInfo's bob table at +8 (9 ints), the stance skill table at +44. DrawEntityInfo is the
   registered raw body with its nine stores (one read from an absolute address) replaced by the real
   initializer. */
#include "../include/map.h"
#include "../include/entity.h"
/* SetRecallTraceSet (0x34160), called when placing recalled entities. */
static const signed char recallOffsets[8] = {0, -30, 0, 30, 30, 0, -30, 0};



extern int WINE_RAND(int), IsMovable(void *, int, int);
int SetRecallTraceSet(int unused, int *outX, int *outY) {
    Entity *entity = gEntity.entities;
    unsigned direction = entity->facing;
    int offsetX, offsetY;
    int radius;
    (void)unused;
    if (direction < 4) {
        offsetX = recallOffsets[direction];
        offsetY = recallOffsets[direction + 4];
    } else {
        offsetX = 0;
        offsetY = 0;
    }
    for (radius = 10; radius != 510; radius += 5) {
        int attempt = 10;
        do {
            int x = entity->x;
            int y;
            x = x + offsetX + WINE_RAND(radius) - radius / 2;
            y = entity->y;
            y = y + offsetY + WINE_RAND(radius) - radius / 2;
            if (IsMovable(&cumap, x, y) == 1) {
                *outX = x;
                *outY = y;
                return 1;
            }
            attempt--;
        } while (attempt != 0);
    }
    return 0;
}

#include "../include/menu-state.h"

typedef struct EventState {
    int screenHeight;
    /* PROPOSED: unsigned (RunEvent and RunScript zero-extend these). */
    unsigned short actorPositions[25][2];
    short textX;
    unsigned short dialogHeight;
    unsigned short fillColor;
    short cameraX;
    short cameraY;
    /* PROPOSED: unk_72[12] holds six halfwords (invented names). */
    short cameraTargetX;
    short cameraTargetY;
    unsigned short highlightArea[4]; /* x, y, width, height */
    short fadePositions[2][2];
    short shapeOverride;
    unsigned short fadeColor;
    short motions[4];
    /* PROPOSED: retail indexes balloonText as a direct member at 0x150, which
       leaves room for three 50-byte choice labels. */
    char speakerName[40];
    char choiceLabels[3][50];
    char balloonText[25][24];
    Byte balloonTicks[25];
    Byte emotions[25];
    Byte emotionTicks[25];
    Byte hidden[25];
    Byte fadePhase[25];
    Byte zPosition[25];
    Byte moveTicks[25];
    Byte motionRepeats[25];
    Byte nextAI[25];
    union {
        Byte choiceTargets[8];
        struct {
            Byte unk_489[3];
            Byte emptySpeaker;
            Byte hideUI;
            Byte fillArgument3;
            Byte fillState;
            Byte viewShortcut;
        };
    };
    Byte fadeFirst;
    Byte fadeSecond;
    Byte fadeTicks;
    Byte fadeStep;
    Byte fadeArgument2;
    Byte alignment;
    Byte method;
    Byte choiceCount;
    Byte skipStop;
    Byte noDamage;
    Byte unk_49b;
    Byte portraitId;
    Byte portraitMode;
    Byte sightMark;
    Byte sightFix;
    Byte sightTicks;
    Byte noWeapon;
    Byte wait;
    Byte dialogueContinue;
    union {
        Byte locks[4];
        struct {
            Byte unk_4a4;
            Byte blockMapExit;
            Byte blockNpcTalk;
            Byte unk_4a7;
        };
    };
    Byte nonSkip;
    Byte highlightTicks;
    Byte mainMenu;
    Byte npcMenu;
    Byte unk_4ac;
    Byte unk_4ad;
    Byte face;
    Byte previousFace;
    Byte artworkId[2];
    Byte artworkMode[2];
    Byte artworkFrame[2];
    char fadeText[2][100];
    Byte fadeTextTicks[2];
    Byte textBudget;
    Byte textFastForward;
    Byte scrollStride;
    Byte scrollSlow;
    Byte unk_584;
    Byte choiceCursor;
    Byte unk_586[2];
} EventState;

typedef union EventStorage {
    EventState record;
    Byte bytes[1416];
    unsigned short halves[708];
    short signedHalves[708];
} EventStorage;

_Static_assert(sizeof(EventState) == 1416, "event record allocation");
_Static_assert(sizeof(EventStorage) == 1416, "event storage allocation");
_Static_assert(__builtin_offsetof(EventState, actorPositions) == 4, "event actor positions");
_Static_assert(__builtin_offsetof(EventState, cameraTargetX) == 0x72, "event camera target");
_Static_assert(__builtin_offsetof(EventState, highlightArea) == 0x76, "event highlight area");
_Static_assert(__builtin_offsetof(EventState, fadePositions) == 0x7e, "event fade text positions");
_Static_assert(__builtin_offsetof(EventState, motions) == 0x8a, "event stance motions");
_Static_assert(__builtin_offsetof(EventState, speakerName) == 0x92, "event speaker name");
_Static_assert(__builtin_offsetof(EventState, choiceLabels) == 0xba, "event choice labels");
_Static_assert(__builtin_offsetof(EventState, balloonText) == 0x150, "actor balloon text");
_Static_assert(__builtin_offsetof(EventState, balloonTicks) == 0x3a8, "actor balloon timers");
_Static_assert(__builtin_offsetof(EventState, choiceTargets) == 0x489, "event choice targets");

extern EventStorage DESet;

#include "../include/geometry.h"
#include "../include/image.h"

extern int frame;                       /* global frame counter */
extern int m_scale;
extern unsigned char Ani8[8];           /* 8-step pulse */
extern unsigned short Blend[10][512];
extern int GetAIState(int), GetAISubState(int), GetAISubStateFrame(int), GetMenuStateVal(int);
extern int DrawEntityName(int);
extern void DrawEmoticon(int, int, unsigned, int), DrawBalloon(int, int, char *, int, int);
extern void DrawEffectSet(int image, int frame, signed char op, int x, int y, int absolute);




#define NO_TYPE 255             /* entity type of an NPC without a role */
#define MENU_FIELD 2            /* GetMenuStateVal(0) while walking the field */

/* DrawEntityInfo 0x34de8, 1048 bytes: the overlays above one entity: its name, emoticon, the bobbing quest
   markers of an NPC, its speech balloon and emotion, and the sub-state effect. */
void DrawEntityInfo(int index)
{
    int bob[9] = {-3, -2, 0, 2, 3, 2, 0, -2, -3};   /* marker height by frame % 9 */
    Entity *entity;
    int nameHeight;

    if (GetAIState(index) == 50) return;
    entity = &gEntity.entities[index];
    if (entity->nameAlpha == 0 || GetMenuStateVal(0) != MENU_FIELD || GetAIState(index) == 3 || GetAIState(index) == 35 ||
        GetAIState(index) == 50) {
        nameHeight = 0;
    }
    else {
        DrawEntityName(index);
        nameHeight = 24;
    }
    if (entity->emoteTimer != 0) {
        DrawEmoticon(entity->x - RelPos.values[0] - 7, entity->y - RelPos.values[1] - entity->height - 25, 7,
                     entity->emoteTimer);
        entity->emoteTimer--;
    }
    if (entity->questComplete != 0 && entity->type == NO_TYPE && GetMenuStateVal(0) == MENU_FIELD) {
        WINE_DrawImageEffect(&I_Default[10], entity->x - RelPos.values[0] - 7,
                             entity->y - RelPos.values[1] - 64 - bob[frame % 9] - nameHeight, I_Default[10].width,
                             I_Default[10].height, 0, 0, 0, Blend[3], Ani8[frame & 7], 0, 0xf81f, getOffScreen());
        WINE_DrawImageFaster(&I_Default[9], entity->x - RelPos.values[0] - 3,
                             entity->y - RelPos.values[1] - 60 - bob[(frame + 1) % 9] - nameHeight, I_Default[9].width,
                             I_Default[9].height, 0, 0, 0, ClearVal, getOffScreen());
    }
    else if (entity->subQuestCount != 0 && entity->type == NO_TYPE && GetMenuStateVal(0) == MENU_FIELD) {
        WINE_DrawImageEffect(&I_Default[8], entity->x - RelPos.values[0] - 10,
                             entity->y - RelPos.values[1] - 66 - bob[frame % 9] - nameHeight, I_Default[8].width,
                             I_Default[8].height, 0, 0, 0, Blend[3], Ani8[frame & 7], 0, 0xf81f, getOffScreen());
        WINE_DrawImageFaster(&I_Default[7], entity->x - RelPos.values[0] - 6,
                             entity->y - RelPos.values[1] - 62 - bob[(frame + 1) % 9] - nameHeight, I_Default[7].width,
                             I_Default[7].height, 0, 0, 0, ClearVal, getOffScreen());
    }
    if (DESet.record.balloonTicks[index] != 0) {
        DrawBalloon(entity->x + m_scale * -10, entity->y - entity->height + m_scale * -5,
                    DESet.record.balloonText[index], 0, 8);
    }
    if (DESet.record.emotionTicks[index] != 0) {
        DrawEmoticon(entity->x - RelPos.values[0] - 10, entity->y - RelPos.values[1] - entity->height - 17,
                     DESet.record.emotions[index], DESet.record.emotionTicks[index]);
    }
    if (GetAISubState(index) == 1) {
        DrawEffectSet(79, GetAISubStateFrame(index), 0, entity->x, entity->y - entity->height, 0);
    }
}

#include "../include/entity.h"
#include "../include/player.h"





#ifndef C2R_PORT
extern void * memcpy(void *, const void *, unsigned);
#endif
/* GetStanceChangeSkillIndex 0x3553c, 140 bytes */
unsigned GetStanceChangeSkillIndex(int a, int b, int c) {
    int copied[36] = {
        20, 21, 22, 23, 24, 25, 26, 27, 48, 49, 50, 51, 60, 61, 62, 63, 0, 1, 2, 3, 248, 249, 250, 251, 252, 253, 254, 255,
        256, 257, 258, 259, 0, 1, 2, 3
    };
    unsigned u;
    Entity *entity;
    if (a == 0) {
        if (DESet.record.motions[0] != -1) return DESet.record.motions[c];
        if (Xion.record.stanceEnabled > 0) {
            u = (b * 4 + c);
            if (u < 36) return copied[u];
        }
    }
    entity = &gEntity.entities[a];
    return entity->skills[b * 4 + c];
}

#include "../include/primitive.h"
#include "../include/audio-state.h"
#include "../include/enemy-town.h"
#include "../include/entity.h"
#include "../include/player.h"
#include "../include/file.h"

/* Allocation handle filled by LoadBossAIPattern: 165 bytes per pattern kind, three 55-byte rows. */
extern FileAllocation patterndata;

enum {
    ENTITY_GROUP_ENEMY = 2,
    AI_STATE_DOWN = 3,       /* AI states that cannot be hit (invented readings) */
    AI_STATE_GUARD = 4,
    AI_STATE_HIDDEN = 35,
    AI_STATE_DEAD = 50,
    AI_STATE_GRABBED = 57,
    ENTITY_TYPE_BOSS = 13,
    CRITICAL_FRAMES = 8,     /* Xion.unk_882a: frames of the critical flash DrawCriticalNew counts down */
    EFFECT_CRITICAL = 303
};

extern int GetEntityKindGroup(int);
extern int GetAIState(int);
extern int SetAIState(int, int);
extern void SetAISubState(int, int, int, int);
extern void SetEntityMotionFrame(int, int);
extern void SetAttackEnemy(int, int);
extern void SetAttackEnemyToEnemy(int, int, int);
extern void SetAttackedEffect(int x, int y, int kind);
extern void SetAniDigit(int number, int x, int y, int kind, int flag);
extern void SetSound(int);
extern int getRelDirect(int, int, int, int);
extern void GetDirecVal(unsigned, int, int *, int *);
extern int GetEffectSetCount(int);
extern int CallEffectSet(int, int, int, int, int);
extern void CreateParticle(int, int, int, int, int, int, int, int, int, int, int);
extern void CreateParticle2(int, int, int, int, int, int, int, int, int, int, int, int);
extern int WINE_RAND(int);

/* silent (invented reading): set by callers that apply the hit without sound, digits or blood. */
int SetAttack(int attacker, int target, int damage, int silent)
{
    int x;
    int y;
    int z;
    int extra;
    int chance;
    int critical;
    int direction;
    int total;
    int remaining;
    int amount;
    int splashes;
    int drops;
    int i;
    Entity *attackerEntity = &gEntity.entities[attacker];
    Entity *targetEntity = &gEntity.entities[target];

    if (GetEntityKindGroup(attacker) == ENTITY_GROUP_ENEMY) {
        if (target == 0)
            SetAttackEnemy(attacker, attackerEntity->maximumAttack);
        else
            SetAttackEnemyToEnemy(attacker, target, attackerEntity->maximumAttack);
        return 1;
    }
    if (GetAIState(target) == AI_STATE_DEAD || GetAIState(target) == AI_STATE_DOWN
        || GetAIState(target) == AI_STATE_HIDDEN)
        return 0;
    damage = damage - targetEntity->signedUnk2c * (1000 - (short)Xion.record.enemyDefenseReductionPermille) / 1000;
    targetEntity->nameAlpha = 5;
    x = targetEntity->x - 12 + WINE_RAND(25);
    y = targetEntity->y - WINE_RAND(50);
    z = targetEntity->seed / 10000;
    extra = WINE_RAND(5);
    chance = (attackerEntity->level - targetEntity->level) * 70 + (int)Xion.record.hitRate;
    chance = chance < 100 ? 100 : chance;
    if (targetEntity->level > attackerEntity->level && attacker == 0)
        chance = chance * (Xion.record.unk_8816[4] + 100) / 100;
    if (WINE_RAND(1000) > chance) {
        if (silent == 0) {
            SetAniDigit(damage, targetEntity->x,
                        targetEntity->y - targetEntity->height - 20, 0, 7);
            return 0;
        }
    } else if (silent == 0) {
        if (CurrentSound >= 101 && CurrentSound <= 104)
            SetSound(CurrentSound + 50);
        else
            SetSound(155);
    }
    if (damage < 1)
        damage = WINE_RAND(2);
    if (attackerEntity->aggroTimer < 10000)
        attackerEntity->aggroTimer += 100;
    critical = 0;
    if (WINE_RAND(1000) < (int)Xion.record.criticalRate) {
        damage = damage + damage * (Xion.record.unk_880c[1] + 100) / 100;
        critical = CRITICAL_FRAMES;
    }
    if (silent == 0) {
        direction = getRelDirect(attackerEntity->x, attackerEntity->y,
                                 targetEntity->x, targetEntity->y);
        splashes = 0;
        if ((short)Xion.record.healthLeechPermille != 0) {
            total = ((short)Xion.record.healthLeechPermille * damage + 999) / 1000;
            remaining = total;
            do {
                amount = WINE_RAND(remaining / ((short)Xion.record.healthLeechPermille < 200 ? ((short)Xion.record.healthLeechPermille / 20 + 1) * 2 : 20))
                         + total / ((short)Xion.record.healthLeechPermille < 200 ? (short)Xion.record.healthLeechPermille / 20 + 1 : 10) + 1;
                if (amount > remaining)
                    amount = remaining;
                remaining -= amount;
                splashes++;
                switch (direction) {
                case 0:
                    CreateParticle2(4, x + WINE_RAND(10) - 5, y + WINE_RAND(10) - 5, z + 20 + WINE_RAND(10),
                                    WINE_RAND(10) - 5, -5 - WINE_RAND(15), -5 - WINE_RAND(5), 1, 149, 2, 1, amount);
                    break;
                case 1:
                    CreateParticle2(4, x + WINE_RAND(10) - 5, y + WINE_RAND(10) - 5, z + 20 + WINE_RAND(10),
                                    WINE_RAND(20) + 5, WINE_RAND(6) - 3, -WINE_RAND(15), 1, 149, 2, 1, amount);
                    break;
                case 2:
                    CreateParticle2(4, x + WINE_RAND(10) - 5, y + WINE_RAND(10) - 5, z + 20 + WINE_RAND(10),
                                    WINE_RAND(6) - 3, WINE_RAND(15) + 5, WINE_RAND(10), 1, 149, 2, 1, amount);
                    break;
                case 3:
                    CreateParticle2(4, x + WINE_RAND(10) - 5, y + WINE_RAND(10) - 5, z + 20 + WINE_RAND(10),
                                    -5 - WINE_RAND(15), WINE_RAND(6) - 3, -WINE_RAND(15), 1, 149, 2, 1, amount);
                    break;
                case 4:
                    CreateParticle2(4, x + WINE_RAND(10) - 5, y + WINE_RAND(10) - 5, z + 20 + WINE_RAND(10),
                                    WINE_RAND(10) - 5, 5 - WINE_RAND(10), -5 - WINE_RAND(5), 1, 149, 2, 1, amount);
                    break;
                case 5:
                    CreateParticle2(4, x + WINE_RAND(10) - 5, y + WINE_RAND(10) - 5, z + 20 + WINE_RAND(10),
                                    WINE_RAND(10) - 5, WINE_RAND(10) - 5, -WINE_RAND(15), 1, 149, 2, 1, amount);
                    break;
                case 6:
                    CreateParticle2(4, x + WINE_RAND(10) - 5, y + WINE_RAND(10) - 5, z + 20 + WINE_RAND(10),
                                    5 - WINE_RAND(10), WINE_RAND(10) - 5, WINE_RAND(10), 1, 149, 2, 1, amount);
                    break;
                case 7:
                    CreateParticle2(4, x + WINE_RAND(10) - 5, y + WINE_RAND(10) - 5, z + 20 + WINE_RAND(10),
                                    5 - WINE_RAND(10), 5 - WINE_RAND(10), WINE_RAND(10), 1, 149, 2, 1, amount);
                    break;
                }
            } while (remaining > 0);
        }
        drops = 0;
        if ((short)Xion.record.manaLeechPermille != 0) {
            total = ((short)Xion.record.manaLeechPermille * damage + 999) / 1000;
            remaining = total;
            do {
                amount = WINE_RAND(remaining / ((short)Xion.record.manaLeechPermille < 200 ? ((short)Xion.record.manaLeechPermille / 20 + 1) * 2 : 20))
                         + total / ((short)Xion.record.manaLeechPermille < 200 ? (short)Xion.record.manaLeechPermille / 20 + 1 : 10) + 1;
                if (amount > remaining)
                    amount = remaining;
                remaining -= amount;
                drops++;
                switch (direction) {
                case 0:
                    CreateParticle2(5, x + WINE_RAND(10) - 5, y + WINE_RAND(10) - 5, z + 20 + WINE_RAND(10),
                                    WINE_RAND(10) - 5, -5 - WINE_RAND(15), -5 - WINE_RAND(5), 1, 148, 2, 2, amount);
                    break;
                case 1:
                    CreateParticle2(5, x + WINE_RAND(10) - 5, y + WINE_RAND(10) - 5, z + 20 + WINE_RAND(10),
                                    WINE_RAND(20) + 5, WINE_RAND(6) - 3, -WINE_RAND(15), 1, 148, 2, 2, amount);
                    break;
                case 2:
                    CreateParticle2(5, x + WINE_RAND(10) - 5, y + WINE_RAND(10) - 5, z + 20 + WINE_RAND(10),
                                    WINE_RAND(6) - 3, WINE_RAND(15) + 5, WINE_RAND(10), 1, 148, 2, 2, amount);
                    break;
                case 3:
                    CreateParticle2(5, x + WINE_RAND(10) - 5, y + WINE_RAND(10) - 5, z + 20 + WINE_RAND(10),
                                    -5 - WINE_RAND(15), WINE_RAND(6) - 3, -WINE_RAND(15), 1, 148, 2, 2, amount);
                    break;
                case 4:
                    CreateParticle2(5, x + WINE_RAND(10) - 5, y + WINE_RAND(10) - 5, z + 20 + WINE_RAND(10),
                                    WINE_RAND(10) - 5, 5 - WINE_RAND(10), -5 - WINE_RAND(5), 1, 148, 2, 2, amount);
                    break;
                case 5:
                    CreateParticle2(5, x + WINE_RAND(10) - 5, y + WINE_RAND(10) - 5, z + 20 + WINE_RAND(10),
                                    WINE_RAND(10) - 5, WINE_RAND(10) - 5, -WINE_RAND(15), 1, 148, 2, 2, amount);
                    break;
                case 6:
                    CreateParticle2(5, x + WINE_RAND(10) - 5, y + WINE_RAND(10) - 5, z + 20 + WINE_RAND(10),
                                    5 - WINE_RAND(10), WINE_RAND(10) - 5, WINE_RAND(10), 1, 148, 2, 2, amount);
                    break;
                case 7:
                    CreateParticle2(5, x + WINE_RAND(10) - 5, y + WINE_RAND(10) - 5, z + 20 + WINE_RAND(10),
                                    5 - WINE_RAND(10), 5 - WINE_RAND(10), WINE_RAND(10), 1, 148, 2, 2, amount);
                    break;
                }
            } while (remaining > 0);
        }
        for (i = 0; i < extra + 7 - splashes - drops; i++) {
            switch (direction) {
            case 0:
                CreateParticle(1, x + WINE_RAND(10) - 5, y + WINE_RAND(10) - 5, z + 20 + WINE_RAND(10),
                               WINE_RAND(10) - 5, -5 - WINE_RAND(15), -5 - WINE_RAND(5), 1, 149, 2, 0);
                break;
            case 1:
                CreateParticle(1, x + WINE_RAND(10) - 5, y + WINE_RAND(10) - 5, z + 20 + WINE_RAND(10),
                               WINE_RAND(20) + 5, WINE_RAND(6) - 3, -WINE_RAND(15), 1, 149, 2, 0);
                break;
            case 2:
                CreateParticle(1, x + WINE_RAND(10) - 5, y + WINE_RAND(10) - 5, z + 20 + WINE_RAND(10),
                               WINE_RAND(6) - 3, WINE_RAND(15) + 5, WINE_RAND(10), 1, 149, 2, 0);
                break;
            case 3:
                CreateParticle(1, x + WINE_RAND(10) - 5, y + WINE_RAND(10) - 5, z + 20 + WINE_RAND(10),
                               -5 - WINE_RAND(15), WINE_RAND(6) - 3, -WINE_RAND(15), 1, 149, 2, 0);
                break;
            case 4:
                CreateParticle(1, x + WINE_RAND(10) - 5, y + WINE_RAND(10) - 5, z + 20 + WINE_RAND(10),
                               WINE_RAND(10) - 5, 5 - WINE_RAND(10), -5 - WINE_RAND(5), 1, 149, 2, 0);
                break;
            case 5:
                CreateParticle(1, x + WINE_RAND(10) - 5, y + WINE_RAND(10) - 5, z + 20 + WINE_RAND(10),
                               WINE_RAND(10) - 5, WINE_RAND(10) - 5, -WINE_RAND(15), 1, 149, 2, 0);
                break;
            case 6:
                CreateParticle(1, x + WINE_RAND(10) - 5, y + WINE_RAND(10) - 5, z + 20 + WINE_RAND(10),
                               5 - WINE_RAND(10), WINE_RAND(10) - 5, WINE_RAND(10), 1, 149, 2, 0);
                break;
            case 7:
                CreateParticle(1, x + WINE_RAND(10) - 5, y + WINE_RAND(10) - 5, z + 20 + WINE_RAND(10),
                               5 - WINE_RAND(10), 5 - WINE_RAND(10), WINE_RAND(10), 1, 149, 2, 0);
                break;
            }
        }
    }
    if (Xion.record.criticalEffectFrames == 0)
        Xion.record.criticalEffectFrames = critical;
    if (silent == 0) {
        Xion.record.criticalCameraShake[2] = 1;
        if (critical == 0)
            SetAttackedEffect(x, y - z, 0);
    }
    if (silent == 0 && critical != 0) {
        int dx, dy;

        SetAniDigit(damage, targetEntity->x,
                    targetEntity->y - targetEntity->height - 20 - z, 0, WINE_RAND(3) + 10);
        GetDirecVal(attackerEntity->facing, 40, &dx, &dy);
        if (GetEffectSetCount(EFFECT_CRITICAL) == 0)
            CallEffectSet(EFFECT_CRITICAL, gEntity.entities[0].x + dx, gEntity.entities[0].y + dy - 20, 0, 1);
    } else
        SetAniDigit(damage, targetEntity->x, targetEntity->y - targetEntity->height - 20 - z, 0, 5);
    if (gEnemyTown.wave != 255) {
        gEnemyTown.attackCount++;
        gEnemyTown.damageTotal += damage;
    }
    attackerEntity->repeatActive = 1;
    if (targetEntity->health - damage < 0)
        targetEntity->health = 0;
    else
        targetEntity->health = targetEntity->health - damage;
    if (targetEntity->health <= 0)
        return 0;
    if (silent != 0)
        return 1;
    {
        int rates[12] = { 100, 0, 100, 0, 0, 0, 0, 0, 0, 100, 100, 100 };

        if (GetAIState(target) != AI_STATE_GUARD) {
            if (targetEntity->type == ENTITY_TYPE_BOSS) {
                unsigned char (*rows)[55] = (unsigned char (*)[55])patterndata.data;

                targetEntity->aiTimer = rows[targetEntity->pattern * 3 + (targetEntity->phase & 3)][43]
                                                   * rates[Xion.record.weaponKind] / 100;
            } else if (WINE_RAND(9) > 6 && GetAIState(target) != AI_STATE_GRABBED) {
                SetAIState(target, 2);
            } else {
                if (Xion.record.weaponKind == 1 || Xion.record.weaponKind == 3
                    || (Xion.record.weaponKind >= 6 && Xion.record.weaponKind <= 8))
                    targetEntity->aiTimer += 2;
                else if (Xion.record.weaponKind == 0 || Xion.record.weaponKind == 2)
                    targetEntity->aiTimer += 5;
                else
                    targetEntity->aiTimer += 3;
            }
        }
        if (targetEntity->type != ENTITY_TYPE_BOSS)
            SetEntityMotionFrame(0, target);
        if (WINE_RAND(100) < Xion.record.unk_880c[0])
            SetAISubState(target, 1, 50, 0);
        else if (WINE_RAND(100) < Xion.record.stiffenChance)
            SetAISubState(target, 2, 50, 0);
        else if (WINE_RAND(100) < Xion.record.unk_880f[0])
            SetAISubState(target, 3, 50, damage / 10);
        else if (WINE_RAND(100) < Xion.record.unk_880f[1])
            SetAISubState(target, 4, 50, 0);
        else if (WINE_RAND(100) < Xion.record.unk_880f[2])
            SetAISubState(target, 5, 50, 0);
        else if (WINE_RAND(100) < Xion.record.unk_880f[3])
            SetAISubState(target, 6, 50, 0);
        else if (WINE_RAND(100) < Xion.record.unk_880f[4])
            SetAISubState(target, 7, 50, 0);
    }
    return 1;
}
