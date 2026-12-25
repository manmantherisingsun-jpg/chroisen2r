#include "../include/item-tables.h"
#include "../include/selected-items.h"
#include "../include/options.h"
#include "../include/player.h"
#include "../include/item-globals.h"
#include "../include/popup.h"
extern short CursorTarget[3], Cursor[3];



extern void ClosePopup(void), SaveOption(void), NetRequest(int, int, int), KeyFusion(int);

/* WINESetCursorTarget 0x17078, 48 bytes */
void WINESetCursorTarget(int x, int y, int alpha) {
    if (x != -1) CursorTarget[0] = x;
    if (y != -1) CursorTarget[1] = y;
    if (alpha != -1) CursorTarget[2] = alpha;
}
/* KeySMSRequestion 0x20edc, 96 bytes */
void KeySMSRequestion(int key) {
    switch (key) {
    case -5:
        if (PopupState.values[0] == 0) { ClosePopup(); NetRequest(2, 0, 0); }
        else { MyOption.record.smsEventAnswered = 1; SaveOption(); ClosePopup(); }
        break;
    case -2: case -1: PopupState.values[0] ^= 1;
    }
}
/* TouchFusion 0x15dfc, 112 bytes */
void TouchFusion(int key) {
    if (LoadItemCount + 5 < key) return;
    {
        int row = PopupState.values[1] * -5;
        if (row + PopupState.values[0] == key - 6) KeyFusion(-5);
        else {
            int index = key - 6 + PopupState.values[1] * 5;
            PopupState.values[0] = index;
            pSelectedItem.items[1] = &Xion.record.items[TargetItemNumber[row + index]];
        }
    }
}
/* KeyAlzzaPopup 0x243d8, 112 bytes */
void KeyAlzzaPopup(int key) {
    switch (key) {
    case -5:
        if (PopupState.values[0] != 0) {
            if (PopupState.values[0] == 1) ClosePopup();
            else { MyOption.record.unk_94 = 1; SaveOption(); }
        }
        ClosePopup();
        break;
    case -1:
        if (PopupState.values[0] < 1) PopupState.values[0] = 2;
        else --PopupState.values[0];
        break;
    case -2:
        if (PopupState.values[0] >= 2) PopupState.values[0] = 0;
        else ++PopupState.values[0];
    }
}
