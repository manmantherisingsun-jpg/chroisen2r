#ifdef C2R_PORT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#endif

#include "../include/primitive.h"
#include "../include/allocation-pointer-api.h"
#include "../include/effects.h"
#include "../include/enemy-town.h"
#include "../include/resource.h"
#include "../include/event-state.h"
#include "../include/image.h"
#include "../include/map.h"
#include "../include/menu-state.h"
#include "../include/player.h"
#include "../include/quest.h"
#include "../include/text.h"
#include "../include/world-globals.h"

#include "../include/entity.h"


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
_Static_assert(__builtin_offsetof(EventState, highlightTicks) == 0x4a9, "event highlight timer");
_Static_assert(__builtin_offsetof(EventState, fadeText) == 0x4b6, "event fade text");
_Static_assert(__builtin_offsetof(EventState, choiceCursor) == 0x585, "event choice cursor");
_Static_assert(__builtin_offsetof(Entity, xy) == 0xfec, "entity position pair");

extern EventStorage DESet;

#ifndef C2R_PORT
typedef unsigned int size_t;
#endif

extern unsigned char DialogLine;
extern short TouchAreaEx[19][4];
extern Image24 I_ArtWork[2];

/* atoi is declared pure (it only reads its argument): retail reuses one
   atoi result until the next store or call, and hoists gEntityCount out of the
   command-80 loop across atoi calls; both need the pure declaration. */
#ifndef C2R_PORT
extern int atoi(const char *text) __attribute__((pure));
extern int sprintf(char *out, const char *format, ...);
extern int strcmp(const char *a, const char *b);
extern char *strcpy(char *out, const char *text);
extern size_t strlen(const char *text);
extern void *memcpy(void *out, const void *in, size_t size);
extern void *memset(void *out, int value, size_t size);
#endif

extern void CallEffectSet(int kind, int x, int y, int mode, int extra);
extern void CallPopup(int kind, int first, int second);
extern void DecideCrossDirect(int index, int x, int y);
extern void DecideDirect(int index, int x, int y);
extern void DialogNewLine(void);
extern void EndEvent(void);
extern int EntityCountCheck(int value, int label);
extern int EventPos(int value, int axis, int scaled);
extern void FreeEntity(int slot);
extern void ImageLoad(Image24 *image, const char *path);
extern void InitEventDialog(int index);
extern void KeyMagicGive(int key);
extern void KeyMainMenu(int key);
extern void KeyNpcMenu(int key);
extern void KeyStrenthen(int key);
extern void LoadEventEntity(int kind, int index, int x, int y, int type, int stat);
extern void LoadFace(void);
extern void LoadMainQuest(void);
extern void LoadMainUI(void);
extern void LoadMap(Map *map, int id, int entry, int mode);
extern void LoadNPCQuestList(int entityIndex);
extern int LoadSubQuest(int id);
extern void LoadTitleNameStr(void);
extern void NPChasRequestQuest(void);
extern int SaveData(int slot);
extern void SetAIState(int index, int next);
extern void SetAISubState(int slot, int substate, int x, int y);
extern void SetCompareXion(int restore);
extern void SetEnemyStat(int index, int level, int keepLevel);
extern void SetEntityMotionFrame(int frame, int slot);
extern void SetMenuStateVal(int value, int depth);
extern void SetSound(int sound);
extern void StartEnemyTown(void);
extern void SwapEntity(int slot, const char *name);
extern int getActEvent(int index);
extern int getGenableRaandomPos(void *map, int actor, int x, int y, int width, int height);
extern int getItemKind(int kind,unsigned number,int count);
extern void getNPCName(char *dest, int kind, int variant);
extern int setIllust(const char *name);
extern void resetEvent(int flag);

/* RunScript.  Executes one event-script command.  The command
   text is split at spaces into up to six 7-character arguments; text commands
   also use the remainder after the first or second argument.  Returns 0 to
   continue, 2 to wait and 4 when the event ended. 
   The text is signed: retail sign-extends it in the argument split, so the
   string calls cast it to char *. */
int RunScript(int command, signed char *script)
{
    int argEnd[6];
    char args[6][8];
    char name[24];
    int pos;
    int arg;
    int column;
    int textStart;

    /* Split the command text at spaces into six NUL-terminated arguments.
       A field of seven characters is closed as if a space followed, and the
       character at that position is skipped (retail behaviour). */
    memset(args, 0, sizeof(args));
    textStart = 0;
    arg = 0;
    column = 0;
    for (pos = 0; pos < 48; pos++) {
        if (script[pos] == ' ' || column == 7) {
            argEnd[arg] = pos;
            if (arg == 0)
                textStart = pos + 1;
            pos++;
            arg++;
            if (arg > 5)
                break;
            column = 0;
        }
        args[arg][column++] = script[pos];
    }

    switch (command) {
    case 0:
        DESet.record.hideUI = 1;
        break;
    case 1:
        DESet.record.hideUI = 0;
        break;
    case 2:
        DESet.record.fillColor = (atoi(args[0]) >> 3) << 11 | (atoi(args[1]) >> 3) << 6 | atoi(args[2]) >> 3;
        DESet.record.fillArgument3 = atoi(args[3]);
        DESet.record.fillState = atoi(args[4]);
        break;
    case 3:
        DESet.record.viewShortcut = atoi(args[0]);
        break;
    case 4:
        DESet.record.fadeFirst = 0;
        DESet.record.fadeSecond = 255;
        DESet.record.fadeTicks = atoi(args[0]);
        DESet.record.fadeStep = atoi(args[1]);
        DESet.record.fadeArgument2 = atoi(args[2]);
        break;
    case 5:
        DESet.record.fadeFirst = 255;
        DESet.record.fadeSecond = 0;
        DESet.record.fadeTicks = atoi(args[0]);
        DESet.record.fadeStep = atoi(args[1]);
        DESet.record.fadeArgument2 = atoi(args[2]);
        break;
    case 6:
        DESet.record.alignment = atoi(args[0]);
        break;
    case 7:
        DialogNewLine();
        if (DESet.record.method == 2)
            return 2;
        break;
    case 8:
        DESet.record.method = atoi(args[0]);
        break;
    case 9:
        DESet.record.choiceTargets[DESet.record.choiceCount] = atoi(args[0]);
        strcpy(DESet.record.choiceLabels[DESet.record.choiceCount], (char *)script + textStart);
        DESet.record.choiceCount++;
        break;
    case 10:
        if (!EntityCountCheck(atoi(args[0]), 10))
            break;
        if (atoi(args[2]) == 0)
            DESet.record.balloonTicks[atoi(args[0])] = 10;
        else
            DESet.record.balloonTicks[atoi(args[0])] = atoi(args[2]);
        strcpy(DESet.record.balloonText[atoi(args[0])], (char *)script + textStart);
        break;
    case 11:
        resetEvent(1);
        if (strcmp((char *)script, "") == 0) {
            DESet.record.emptySpeaker = 1;
        } else {
            char *line;

            DESet.record.emptySpeaker = 0;
            line = getDPtr(pDialog[DialogLine].allocation);
            line[dialogpos++] = ' ';
            if (strcmp((char *)script, "$$1") == 0)
                getNPCName(DESet.record.speakerName,
                           gEntity.entities[Xion.record.npc].kind,
                           gEntity.entities[Xion.record.npc].weaponKind);
            else
                memcpy(DESet.record.speakerName, script, 40);
            DESet.record.portraitMode = setIllust(DESet.record.speakerName);
        }
        break;
    case 12:
        if (!EntityCountCheck(atoi(args[0]), 12))
            break;
        DESet.record.emotions[atoi(args[0])] = atoi(args[1]);
        if (atoi(args[2]) == 0)
            DESet.record.emotionTicks[atoi(args[0])] = 10;
        else
            DESet.record.emotionTicks[atoi(args[0])] = atoi(args[2]);
        break;
    case 13:
        DESet.record.cameraX = atoi(args[0]);
        DESet.record.cameraY = atoi(args[1]);
        DESet.record.sightMark = 255;
        return 2;
    case 14:
        DESet.record.sightMark = atoi(args[0]);
        DESet.record.sightFix = atoi(args[0]);
        break;
    case 15:
        DESet.record.cameraTargetX = atoi(args[0]);
        DESet.record.cameraTargetY = atoi(args[1]);
        DESet.record.sightTicks = atoi(args[2]);
        DESet.record.sightMark = 255;
        break;
    case 16:
        if (!EntityCountCheck(atoi(args[0]), 16))
            break;
        DESet.record.hidden[atoi(args[0])] = 1;
        break;
    case 17:
        if (!EntityCountCheck(atoi(args[0]), 17))
            break;
        DESet.record.hidden[atoi(args[0])] = 0;
        break;
    case 18:
        if (!EntityCountCheck(atoi(args[0]), 18))
            break;
        gEntity.entities[atoi(args[0])].xy[0] = atoi(args[1]);
        gEntity.entities[atoi(args[0])].xy[1] = atoi(args[2]);
        break;
    case 19:
        LoadEventEntity(atoi(args[0]), atoi(args[1]), atoi(args[2]), atoi(args[3]), atoi(args[4]), atoi(args[5]));
        break;
    case 20:
        if (!EntityCountCheck(atoi(args[0]), 20))
            break;
        gEntity.entities[atoi(args[0])].facing = atoi(args[1]);
        break;
    case 21: {
        int index;
        int percent;

        if (!EntityCountCheck(atoi(args[0]), 21))
            break;
        index = atoi(args[0]);
        percent = atoi(args[1]);
        if (percent > 99)
            percent = 100;
        gEntity.entities[index].health = gEntity.entities[index].maximumHealth * percent / 100;
        break;
    }
    case 22:
        if (!EntityCountCheck(atoi(args[0]), 22))
            break;
        DESet.record.zPosition[atoi(args[0])] = atoi(args[1]);
        break;
    case 23:
        DESet.record.noWeapon = 1;
        break;
    case 24:
        DESet.record.shapeOverride = atoi(args[0]);
        break;
    case 25:
        if (!EntityCountCheck(atoi(args[0]), 25))
            break;
        SetAIState(atoi(args[0]), atoi(args[1]));
        DESet.record.motionRepeats[atoi(args[0])] = atoi(args[2]);
        break;
    case 26:
        if (!EntityCountCheck(atoi(args[0]), 26))
            break;
        DESet.record.actorPositions[atoi(args[0])][0] = atoi(args[1]);
        DESet.record.actorPositions[atoi(args[0])][1] = atoi(args[2]);
        DESet.record.moveTicks[atoi(args[0])] = atoi(args[3]);
        SetAIState(atoi(args[0]), 1);
        DESet.record.motionRepeats[atoi(args[0])] = 255;
        if (atoi(args[0]) == 0)
            DecideDirect(0, DESet.record.actorPositions[0][0], DESet.record.actorPositions[0][1]);
        else
            DecideCrossDirect(atoi(args[0]), DESet.record.actorPositions[atoi(args[0])][0],
                              DESet.record.actorPositions[atoi(args[0])][1]);
        break;
    case 28:
        if (!EntityCountCheck(atoi(args[0]), 28))
            break;
        SetAIState(atoi(args[0]), atoi(args[1]));
        DESet.record.motionRepeats[atoi(args[0])] = atoi(args[2]);
        DESet.record.nextAI[atoi(args[0])] = atoi(args[3]);
        break;
    case 29:
        DESet.record.wait = 255;
        return 2;
    case 30:
        DESet.record.wait = atoi(args[0]);
        return 2;
    case 31: {
        int i;

        for (i = 0; i < 85; i++)
            InitEventDialog(i);
        break;
    }
    case 32:
        LoadMainQuest();
        CallPopup(120, 0, 0);
        nAdViewVal_Quest++;
        if (Quest.records[0].exitMap == 10000)
            CallPopup(138, 0, 0);
        break;
    case 34:
        CallPopup(121, LoadSubQuest(atoi(args[0])), 0);
        NPChasRequestQuest();
        LoadNPCQuestList(0);
        break;
    case 35:
        CallPopup(122, atoi(args[0]), 0);
        break;
    case 36:
        EndEvent();
        return 4;
    case 37:
        SetSound(atoi(args[0]));
        break;
    case 40:
        SaveData(SelectedSaveSlot);
        break;
    case 41:
        getItemKind(atoi(args[0]), atoi(args[1]), atoi(args[2]));
        break;
    case 42:
        if (DESet.record.fadeSecond != 255) {
            Xion.record.fadeFramesRemaining = 5;
            Xion.record.fade = -1;
        }
        LoadMap(&cumap, atoi(args[0]), 255, atoi(args[1]));
        break;
    case 43:
        EndEvent();
        Xion.record.event = atoi(args[0]);
        SetMenuStateVal(7, 0);
        return 4;
    case 44:
        DESet.record.dialogueContinue = 1;
        DESet.record.textFastForward = 0;
        return 2;
    case 45:
        /* Menu commands: open the menu, then feed keypad digits as keys
           (8 up, 2 down, 4 left, 6 right, 5 select, 0 back). */
        if (DESet.record.mainMenu == 0) {
            DESet.record.mainMenu = 1;
            LoadMainUI();
            LoadTitleNameStr();
            SetCompareXion(0);
            SetMenuStateVal(0, 1);
        } else {
            switch (atoi(args[0])) {
            case 6:
                KeyMainMenu(-4);
                break;
            case 4:
                KeyMainMenu(-3);
                break;
            case 8:
                KeyMainMenu(-1);
                break;
            case 2:
                KeyMainMenu(-2);
                break;
            case 0:
                KeyMainMenu(-16);
                break;
            case 5:
                KeyMainMenu(-5);
                break;
            }
        }
        break;
    case 46:
        if (DESet.record.unk_4ac != 0) {
            switch (atoi(args[0])) {
            case 6:
                KeyStrenthen(-4);
                break;
            case 4:
                KeyStrenthen(-3);
                break;
            case 8:
                KeyStrenthen(-1);
                break;
            case 2:
                KeyStrenthen(-2);
                break;
            case 0:
                KeyStrenthen(-16);
                break;
            case 5:
                KeyStrenthen(-5);
                break;
            }
        } else if (DESet.record.unk_4ad != 0) {
            switch (atoi(args[0])) {
            case 6:
                KeyMagicGive(-4);
                break;
            case 4:
                KeyMagicGive(-3);
                break;
            case 8:
                KeyMagicGive(-1);
                break;
            case 2:
                KeyMagicGive(-2);
                break;
            case 0:
                KeyMagicGive(-16);
                break;
            case 5:
                KeyMagicGive(-5);
                break;
            }
        } else if (DESet.record.npcMenu == 0) {
            Xion.record.npc = atoi(args[0]);
            DESet.record.npcMenu = 1;
            LoadMainUI();
            SetMenuStateVal(0, 1);
        } else {
            switch (atoi(args[0])) {
            case 6:
                KeyNpcMenu(-4);
                break;
            case 4:
                KeyNpcMenu(-3);
                break;
            case 8:
                KeyNpcMenu(-1);
                break;
            case 2:
                KeyNpcMenu(-2);
                break;
            case 0:
                KeyNpcMenu(-16);
                break;
            case 5:
                KeyNpcMenu(-5);
                break;
            }
        }
        break;
    case 47:
        DESet.record.skipStop = 0;
        break;
    case 49:
        DESet.record.locks[0] = 1;
        break;
    case 50:
        DESet.record.locks[1] = 1;
        break;
    case 51:
        DESet.record.locks[2] = 1;
        break;
    case 52:
        DESet.record.locks[3] = 1;
        break;
    case 53:
        DESet.record.locks[0] = 0;
        break;
    case 54:
        DESet.record.locks[1] = 0;
        break;
    case 55:
        DESet.record.locks[2] = 0;
        break;
    case 56:
        DESet.record.locks[3] = 0;
        break;
    case 57:
        if (atoi(args[0]) == 50000) {
            DESet.record.highlightArea[0] = TouchAreaEx[atoi(args[1])][0] < 0 ? 0 : TouchAreaEx[atoi(args[1])][0];
            DESet.record.highlightArea[1] = TouchAreaEx[atoi(args[1])][1] < 0 ? 0 : TouchAreaEx[atoi(args[1])][1];
        } else {
            DESet.record.highlightArea[0] = EventPos(atoi(args[0]), 0, atoi(args[5]));
            DESet.record.highlightArea[1] = EventPos(atoi(args[1]), 1, atoi(args[5]));
        }
        DESet.record.highlightArea[2] = EventPos(atoi(args[2]), 0, atoi(args[5]));
        DESet.record.highlightArea[3] = EventPos(atoi(args[3]), 1, atoi(args[5]));
        DESet.record.highlightTicks = atoi(args[4]);
        if (DESet.record.highlightTicks == 0)
            DESet.record.highlightTicks = 50;
        break;
    case 58:
        DESet.record.nonSkip = 1;
        break;
    case 59:
        DESet.record.nonSkip = 0;
        break;
    case 60:
        CallEffectSet(atoi(args[0]), atoi(args[1]), atoi(args[2]), atoi(args[3]), atoi(args[4]));
        break;
    case 61:
        if (atoi(args[0]) >= 100 || atoi(args[1]) >= 100) {
            if (atoi(args[0]) >= 100) {
                DESet.record.cameraX = gEnemyTown.spawnX * 20;
                DESet.record.cameraY = gEnemyTown.spawnY * 20;
            } else {
                DESet.record.cameraX = gEntity.entities[atoi(args[0])].xy[0];
                DESet.record.cameraY = gEntity.entities[atoi(args[0])].xy[1];
            }
            if (atoi(args[1]) >= 100) {
                DESet.record.cameraTargetX = gEnemyTown.spawnX * 20;
                DESet.record.cameraTargetY = gEnemyTown.spawnY * 20;
            } else {
                DESet.record.cameraTargetX = gEntity.entities[atoi(args[1])].xy[0];
                DESet.record.cameraTargetY = gEntity.entities[atoi(args[1])].xy[1];
            }
            DESet.record.sightTicks = atoi(args[2]);
            DESet.record.sightMark = 255;
        } else {
            DESet.record.sightMark = atoi(args[0]);
            DESet.record.sightFix = atoi(args[1]);
            DESet.record.sightTicks = atoi(args[2]);
            DESet.record.cameraX = gEntity.entities[DESet.record.sightMark].xy[0];
            DESet.record.cameraY = gEntity.entities[DESet.record.sightMark].xy[1];
        }
        break;
    case 62:
        DESet.record.fadeSecond = atoi(args[0]);
        DESet.record.fadeStep = atoi(args[1]);
        DESet.record.fadeArgument2 = atoi(args[2]);
        break;
    case 63:
        if (!EntityCountCheck(atoi(args[0]), 63))
            break;
        gEntity.entities[atoi(args[0])].facing = (gEntity.entities[atoi(args[0])].facing + atoi(args[1])) & 3;
        break;
    case 64:
        if (!EntityCountCheck(atoi(args[0]), 64))
            break;
        switch (gEntity.entities[atoi(args[0])].facing) {
        case 0:
            DESet.record.actorPositions[atoi(args[0])][0] = gEntity.entities[atoi(args[0])].xy[0];
            DESet.record.actorPositions[atoi(args[0])][1] = gEntity.entities[atoi(args[0])].xy[1] - atoi(args[1]);
            break;
        case 1:
            DESet.record.actorPositions[atoi(args[0])][0] = gEntity.entities[atoi(args[0])].xy[0] + atoi(args[1]);
            DESet.record.actorPositions[atoi(args[0])][1] = gEntity.entities[atoi(args[0])].xy[1];
            break;
        case 2:
            DESet.record.actorPositions[atoi(args[0])][0] = gEntity.entities[atoi(args[0])].xy[0];
            DESet.record.actorPositions[atoi(args[0])][1] = gEntity.entities[atoi(args[0])].xy[1] + atoi(args[1]);
            break;
        case 3:
            DESet.record.actorPositions[atoi(args[0])][0] = gEntity.entities[atoi(args[0])].xy[0] - atoi(args[1]);
            DESet.record.actorPositions[atoi(args[0])][1] = gEntity.entities[atoi(args[0])].xy[1];
            break;
        }
        DESet.record.moveTicks[atoi(args[0])] = atoi(args[2]);
        SetAIState(atoi(args[0]), 1);
        DESet.record.motionRepeats[atoi(args[0])] = 255;
        break;
    case 65:
        if (atoi(args[0]) == 255) {
            DESet.record.artworkFrame[atoi(args[2])] = 9;
            DESet.record.artworkMode[atoi(args[2])] = atoi(args[1]) + 10;
        } else {
            DESet.record.artworkId[atoi(args[2])] = atoi(args[0]);
            DESet.record.artworkMode[atoi(args[2])] = atoi(args[1]);
            sprintf(TEMPchar.text, "image/artwork%d.dat", DESet.record.artworkId[atoi(args[2])]);
            ImageLoad(&I_ArtWork[atoi(args[2])], TEMPchar.text);
            DESet.record.artworkFrame[atoi(args[2])] = 1;
        }
        break;
    case 66: {
        int slot = DESet.record.fadeTextTicks[0] != 0;

        DESet.record.fadePositions[slot][0] = EventPos(atoi(args[0]), 0, 0);
        DESet.record.fadePositions[slot][1] = EventPos(atoi(args[1]), 1, 0);
        DESet.record.fadeTextTicks[slot] = 40;
        memset(DESet.record.fadeText[slot], 0, 100);
        memcpy(DESet.record.fadeText[slot], (char *)script + argEnd[1] + 1, strlen((char *)script + argEnd[1] + 1));
        break;
    }
    case 67:
        if (!EntityCountCheck(atoi(args[0]), 67))
            break;
        FreeEntity(atoi(args[0]));
        gEntity.entities[atoi(args[0])].xy[0] = 20000;
        gEntity.entities[atoi(args[0])].xy[1] = 20000;
        break;
    case 68:
        if (!EntityCountCheck(atoi(args[0]), 68))
            break;
        DESet.record.fadePhase[atoi(args[0])] = 1;
        break;
    case 69:
        if (!EntityCountCheck(atoi(args[0]), 69))
            break;
        DESet.record.fadePhase[atoi(args[0])] = 9;
        break;
    case 70:
        StartEnemyTown();
        break;
    case 71:
        if (!EntityCountCheck(atoi(args[0]), 71))
            break;
        if (atoi(args[2]) != 0)
            gEntity.entities[atoi(args[0])].type = atoi(args[2]);
        SetEnemyStat(atoi(args[0]), atoi(args[1]), 0);
        break;
    case 72:
        DESet.record.noDamage = 1;
        break;
    case 73:
        DESet.record.noDamage = 0;
        break;
    case 74:
        DESet.record.fadeColor = (atoi(args[0]) < 256 ? (atoi(args[0]) >> 3) << 11 : 0xf800)
                               | (atoi(args[1]) < 256 ? (atoi(args[1]) >> 3) << 6 : 0x7c0)
                               | (atoi(args[2]) < 256 ? atoi(args[2]) >> 3 : 0x1f);
        break;
    case 75:
        DESet.record.face = atoi(args[0]);
        if (DESet.record.face != 0 && DESet.record.face != DESet.record.previousFace)
            LoadFace();
        break;
    case 76:
        memset(name, 0, sizeof(name));
        memcpy(name, (char *)script + argEnd[0] + 1, strlen((char *)script + argEnd[0] + 1));
        SwapEntity(atoi(args[0]), name);
        break;
    case 77:
        EffSet.records[atoi(args[0])].frame = 255;
        break;
    case 78:
        if (!EntityCountCheck(atoi(args[0]), 78))
            break;
        SetAISubState(atoi(args[0]), 21, 100, 0);
        SetAIState(atoi(args[0]), 50);
        break;
    case 79:
        if (!EntityCountCheck(atoi(args[0]), 79))
            break;
        getGenableRaandomPos(&cumap, atoi(args[0]), 0, 0, cumap.width, cumap.height);
        break;
    case 80: {
        int i;
        int found = 0;

        for (i = 0; i < gEntityCount; i++) {
            /* Counts entities of type 13 in slot order. */
            if (gEntity.entities[i].type == 13) {
                if (found == atoi(args[0])) {
                    gEntity.entities[i].pattern = atoi(args[1]);
                    break;
                }
                found++;
            }
        }
        break;
    }
    case 81:
        DESet.record.motions[0] = atoi(args[0]);
        DESet.record.motions[1] = atoi(args[1]);
        DESet.record.motions[2] = atoi(args[2]);
        DESet.record.motions[3] = atoi(args[3]);
        SetEntityMotionFrame(0, 0);
        break;
    case 82: {
        int percent = atoi(args[0]);

        if (percent > 99)
            percent = 100;
        Xion.record.manaResource.current = Xion.record.manaResource.maximum * percent / 100;
        break;
    }
    case 83: {
        int act = atoi(args[0]);

        if (act >= 1 && act <= 8) {
            Xion.record.mainQuest = getActEvent(act);
            LoadMainQuest();
        }
        break;
    }
    }
    return 0;
}
