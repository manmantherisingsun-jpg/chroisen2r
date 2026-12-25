#ifndef MATCHING_EVENT_H
#define MATCHING_EVENT_H

#include "primitive.h"

/* Choice labels and actor balloons overlap in the original event storage. */
typedef union EventTextStorage {
    struct {
        char speakerName[40];
        char choiceLabels[8][50];
        Byte unk_24a[350];
    } choices;
    struct {
        Byte unk_92[190];
        char balloonText[25][24];
    } balloons;
} EventTextStorage;

typedef struct EventState {
    int screenHeight;
    short actorPositions[25][2];
    short textX;
    unsigned short dialogHeight;
    unsigned short fillColor;
    short cameraX;
    short cameraY;
    Byte unk_72[12];
    short fadePositions[2][2];
    short shapeOverride;
    unsigned short fadeColor;
    short motions[4];
    EventTextStorage text;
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
            Byte blockSave;
            Byte blockMapExit;
            Byte blockNpcTalk;
            Byte blockRegen;
        };
    };
    Byte nonSkip;
    Byte highlightTicks;
    Byte mainMenu;
    Byte npcMenu;
    Byte strenthenOpen;
    Byte magicGiveOpen;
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

_Static_assert(sizeof(EventTextStorage) == 790, "event text overlap extent");
_Static_assert(sizeof(EventState) == 1416, "event record allocation");
_Static_assert(sizeof(EventStorage) == 1416, "event storage allocation");
_Static_assert(__builtin_offsetof(EventState, actorPositions) == 4, "event actor positions");
_Static_assert(__builtin_offsetof(EventState, dialogHeight) == 0x6a, "event dialogue height");
_Static_assert(__builtin_offsetof(EventState, motions) == 0x8a, "event stance motions");
_Static_assert(__builtin_offsetof(EventState, text) == 0x92, "event text storage");
_Static_assert(__builtin_offsetof(EventState, text.balloons.balloonText) == 0x150, "actor balloon text");
_Static_assert(__builtin_offsetof(EventState, balloonTicks) == 0x3a8, "actor balloon timers");
_Static_assert(__builtin_offsetof(EventState, choiceTargets) == 0x489, "event choice targets");
_Static_assert(__builtin_offsetof(EventState, emptySpeaker) == 0x48c, "event speaker flag");
_Static_assert(__builtin_offsetof(EventState, blockMapExit) == 0x4a5, "event map-exit lock");
_Static_assert(__builtin_offsetof(EventState, blockNpcTalk) == 0x4a6, "event NPC lock");
_Static_assert(__builtin_offsetof(EventState, mainMenu) == 0x4aa, "event main-menu flag");
_Static_assert(__builtin_offsetof(EventState, fadeText) == 0x4b6, "event fade text");
_Static_assert(__builtin_offsetof(EventState, textFastForward) == 0x581, "event fast-forward flag");
_Static_assert(__builtin_offsetof(EventState, unk_584) == 0x584, "event trailing flag");
_Static_assert(__builtin_offsetof(EventState, choiceCursor) == 0x585, "event choice cursor");

extern EventStorage DESet;

#endif
