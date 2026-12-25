#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/effects.h"
#include "../include/world-map.h"
#include "../include/map.h"
#include "../include/menu-state.h"
#include "../include/file-state.h"
#include "../include/audio-state.h"
#include "../include/input-state.h"
#include "../include/input-globals.h"
#include "../include/menu.h"
#include "../include/options.h"
#include "../include/primitive.h"
#include "../include/player.h"
#include "../include/image.h"
#include "../include/stored-items.h"

/* Typed here instead of graphics-globals.h / runtime-globals.h, which declare these as byte blobs. */
extern int m_scale;
extern unsigned short ExColor;
extern Image24 I_XionScale, I_IconTemp;
extern unsigned char LastRunSkill[3];
extern int gLoadingPartsNumber[120];
extern short I_EffectNum[30];
extern unsigned char ScreenSizeType;
extern unsigned char ShortCutState[10];
extern unsigned char debugmode;
extern int GameTipFrame;
extern unsigned char GXGtag;
extern unsigned char NonVibe;
extern int frame;
extern int iFileDebug;

extern void ClosePopup(void), LoadBalance(void), InitParticle(void), LoadDerivative(void), LoadSetItemEff(void);
extern void LoadBossAIPattern(void), InitDerivative(void), LoadSuddenQuestData(void), InitEventDialog(int);
extern void SetSound(unsigned char value);
extern void setAlpha(int value);
extern void ModeSearch(void), InitWINE_RAND(int), LoadOption(void), LoadFont(void);
extern void LoadTitleNameVal(void), InitBlend(void), InitDropRate(void), WINESetBrightness(int), WideModeChange(void);
extern void LoadNPCkind(void), LoadEnemyKindA(void), LoadSysEV(void), LoadLogo(void), LoadDefaultUI(void);
extern void LoadTouchUI(void), InitEntityDatas(void), InitEntitys(void), LoadEffectSet(void);
extern int GetScreenSizeX(void), GetScreenSizeY(void), GetFileDebug(void);
extern void *MC_knlAlloc(unsigned);
#ifndef C2R_PORT
extern void *memset(void *, int, unsigned);
#endif

/* InitGame: one-time game start-up: reset the session state, allocate the scaled work images, load the
   static data tables and the UI. */
void InitGame(void) {
    int i;

    UsedMemory = 0;
    Pause = 0;
    m_scale = 2;
    Xion.record.unk_8806[0] = 0;
    DecideRelPosDelay = 0;
    CantDoubleKey = 0;
    NextState.ticks = -10;
    Xion.record.questAction = 0;
    Xion.record.cameraShake[0] = 0;
    Xion.record.cameraShake[1] = 0;
    Xion.record.cameraShake[2] = 0;
    Xion.record.rebirth = 0;
    Xion.record.rebirthLevel = 0;
    tempsaveditemcount = 0;
    ClosePopup();
    ExColor = 0;
    memset(&cumap, 0, sizeof(cumap));
    I_XionScale.width = I_XionScale.height = m_scale * 100;
    I_XionScale.pixels = MC_knlAlloc(20000 * m_scale * m_scale);
    EditingUI = -1;
    I_IconTemp.width = I_IconTemp.height = m_scale * 21;
    I_IconTemp.pixels = MC_knlAlloc(882 * m_scale * m_scale);
    LoadBalance();
    LastRunSkill[0] = 255;
    LastRunSkill[1] = 255;
    LastRunSkill[2] = 255;
    cumap.imageSets[0] = 255;
    cumap.imageSets[1] = 255;
    cumap.imageSets[2] = 255;
    cumap.imageSets[3] = 255;
    cumap.imageSets[4] = 255;
    cumap.imageSets[5] = 255;
    cumap.imageSets[6] = 255;
    cumap.imageSets[7] = 255;
    cumap.imageSets[8] = 255;
    for (i = 0; i < 120; i++) gLoadingPartsNumber[i] = -1;
    for (i = 0; i < 30; i++) I_EffectNum[i] = 10000;
    for (i = 0; i < 20; i++) EffSet.records[i].frame = 255;
    InitParticle();
    LoadDerivative();
    LoadSetItemEff();
    LoadBossAIPattern();
    InitDerivative();
    LoadSuddenQuestData();
    if (GetScreenSizeX() < GetScreenSizeY())
        ScreenSizeType = 0;
    else if (GetScreenSizeY() < 330)
        ScreenSizeType = 1;
    else if (GetScreenSizeY() < 450)
        ScreenSizeType = 2;
    else
        ScreenSizeType = 3;
    for (i = 0; i < 85; i++) InitEventDialog(i);
    memset(ShortCutState, 0, 10);
    SetSound(255);
    WMap.layer = 0;
    debugmode = 0;
    GameTipFrame = 0;
    GXGtag = 0;
    setAlpha(255);
    ModeSearch();
    InitWINE_RAND(0);
    LoadOption();
    LoadFont();
    LoadTitleNameVal();
    InitBlend();
    InitDropRate();
    WINESetBrightness(1 - MyOption.record.brightness);
    if (NonVibe == 1) MyOption.record.vibration = 0;
    if (MyOption.record.rotatedInput == 1) WideModeChange();
    LoadNPCkind();
    LoadEnemyKindA();
    LoadSysEV();
    LoadLogo();
    LoadDefaultUI();
    DpadPos[0] = 0;
    DpadPos[1] = 0;
    LoadTouchUI();
    InitEntityDatas();
    InitEntitys();
    LoadEffectSet();
    frame = 0;
    StopedSound = 255;
    iFileDebug = GetFileDebug();
}
