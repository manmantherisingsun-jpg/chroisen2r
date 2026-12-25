#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <stdio.h>
#endif

#include "../include/event-state.h"
#include "../include/menu-state.h"
#include "../include/options.h"
#include "../include/text.h"
#include "../include/player.h"
#include "../include/popup.h"
#include "../include/audio-globals.h"
#include "../include/world-map.h"






extern int GetMenuStateVal(int), GetHScreenSizeX(void), GetHScreenSizeY(void);
extern void SetMenuStateVal(int, int), ClosePopup(void), SaveOption(void);
#ifndef C2R_PORT
extern int sprintf(char *, const char *, ...);
#endif
extern void CallPopup(int kind, int first, int second);
extern void MC_mdaPlay(char *, int, int), CheckAchieve(int, int);
extern void TrashItem(void *, int), QuestValCheck_UseItem(int, int), FreeOptionImage(void);

/* Keep music setup beyond the option check, preserving the original block layout. */
/* SoundPlay 0x19730, 172 bytes */
void SoundPlay(int sound, int loop) {
    intptr_t current;
    intptr_t option;
    if (!GetMenuStateVal(0)) return;
    current = (intptr_t)&Cu_BGM;
    if (sound < 100) goto music;
    *(unsigned char *)current = 255;
    option = (intptr_t)MyOption.bytes + 0x59;
check:
    if (!*(unsigned char *)option) return;
    SPTimer = 0;
    if (GetMenuStateVal(0)) goto play;
    return;
music: {
    unsigned char *last = &LastSound;
    option = (intptr_t)MyOption.bytes + 0x58;
    *(unsigned char *)current = *last = sound;
}
    goto check;
play:
    if (sound < 100) {
        if (lastbgm == sound) return;
        lastbgm = sound;
        *(unsigned char *)current = sound;
    }
    LastSound = sound;
    sprintf(TEMPchar.text, "%03ld", (long)sound);
    MC_mdaPlay(TEMPchar.text, loop, 0);
}
/* KeyDungeonMap 0x2b9f0, 176 bytes */
void KeyDungeonMap(int key) {
    switch (key) {
    case -5: {
        WMap.cellWidth = 100;
        WMap.cellHeight = 80;
        unsigned char tile = WMap.column;
        WMap.scrollX = tile * 100 - 30 - GetHScreenSizeX();
        int y = WMap.cellHeight;
        unsigned char tile2 = WMap.row;
        WMap.scrollY = y * tile2 - 30 - GetHScreenSizeY();
        break;
    }
    case 57:
        WMap.cellWidth += 5;
        WMap.cellHeight += 5;
        break;
    case 51:
        WMap.cellWidth -= 5;
        WMap.cellHeight -= 5;
        break;
    case 42: {
        int x = WMap.cellWidth; unsigned char tile = WMap.column;
        WMap.scrollX = x * tile - 30 - GetHScreenSizeX();
        x = WMap.cellHeight; tile = WMap.row;
        WMap.scrollY = x * tile - 30 - GetHScreenSizeY();
        SetMenuStateVal(2, 0);
        break;
    }
    }
}
/* KeyExtreamModeCall2 0x23ad4, 188 bytes */
void KeyExtreamModeCall2(int key) {
    if (key == -5) {
        unsigned char *popup = gPopup;
        unsigned char *xion = Xion.bytes;
        if (!PopupState.values[0]) {
            xion[0x8809] = 1; xion[0x880b] = 1; xion[0x881c] = 250;
            if (!xion[0x881b]) xion[0x881b] = 1;
            xion[0x880a] = 1; *popup = 0;
            ClosePopup(); CallPopup(95, 34, 0);
            nEventVal = 52; nEventVal_D = 0; nEventFlag = 1;
            CheckAchieve(1, 2);
        } else { xion[0x880a] = 1; *popup = 0; }
    } else if (key > -6 && key < -2) PopupState.values[0] ^= 1;
}
/* KeyUseBag 0x55890, 188 bytes */
void KeyUseBag(int key) {
    switch (key) {
    case -16:
        ClosePopup();
        break;
    case -4: {
        int value = PopupState.values[0] + 1;
        if (value > 4) value = 0;
        PopupState.values[0] = value;
        break;
    }
    case -3: {
        int value;
        if (PopupState.values[0] > 0) value = PopupState.values[0] - 1;
        else value = 4;
        PopupState.values[0] = value;
        break;
    }
    case -5: {
        unsigned char *xion = Xion.bytes;
        int offset = PopupState.values[1] * 0x114;
        unsigned char *item = xion + offset;
        unsigned char *bag = xion + PopupState.values[0] + 0x87f8;
        if (bag[5] < *(unsigned short *)(item + 0x36)) {
            ClosePopup(); CallPopup(30, bag[5], *(unsigned short *)(item + 0x36));
            bag[5] = *(unsigned short *)(item + 0x36);
            TrashItem(xion + offset + 0x30, 1);
            QuestValCheck_UseItem(item[0x134], item[0x136]);
        } else { ClosePopup(); CallPopup(29, 0, 0); }
        break;
    }
    }
}
/* KeyGraperSet 0x27a48, 192 bytes */
void KeyGraperSet(int key) {
    int value;
    unsigned char *graper;
    switch (key) {
    case -1: value = PopupState.values[0] < 1 ? 3 : PopupState.values[0] - 1;
    store: PopupState.values[0] = value;
        break;
    case -2: value = PopupState.values[0] + 1; if (value == 4) value = 0; goto store;
    case -3:
        value = PopupState.values[0];
        if (value < 3) {
            graper = Xion.bytes + value + 0x8838;
            if (!graper[3]) graper[3] = value < 1 ? 5 : 7;
            else --graper[3];
        }
        break;
    case -4:
        value = PopupState.values[0];
        if (value < 3) {
            graper = Xion.bytes + value + 0x8838;
            unsigned char next = graper[3] + 1;
            graper[3] = next;
            if (value < 1) { if (next != 6) break; }
            else if (next != 8) break;
            graper[3] = 0;
        }
        break;
    case -16: case -5: FreeOptionImage(); ClosePopup(); break;
    }
}
