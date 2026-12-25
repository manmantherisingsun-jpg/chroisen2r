#include "../include/wine-drawing.h"
#include "../include/primitive.h"
#include "../include/image.h"
#include "../include/frame-buffer.h"
#include "../include/graphics-state.h"
#include "../include/menu-state.h"
#include "../include/event-state.h"
#include "../include/menu.h"
#include "../include/popup.h"
#include "../include/map.h"
#include "../include/event.h"
#include "../include/entity.h"
#include "../include/player.h"
/* Main (0x27028): one frame of the game loop. Draws the current menu state, then the shared
 * overlays (popups, UI, network, messages, cursor, fades), flushes the screen and applies the
 * deferred ad, view and event changes. */

/* Frame counters wrap at 27720 = lcm(1..12), so `frame % n` stays continuous; the counters
 * stand still while a network request is in flight. */
#define FRAME_WRAP 27720

extern int frame;
extern unsigned char NetProcessing;
extern int nNetRequestDelay[4]; /* NetRequest arguments, then the frames left before sending */
extern unsigned char nAdViewKind;
extern Image24 I_Title[18];
extern Image24 I_Title24[6];

extern int LoadMapFadeOut(void);
extern void NetRequest(int, int, int);
extern void InitFrame(void);
extern void WINEsetVIew(int);
extern int GetMenuStateVal(int);
extern void DrawAppfree(void);
extern void DrawLogo(void);
extern void DrawTitle(void);
extern void StateFrameGo(void);
extern void DrawTitleMenu(void);
extern int GetHScreenSizeX(void);
extern int GetHScreenSizeY(void);


extern void FillRectShiftAll(int);
extern void SelectBeffer(int);
extern void DecideRelPos(void);
extern void DrawMap(Map *);
extern void DrawImageScale_MyInterpolation(ScreenImage *, int, void *);
extern int GetPopup(void);
extern void DrawBlurAll(void);
extern void DrawMainBase(int);
extern void DrawOption(void);
extern void DrawUIEdit(void);
extern void DrawCharacterSelect(void);
extern void WINESetCursor(int, int, int);
extern void DrawDescript(int, int);
extern int LoadEvent(int event);
extern void RunEvent(void);
extern void OperateEnemyTown(void);
extern void WINESetCursorTarget(int, int, int);
extern int CanSave(void);
extern void CallPopup(int kind, int first, int second);
extern void FrameGoEntitys(void);
extern void DrawEffectSets(void);
extern void DrawEntityInfoScaled(void);
extern int GetStateFrame(int);
extern void MapMoveCheck(int force);
extern void CheckSysEventPosition(void);
extern int SetAIState(int, int);
extern void EntityStateFrameGo(int);
extern void DrawXionDead(void);
extern void DrawMainMenu(void);
extern void DrawNPCMenu(void);
extern void DrawStrenthen(void);
extern void DrawMagicGive(void);
extern void DrawSubWayMap(void);
extern void DrawWorldMap(void);
extern void DrawDungeonMap(void);
extern void DrawChroShop(void);
extern void AdMobView(int);
extern void DrawPopup(void);
extern void DrawUI(void);
extern void NetProc(void);
extern void DrawFormalMessage(void);
extern void DrawFormalMessage2(void);
extern void DrawNetNotice(void);
extern void DrawCursor(void);
extern int GetNextState(void);
extern void DrawScreenFade(void);
extern void DrawCriticalNew(void);
extern void DrawSpecialPopup(void);
extern void WINE_Flush(void);
extern void SoundCall(void);
extern void AdmobFrontClearView(int);
extern void SetViewChange(int);
extern void SetEventChange(int, int);

void Main(void) {
    int kind;

    if (LoadMapFadeOut() != 0) {
        return;
    }
    if (nNetRequestDelay[3] != 0 && --nNetRequestDelay[3] == 0) {
        NetRequest(nNetRequestDelay[0], nNetRequestDelay[1], nNetRequestDelay[2]);
    }
    InitFrame();
    WINEsetVIew(1);
    switch (GetMenuStateVal(0)) {
    case 30:
        DrawAppfree();
        break;
    case 0:
        DrawLogo();
        break;
    case 1:
        DrawTitle();
        break;
    case 6:
        frame = NetProcessing ? frame : (frame >= FRAME_WRAP ? 0 : frame + 1);
        StateFrameGo();
        DrawTitleMenu();
        WINESetCursorTarget(-1, -1, 0);
        break;
    case 10:
        WINE_DrawImageFaster(&I_Title[0], GetHScreenSizeX() - I_Title[0].width / 2,
                             GetHScreenSizeY() - I_Title[0].height / 2, I_Title[0].width, I_Title[0].height,
                             0, 0, 0, ClearVal, getOffScreen());
        WINE_DrawImage24Fastest(&I_Title24[5], GetHScreenSizeX() - I_Title24[5].width / 2,
                                GetHScreenSizeY() - I_Title24[5].height / 2, getOffScreen());
        FillRectShiftAll(128);
        DrawOption();
        break;
    case 11:
        SelectBeffer(1);
        DecideRelPos();
        DrawMap(&cumap);
        SelectBeffer(0);
        DrawImageScale_MyInterpolation(&pOffScreenBuffer_Scoped, m_ScopeRate / 10, getOffScreen());
        if (GetPopup() == 0) {
            DrawBlurAll();
        }
        frame = NetProcessing ? frame : (frame >= FRAME_WRAP ? 0 : frame + 1);
        DrawMainBase(5);
        DrawOption();
        break;
    case 18:
        WINE_DrawImageFaster(&I_Title[0], GetHScreenSizeX() - I_Title[0].width / 2,
                             GetHScreenSizeY() - I_Title[0].height / 2, I_Title[0].width, I_Title[0].height,
                             0, 0, 0, ClearVal, getOffScreen());
        WINE_DrawImage24Fastest(&I_Title24[5], GetHScreenSizeX() - I_Title24[5].width / 2,
                                GetHScreenSizeY() - I_Title24[5].height / 2, getOffScreen());
        FillRectShiftAll(128);
        DrawUIEdit();
        break;
    case 19:
        SelectBeffer(1);
        DrawMap(&cumap);
        SelectBeffer(0);
        DrawImageScale_MyInterpolation(&pOffScreenBuffer_Scoped, m_ScopeRate / 10, getOffScreen());
        FillRectShiftAll(128);
        DrawUIEdit();
        break;
    case 3:
        SelectBeffer(1);
        frame = NetProcessing ? frame : (frame >= FRAME_WRAP ? 0 : frame + 1);
        StateFrameGo();
        DrawCharacterSelect();
        WINESetCursor(0, 0, 0);
        SelectBeffer(0);
        DrawImageScale_MyInterpolation(&pOffScreenBuffer_Scoped, m_ScopeRate / 10, getOffScreen());
        DrawDescript(11, 2);
        break;
    case 7:
        SelectBeffer(1);
        if (GetPopup() == 0) {
            if (Xion.record.event != -1) {
                LoadEvent(Xion.record.event);
                Xion.record.event = -1;
            } else {
                RunEvent();
            }
            OperateEnemyTown();
            if (DESet.record.mainMenu == 0 && DESet.record.npcMenu == 0 && DESet.record.strenthenOpen == 0 &&
                DESet.record.magicGiveOpen == 0) {
                StateFrameGo();
                WINESetCursorTarget(-1, -1, 0);
            }
        } else {
            DrawMap(&cumap);
            SelectBeffer(0);
            DrawImageScale_MyInterpolation(&pOffScreenBuffer_Scoped, m_ScopeRate / 10, getOffScreen());
        }
        break;
    case 2:
        if (Xion.record.extreme == 0 && Xion.record.extremePromptHandled == 0 && gEntity.entities[0].level > 249 &&
            gPopup[0] == 0 && CanSave() == 0 && MenuState.records[0].frame > 5) {
            CallPopup(230, 1, 0);
        }
        SelectBeffer(1);
        if (GetPopup() == 0) {
            FrameGoEntitys();
            DecideRelPos();
            frame = NetProcessing ? frame : (frame >= FRAME_WRAP ? 0 : frame + 1);
            effsetframe = NetProcessing ? effsetframe
                                              : (effsetframe >= FRAME_WRAP ? 0 : effsetframe + 1);
            StateFrameGo();
        }
        WINESetCursorTarget(-1, -1, 0);
        DrawMap(&cumap);
        DrawEffectSets();
        SelectBeffer(0);
        DrawImageScale_MyInterpolation(&pOffScreenBuffer_Scoped, m_ScopeRate / 10, getOffScreen());
        DrawEntityInfoScaled();
        if (GetStateFrame(0) > 5 && GetPopup() == 0) {
            MapMoveCheck(0);
            CheckSysEventPosition();
        }
        break;
    case 16:
        SelectBeffer(1);
        frame = NetProcessing ? frame : (frame >= FRAME_WRAP ? 0 : frame + 1);
        if (subframe <= 20) {
            subframe = NetProcessing ? subframe : subframe + 1;
        }
        if (subframe < 20) {
            if (subframe % 5 == 0) {
                FrameGoEntitys();
            }
        } else if (subframe == 20) {
            SetAIState(0, 3);
        } else {
            EntityStateFrameGo(0);
        }
        DrawMap(&cumap);
        FillRectShiftAll(subframe * 5);
        SelectBeffer(0);
        DrawImageScale_MyInterpolation(&pOffScreenBuffer_Scoped, m_ScopeRate / 10, getOffScreen());
        DrawXionDead();
        break;
    case 9:
        SelectBeffer(1);
        DrawMap(&cumap);
        SelectBeffer(0);
        DrawImageScale_MyInterpolation(&pOffScreenBuffer_Scoped, m_ScopeRate / 10, getOffScreen());
        if (GetPopup() == 0) {
            DrawBlurAll();
        }
        frame = NetProcessing ? frame : (frame >= FRAME_WRAP ? 0 : frame + 1);
        StateFrameGo();
        DrawMainMenu();
        break;
    case 12:
        SelectBeffer(1);
        subframe = NetProcessing ? subframe : (subframe >= FRAME_WRAP ? 0 : subframe + 1);
        DrawMap(&cumap);
        SelectBeffer(0);
        DrawImageScale_MyInterpolation(&pOffScreenBuffer_Scoped, m_ScopeRate / 10, getOffScreen());
        if (GetPopup() == 0) {
            DrawBlurAll();
        }
        DrawNPCMenu();
        break;
    case 22:
        SelectBeffer(1);
        DrawMap(&cumap);
        SelectBeffer(0);
        DrawImageScale_MyInterpolation(&pOffScreenBuffer_Scoped, m_ScopeRate / 10, getOffScreen());
        frame = NetProcessing ? frame : (frame >= FRAME_WRAP ? 0 : frame + 1);
        DrawStrenthen();
        break;
    case 21:
        SelectBeffer(1);
        DrawMap(&cumap);
        SelectBeffer(0);
        DrawImageScale_MyInterpolation(&pOffScreenBuffer_Scoped, m_ScopeRate / 10, getOffScreen());
        frame = NetProcessing ? frame : (frame >= FRAME_WRAP ? 0 : frame + 1);
        DrawMagicGive();
        break;
    case 13:
        SelectBeffer(1);
        DrawMap(&cumap);
        SelectBeffer(0);
        DrawImageScale_MyInterpolation(&pOffScreenBuffer_Scoped, m_ScopeRate / 10, getOffScreen());
        if (GetPopup() == 0) {
            DrawBlurAll();
        }
        frame = NetProcessing ? frame : (frame >= FRAME_WRAP ? 0 : frame + 1);
        StateFrameGo();
        DrawSubWayMap();
        break;
    case 14:
        SelectBeffer(1);
        DrawMap(&cumap);
        SelectBeffer(0);
        DrawImageScale_MyInterpolation(&pOffScreenBuffer_Scoped, m_ScopeRate / 10, getOffScreen());
        frame = NetProcessing ? frame : (frame >= FRAME_WRAP ? 0 : frame + 1);
        StateFrameGo();
        DrawWorldMap();
        break;
    case 15:
        SelectBeffer(1);
        DrawMap(&cumap);
        SelectBeffer(0);
        DrawImageScale_MyInterpolation(&pOffScreenBuffer_Scoped, m_ScopeRate / 10, getOffScreen());
        frame = NetProcessing ? frame : (frame >= FRAME_WRAP ? 0 : frame + 1);
        StateFrameGo();
        DrawDungeonMap();
        break;
    case 20:
        SelectBeffer(1);
        DrawMap(&cumap);
        SelectBeffer(0);
        DrawImageScale_MyInterpolation(&pOffScreenBuffer_Scoped, m_ScopeRate / 10, getOffScreen());
        DrawChroShop();
        break;
    }
    if (GetMenuStateVal(0) != 6) {
        AdMobView(0);
    }
    if (GetPopup() != 0) {
        DrawPopup();
    }
    DrawUI();
    if (NetProcessing) {
        NetProc();
    }
    DrawFormalMessage();
    DrawFormalMessage2();
    if (GetPopup() == 0) {
        DrawNetNotice();
    }
    DrawCursor();
    GetNextState();
    DrawScreenFade();
    DrawCriticalNew();
    if (GetPopup() == 0 && nSViewFlag == 1) {
        DrawSpecialPopup();
    }
    WINE_Flush();
    SoundCall();
    if (nAdViewKind == 1 || nAdViewKind == 2) {
        kind = 0;
        if (nAdViewVal_Save > 0 && gEntity.entities[0].level > 5) {
            nAdViewVal_Save = 0;
            kind = 1;
        }
        if (nAdViewVal_Dungeon > 4) {
            nAdViewVal_Dungeon = 0;
            kind = 2;
        }
        if (nAdViewVal_Common > 0) {
            nAdViewVal_Common = 0;
            kind = 1;
        }
        if (nAdViewVal_Quest > 5) {
            if (cumap.kind == 0) {
                nAdViewVal_Quest = 0;
                kind = 2;
            } else {
                nAdViewVal_Quest = 5;
            }
        }
        if (kind != 0) {
            AdmobFrontClearView(kind - 1);
        }
    }
    if (nViewFlag == 1) {
        SetViewChange(nViewVal);
        nViewFlag = 0;
    }
    if (nEventFlag == 1) {
        SetEventChange(nEventVal, nEventVal_D);
        nEventFlag = 0;
    }
}
