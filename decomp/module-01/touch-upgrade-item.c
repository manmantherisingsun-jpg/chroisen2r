#include "../include/port-integer.h"
#include "../include/item-banks.h"
#include "../include/item-tables.h"
#include "../include/selected-items.h"
#include "../include/options.h"
#include "../include/player.h"
#include "../include/item-globals.h"
#include "../include/popup.h"


extern void KeyUpgradeItem(int), KeyPreFixReset(int), Endfusion(void);
extern int GetTouchArea(int x, int y), GetMenuStateVal(int), GetIdleSlotCount(void);
extern void TouchUIPosDefaultSet(int, int), TouchUIPosL2R(void), SetMenuStateVal(int, int);
extern void SetTempSavedItem(int, int, int), GetpItem(void *, int), ClosePopup(void);

/* KeyFusion2 0x159a0, 116 bytes */
void KeyFusion2(int key) {
    switch (key) {
    case -16: Endfusion(); break;
    case -5:
        if (!PopupFrame.value) {
            if (!PopupState.values[0]) { PopupFrame.value = 1; return; }
        } else if (PopupFrame.value < 35) return;
        Endfusion(); break;
    case -4: case -3: PopupState.values[0] ^= 1; break;
    case 35: Xion.bytes[0x8805] ^= 1;
    }
}

/* KeyQuestPrizeSelectItem 0x1b798, 124 bytes */
void KeyQuestPrizeSelectItem(int key) {
    switch (key) {
    case -3:
        if (PopupState.values[0] > 0) --PopupState.values[0];
        break;
    case -4:
        if (PopupState.values[0] + 1 < PopupState.values[1]) ++PopupState.values[0];
        break;
    case -5:
        if (GetIdleSlotCount() < 1) {
            unsigned char *item = (unsigned char *)SelectItem.records + PopupState.values[0] * 0x114;
            item = (unsigned char *)((uintptr_t)item + 0x100);
            SetTempSavedItem(item[4], item[6], 1);
        } else GetpItem((unsigned char *)SelectItem.records + PopupState.values[0] * 0x114, 0);
        ClosePopup();
    }
}

/* TouchUIEdit 0x20c84, 120 bytes */
void TouchUIEdit(int x, int y) {
    unsigned char value, side;
    switch (GetTouchArea(x, y)) {
    case 0:
        side = MyOption.bytes[0x6f] ^ 1;
        MyOption.bytes[0x6f] = side;
        value = MyOption.bytes[0x70];
        goto apply;
    case 1: value = 0; goto side;
    case 2: value = 1;
    side:
        side = MyOption.bytes[0x6f];
        MyOption.bytes[0x70] = value;
    apply: TouchUIPosDefaultSet(value, side); break;
    case 3: TouchUIPosL2R(); break;
    case 4: SetMenuStateVal(GetMenuStateVal(0) == 18 ? 10 : 11, 0);
    }
}

/* TouchUpgradeItem 0x531d4, 112 bytes */
void TouchUpgradeItem(int key) {
    if (LoadItemCount + 5 < key) return;
    int row = PopupState.values[1] * -5;
    if (row + PopupState.values[0] == key - 6) KeyUpgradeItem(-5);
    else {
        int index = key - 6 + PopupState.values[1] * 5;
        PopupState.values[0] = index;
        pSelectedItem.items[0] = &Xion.record.items[TargetItemNumber[row + index]];
    }
}

/* TouchPreFixReset 0x547f0, 112 bytes */
void TouchPreFixReset(int key) {
    if (LoadItemCount + 5 < key) return;
    int row = PopupState.values[1] * -5;
    if (row + PopupState.values[0] == key) KeyPreFixReset(-5);
    else {
        int index = key + PopupState.values[1] * 5;
        PopupState.values[0] = index;
        pSelectedItem.items[0] = &Xion.record.items[TargetItemNumber[row + index]];
    }
}
