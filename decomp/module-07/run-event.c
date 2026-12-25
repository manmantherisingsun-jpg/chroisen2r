#include "../include/wine-drawing.h"
#include "../include/primitive.h"
#include "../include/entity.h"
#include "../include/event-state.h"
#include "../include/frame-buffer.h"
#include "../include/geometry.h"
#include "../include/graphics-state.h"
#include "../include/image.h"
#include "../include/map.h"
#include "../include/player.h"
#include "../include/world-globals.h"

typedef struct EventState {
    int screenHeight;
    /* PROPOSED: unsigned (RunEvent and RunScript zero-extend these). */
    unsigned short actorPositions[25][2];
    short textX;
    unsigned short dialogHeight;
    unsigned short fillColor;
    /* PROPOSED: unsigned (RunEvent eases them with ldrh/strh). */
    unsigned short cameraX;
    unsigned short cameraY;
    /* PROPOSED: unk_72[12] holds six halfwords (invented names, as RunScript). */
    unsigned short cameraTargetX;
    unsigned short cameraTargetY;
    unsigned short highlightArea[4]; /* x, y, width, height */
    /* PROPOSED: unsigned (RunEvent zero-extends them). */
    unsigned short fadePositions[2][2];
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


extern EventStorage DESet;

extern unsigned char Ani12[12];
extern unsigned char DialogLine;
extern Image24 I_ArtWork[2];

extern void DecideRelPos(void);
extern void DrawDialog(void);
extern void DrawEffectSets(void);
extern void DrawImageScale_MyInterpolation(ScreenImage *image, int scale, void *screen);
extern void DrawMagicGive(void);
extern void DrawMainMenu(void);
extern void DrawMap(Map *map);
extern void DrawNPCMenu(void);
extern void DrawStrenthen(void);
extern void DrawUIBox24alpha(Image24 *image, int x, int y, int width, int height, int alpha, int tab);
extern void EndEvent(void);
extern void EntityStateFrameGo(int index);
extern void FillRectShiftAll(int level);
extern void FillRectShiftAllWhite(int level);
extern int GetAIState(int slot);
extern int GetAISubState(int slot);
extern int GetHScreenSizeX(void);
extern int GetScreenSizeY(void);
extern int ParseScript(int skipping);
extern void SelectBeffer(void *buffer);
extern int SetAIState(int slot, int state);
extern int StateGoEffectSet(void);
extern void TextDraw_F(const char *text, int x, int y, int font, int color, int unk_5, int unk_6);


extern void setAlpha(int value);

enum {
    ACTOR_COUNT = 25,
    FADE_TEXT_COUNT = 2,
    SCRIPT_CONTINUE = 1,   /* ParseScript results (invented names) */
    SCRIPT_WAIT = 2,
    SCRIPT_REPEAT = 3,
    SCRIPT_END = 4,
    COLOR_KEY = 0xf81f
};

/* RunEvent 0x42904: one frame of a running event: fades, camera and actor
   easing, actor timers, script commands within the frame budget, and the event
   overlays. */
void RunEvent(void)
{
    int budget = DESet.record.textBudget;
    int busy;
    int result;
    int i;

    if (DESet.record.skipStop != 0) {
        if (DESet.record.fadeSecond == 255) {
            DESet.record.skipStop = 5;
        } else if (DESet.record.skipStop > 6) {
            DESet.record.skipStop--;
            for (i = 0; i < gEntityCount; i++)
                EntityStateFrameGo(i);
            DecideRelPos();
            DrawMap(&cumap);
            SelectBeffer(0);
            DrawImageScale_MyInterpolation(&pOffScreenBuffer_Scoped, m_ScopeRate / 10, getOffScreen());
            DrawDialog();
            Xion.record.fadeIntensity = (10 - DESet.record.skipStop) * 51;
            return;
        }
        if (DESet.record.skipStop == 5) {
            for (i = 0; i < ACTOR_COUNT; i++) {
                if (DESet.record.motionRepeats[i] != 255 && GetAISubState(i) != 21 && GetAIState(i) != 50 &&
                    GetAIState(i) != 3)
                    SetAIState(i, 0);
            }
            result = SCRIPT_WAIT;
            while (DESet.record.skipStop == 5 && result != SCRIPT_CONTINUE)
                result = ParseScript(1);
        }
        if (DESet.record.skipStop != 0)
            DESet.record.skipStop--;
        if (DESet.record.fadeSecond != 255) {
            Xion.record.fadeIntensity = 255;
            Xion.record.fadeFramesRemaining = 6;
            Xion.record.fade = -1;
            SelectBeffer(0);
            DrawImageScale_MyInterpolation(&pOffScreenBuffer_Scoped, m_ScopeRate / 10, getOffScreen());
            return;
        }
    }

    for (i = 0; i < gEntityCount; i++)
        EntityStateFrameGo(i);

    busy = 0;
    if (DESet.record.fadeTicks != 0) {
        DESet.record.fadeSecond = (DESet.record.fadeFirst + (DESet.record.fadeTicks - 1) * DESet.record.fadeSecond) /
                                  DESet.record.fadeTicks;
        DESet.record.fadeTicks--;
        busy = 1;
    }

    if (DESet.record.sightMark == 255) {
        if (DESet.record.sightTicks != 0) {
            DESet.record.cameraX = (DESet.record.cameraTargetX + (DESet.record.sightTicks - 1) * DESet.record.cameraX) /
                                   DESet.record.sightTicks;
            DESet.record.cameraY = (DESet.record.cameraTargetY + (DESet.record.sightTicks - 1) * DESet.record.cameraY) /
                                   DESet.record.sightTicks;
            DESet.record.sightTicks--;
            busy++;
        }
    } else if (DESet.record.sightMark != DESet.record.sightFix && DESet.record.sightTicks != 0) {
        DESet.record.cameraX = (gEntity.entities[DESet.record.sightFix].xy[0] +
                                (DESet.record.sightTicks - 1) * DESet.record.cameraX) / DESet.record.sightTicks;
        DESet.record.cameraY = (gEntity.entities[DESet.record.sightFix].xy[1] +
                                (DESet.record.sightTicks - 1) * DESet.record.cameraY) / DESet.record.sightTicks;
        DESet.record.sightTicks--;
        if (DESet.record.sightTicks == 0)
            DESet.record.sightMark = DESet.record.sightFix;
        busy++;
    }

    for (i = 0; i < gEntityCount; i++) {
        if (DESet.record.moveTicks[i] != 0) {
            if (DESet.record.moveTicks[i] > 1) {
                gEntity.entities[i].x = (DESet.record.actorPositions[i][0] +
                                         gEntity.entities[i].x * (DESet.record.moveTicks[i] - 2)) /
                                        (DESet.record.moveTicks[i] - 1);
                gEntity.entities[i].y = (DESet.record.actorPositions[i][1] +
                                         (DESet.record.moveTicks[i] - 2) * gEntity.entities[i].y) /
                                        (DESet.record.moveTicks[i] - 1);
            } else {
                SetAIState(i, 0);
            }
            busy++;
            DESet.record.moveTicks[i]--;
        }
        if (DESet.record.balloonTicks[i] != 0) {
            DESet.record.balloonTicks[i]--;
            busy++;
        }
        if (DESet.record.emotionTicks[i] != 0) {
            DESet.record.emotionTicks[i]--;
            busy++;
        }
        if (DESet.record.fadePhase[i] >= 1 && DESet.record.fadePhase[i] <= 9) {
            DESet.record.fadePhase[i]++;
            budget = 0;
        } else if (DESet.record.fadePhase[i] == 10) {
            DESet.record.hidden[i] = 1;
            DESet.record.fadePhase[i] = 0;
        } else if (DESet.record.fadePhase[i] >= 21 && DESet.record.fadePhase[i] <= 29) {
            DESet.record.fadePhase[i]--;
            budget = 0;
        } else if (DESet.record.fadePhase[i] == 20) {
            DESet.record.hidden[i] = 0;
            DESet.record.fadePhase[i] = 0;
        }
    }

    if (Xion.record.fade > 1)
        busy++;
    if (DESet.record.highlightTicks != 0) {
        busy++;
        DESet.record.highlightTicks--;
    }
    if (DESet.record.fadeTextTicks[0] != 0) {
        DESet.record.fadeTextTicks[0]--;
        busy++;
    }
    if (DESet.record.fadeTextTicks[1] != 0) {
        DESet.record.fadeTextTicks[1]--;
        busy++;
    }
    if (DESet.record.motions[0] != -1)
        busy++;
    if (DESet.record.dialogueContinue == 1)
        budget = 0;
    if (DESet.record.wait == 255 && busy != 0)
        budget = 0;
    if (DESet.record.wait != 0 && DESet.record.wait != 255) {
        DESet.record.wait--;
        budget = 0;
    }
    if (DESet.record.choiceCount != 0)
        budget = 0;
    if (DESet.record.method == 2 &&
        DESet.record.screenHeight + DialogLine * DESet.record.scrollStride > GetScreenSizeY())
        budget = 0;

    StateGoEffectSet();
    for (i = 0; i < budget; i++) {
        result = ParseScript(0);
        if (result == SCRIPT_CONTINUE)
            continue;
        if (result == SCRIPT_WAIT)
            break;
        if (result == SCRIPT_REPEAT) {
            i--;
        } else if (result == SCRIPT_END) {
            DecideRelPos();
            DrawMap(&cumap);
            SelectBeffer(0);
            DrawImageScale_MyInterpolation(&pOffScreenBuffer_Scoped, m_ScopeRate / 10, getOffScreen());
            return;
        }
    }
    DecideRelPos();
    DrawMap(&cumap);

    if (DESet.record.fadeArgument2 == 2 && DESet.record.fadeSecond != 0) {
        if (DESet.record.fadeColor == 0)
            FillRectShiftAll(DESet.record.fadeSecond);
        else
            FillRectShiftAllWhite(DESet.record.fadeSecond);
    }
    DrawEffectSets();

    for (i = 0; i < FADE_TEXT_COUNT; i++) {
        if (DESet.record.fadeTextTicks[i] == 0)
            continue;
        if (DESet.record.fadeTextTicks[i] > 32) {
            setAlpha((40 - DESet.record.fadeTextTicks[i]) * 31);
            TextDraw_F(DESet.record.fadeText[i],
                       DESet.record.fadePositions[i][0] + RelPos.values[0] + (32 - DESet.record.fadeTextTicks[i]) * 2,
                       DESet.record.fadePositions[i][1] + RelPos.values[1], 1, 18, 1, 1);
            setAlpha(255);
        } else if (DESet.record.fadeTextTicks[i] > 8) {
            TextDraw_F(DESet.record.fadeText[i], DESet.record.fadePositions[i][0] + RelPos.values[0],
                       DESet.record.fadePositions[i][1] + RelPos.values[1], 1, 18, 1, 1);
        } else {
            setAlpha(DESet.record.fadeTextTicks[i] * 31);
            TextDraw_F(DESet.record.fadeText[i],
                       DESet.record.fadePositions[i][0] + RelPos.values[0] - DESet.record.fadeTextTicks[i] + 8,
                       DESet.record.fadePositions[i][1] + RelPos.values[1], 1, 18, 1, 1);
            setAlpha(255);
        }
    }

    if (DESet.record.fadeArgument2 == 1 && DESet.record.fadeSecond != 0) {
        if (DESet.record.fadeColor == 0)
            FillRectShiftAll(DESet.record.fadeSecond);
        else
            FillRectShiftAllWhite(DESet.record.fadeSecond);
    }
    SelectBeffer(0);
    DrawImageScale_MyInterpolation(&pOffScreenBuffer_Scoped, m_ScopeRate / 10, getOffScreen());

    if (DESet.record.artworkId[0] != 255) {
        unsigned char style;

        GetScreenSizeY(); /* retail calls it and drops the result */
        style = DESet.record.artworkMode[0] % 10;
        if (style == 0) {
            WINE_DrawImageFaster(&I_ArtWork[0], GetHScreenSizeX() - I_ArtWork[0].width / 2, 0, I_ArtWork[0].width,
                                 I_ArtWork[0].height, 0, 0, 0, COLOR_KEY, getOffScreen());
        } else if (style == 2) {
            if (DESet.record.artworkMode[0] == 2) {
                if (DESet.record.artworkFrame[0] < 10)
                    DESet.record.artworkFrame[0]++;
                WINE_DrawImage(&I_ArtWork[0], GetHScreenSizeX() - I_ArtWork[0].width / 2, 0, I_ArtWork[0].width,
                               I_ArtWork[0].height, 0, 0, 0, (unsigned char)(DESet.record.artworkFrame[0] * 25 + 5), 32,
                               COLOR_KEY, getOffScreen());
            } else {
                if (DESet.record.artworkFrame[0] != 0)
                    DESet.record.artworkFrame[0]--;
                WINE_DrawImage(&I_ArtWork[0], GetHScreenSizeX() - I_ArtWork[0].width / 2, 0, I_ArtWork[0].width,
                               I_ArtWork[0].height, 0, 0, 0, (unsigned char)(DESet.record.artworkFrame[0] * 25 + 5), 32,
                               COLOR_KEY, getOffScreen());
                if (DESet.record.artworkFrame[0] == 0)
                    DESet.record.artworkId[0] = 255;
            }
        }
    }

    if (DESet.record.mainMenu == 1)
        DrawMainMenu();
    if (DESet.record.npcMenu == 1)
        DrawNPCMenu();
    if (DESet.record.unk_4ac == 1)
        DrawStrenthen();
    if (DESet.record.unk_4ad == 1)
        DrawMagicGive();
    DrawDialog();

    if (DESet.record.highlightTicks != 0)
        DrawUIBox24alpha(&I_Default24[13], DESet.record.highlightArea[0], DESet.record.highlightArea[1],
                         DESet.record.highlightArea[2], DESet.record.highlightArea[3],
                         (unsigned char)(Ani12[DESet.record.highlightTicks % 12] * 8 < 255
                                             ? Ani12[DESet.record.highlightTicks % 12] * 8 : 255), 0);
    if (EventScriptPos >= EventScriptLength)
        EndEvent();
}
