#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/item-state.h"
#include "../include/menu-state.h"
#include "../include/options.h"
#include "../include/language.h"
#include "../include/menu-globals.h"
#ifndef C2R_PORT
_Static_assert(sizeof(int) == 4 && sizeof(long) == 4 && sizeof(void *) == 4, "ARM32 matching widths");
#endif
/* LoadOption (0x20f58), called by InitGame to load and clamp saved options. */




extern intptr_t MC_fsOpen(const char *, int, int);
extern int GetLanguage(void), IsCorrectFilePointer(intptr_t ), IsSealedSaveDataSlot(int);
extern int MC_fsRead(intptr_t , void *, unsigned);
extern void MC_fsClose(intptr_t ), TouchUIPosDefaultSet(int, int), ChangeScope(unsigned char);
#ifndef C2R_PORT
extern void *memset(void *, int, unsigned);
#endif
void LoadOption(void) {
    intptr_t file = MC_fsOpen("option.dat", 1, 1);
    nLanguage = GetLanguage();
    if (!IsCorrectFilePointer(file)) {
        MyOption.record.gameSpeed = 2;
        MyOption.record.musicVolume = 3;
        MyOption.record.effectVolume = 3;
        MyOption.record.vibration = 1;
        MyOption.record.shakeScale = 3;
        if (nLanguage == 2) {
            MyOption.record.termsAccepted = 1;
        } else {
            MyOption.record.termsAccepted = 0;
        }
        MyOption.record.adViewEnabled = 1;
        MyOption.record.unk_5f = 1;
        MyOption.record.unk_63 = 0;
        MyOption.record.unk_64 = 0;
        MyOption.record.unk_65 = 1;
        MyOption.record.unk_66 = 0;
        MyOption.record.rotatedInput = 0;
        MyOption.record.smsEventAnswered = 0;
        MyOption.record.zoomLevel = 1;
        MyOption.record.brightness = 1;
        MyOption.record.padMode = 0;
        MyOption.record.rebirthUnlock = 0;
        MyOption.record.firstConnectionGiftDone = 0;
        MyOption.record.userInfoCreated = 0;
        MyOption.record.uiSide = 0;
        memset(MyOption.record.userId, 0, 16);
        MyOption.record.uiLayout = 0;
        MyOption.record.unk_71 = 0;
        MyOption.record.openSaveSlotMask = 19;
        MyOption.record.extraBags = 0;
        MyOption.record.unk_94 = 0;
        MyOption.record.grabberNoticeSeen = 0;
        TouchUIPosDefaultSet(0, 0);
    } else {
        memset(&MyOption.record, 0, 150);
        MC_fsRead(file, &MyOption.record, 150);
        if (MyOption.record.gameSpeed > 6) {
            MyOption.record.gameSpeed = 6;
        }
        if (MyOption.record.shakeScale > 3) {
            MyOption.record.shakeScale = 3;
        }
        if (MyOption.record.termsAccepted > 1) {
            MyOption.record.termsAccepted = 0;
        }
        if (MyOption.record.smsEventAnswered > 1) {
            MyOption.record.smsEventAnswered = 0;
        }
        if (MyOption.record.uiSide > 1) {
            MyOption.record.uiSide = 0;
        }
        if (MyOption.record.uiLayout > 1) {
            MyOption.record.uiLayout = 0;
        }
        if (MyOption.record.unk_71 > 1) {
            MyOption.record.unk_71 = 0;
        }
        if (!IsSealedSaveDataSlot(0)) {
            MyOption.record.openSaveSlotMask++;
        }
        if (!IsSealedSaveDataSlot(1)) {
            MyOption.record.openSaveSlotMask += 2;
        }
        if (!IsSealedSaveDataSlot(4)) {
            MyOption.record.openSaveSlotMask += 16;
        }
        MyOption.record.rotatedInput = 0;
    }
    ChangeScope(MyOption.record.zoomLevel);
    MyOption.record.rotatedInput = 0;
    MyOption.record.grabberNoticeSeen = 1;
    nSViewFlag = 1;
    MC_fsClose(file);
    nSecialPopupKind = -1;
    tCheckID = 0;
    tOverrapedID = 0;
    tBanedDI = 0;
    tIncorrectDI = 0;
    tIncorrectGold = 0;
    tPresentItemInputID = 0;
    tPresentGoldInput = 0;
    nInputKind = 0;
    nAdViewVal_Save = 0;
    nAdViewVal_Common = 0;
    nAdViewVal_Menu = 0;
    nAdViewVal_Dungeon = 0;
    nAdViewVal_Quest = 0;
    nAdViewVal_vp = 0;
    nAdViewVal_pv = 0;
}
