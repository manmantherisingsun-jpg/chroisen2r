#include "../include/image.h"
#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/menu-state.h"
#include "../include/item-tables.h"
#include "../include/skill.h"
#include "../include/player.h"
#include "../include/popup.h"
#include "../include/frame-buffer.h"




#ifndef C2R_PORT
extern void *memset(void *, int, unsigned);
#endif
extern void FreeSkill(int), FreeShortCutIcon(void);

/* ResetSkill 0x95d24, 188 bytes */
void ResetSkill(void) {
    int group = 0;
    do {
        unsigned count = gSkillCount[group];
        if (count) {
            int slot;
            for (slot = 0; slot < (int)count; slot++) {
                unsigned char *player = Xion.bytes;
                unsigned char *level = &pSkill.groups[group][slot].level;
                /* An integer load address retains the original spill order. */
                *(unsigned short *)(player + 0x8752) =
                    (unsigned short)*level + *(short *)((intptr_t)player + 0x8752);
                *level = 0;
                if (group == 3) player[0x880b]++;
            }
        }
        group++;
    } while (group != 4);
    memset(Xion.bytes + 0x8780, 0, 10);
    FreeSkill(3);
    memset(ShortCutInfoKind, 0, 10);
    FreeShortCutIcon();
}

extern int GetScreenSizeX(void), GetScreenSizeY(void);
extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern void WINESetCursor(int, int, int);
extern void SetTouchArea(int, int, int, int, int, int), SetMenuStateVal(int, int);
extern void WINE_FillRect(int, int, short, short, int, int, void *);
extern void WINE_DrawImage(void *, int, int, int, short, int, int, int, int, int, int, void *);
extern int  frame;
extern Image24 I_Logo[];

/* DrawAppfree 0x80bb4, 248 bytes */
void DrawAppfree(void) {
    WINESetCursor(0, 0, 0);
    int w = GetScreenSizeX(), h = GetScreenSizeY();
    void *screen = getOffScreen();
    WINE_FillRect(0, 0, w, h, 0xffdf, 255, screen);
    w = GetScreenSizeX();
    h = GetScreenSizeY();
    SetTouchArea(0, 0, w, h, 0, 0);
    if (frame <= 39) {
        int x = GetHScreenSizeX() - I_Logo[5].width / 2;
        /* The integer view keeps the height load in the original register. */
        unsigned short *logoHeight = (unsigned short *)((intptr_t)I_Logo + 5 * sizeof(Image24) + __builtin_offsetof(Image24, unsignedHeight));
        unsigned short ih;
        int y = GetHScreenSizeY();
        ih = *logoHeight;
        int iw = I_Logo[5].width;
        int color = ClearVal;
        screen = getOffScreen();
        WINE_DrawImage(&I_Logo[5], x, y - (short)ih / 2 + 110, iw, ih,
                       0, 0, 0, 200, 32, color, screen);
        frame++;
    } else {
        SetMenuStateVal(0, 0);
        frame = 0;
    }
}

extern void CallPopup(int kind, int first, int second);
extern void ClosePopup(void);

/* KeyExtreamModeCall1 0x23608, 52 bytes */
void KeyExtreamModeCall1(int key) {
    switch (key) {
    case -5:
        CallPopup(231, 1, 0);
        ClosePopup();
        break;
    case -4:
    case -3:
        PopupState.values[0] ^= 1;
        break;
    }
}

extern void KeyCellAuctionSetGold(int);

/* TouchCellAuctionSetGold 0x6fabc, 32 bytes */
void TouchCellAuctionSetGold(int area) {
    if ((unsigned)area <= 9) {
        KeyCellAuctionSetGold(area + 48);
        return;
    }
    if (area == 10)
        KeyCellAuctionSetGold(-16);
    else if (area == 11)
        KeyCellAuctionSetGold(-5);
}
