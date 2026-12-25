#include "../include/menu-state.h"
#include "../include/frame-buffer.h"
#include "../include/map.h"
#include "../include/graphics-state.h"
#include "../include/world-state.h"
#include "../include/options.h"
#include "../include/player.h"
#include "../include/popup.h"
#include "../include/graphics-globals.h"
#include "../include/menu-globals.h"
/* Leaves below . Guest declarations for ARM comparison. */
extern int DisplayInfo;





extern void App_Main(void);

extern int IsSealedSaveDataSlot(int slot);










/* ModeSearch 0x15448, 80 bytes */
void ModeSearch(void) {
    int display = DisplayInfo;
    unsigned char *mode = &LcdMode;
    int *clear = &ClearVal;
    int *clear2 = &ClearVal2;
    if (display == 16) {
        getOffScreen();
        *mode = 1;
    } else {
        *mode = 2;
    }
    *clear = 0xf81f;
    *clear2 = 0xfff7;
}

/* startClet 0x2a5b8, 84 bytes */
void startClet(void *screen, unsigned char **fields) {
    pt_screenbuffer.pointer = screen;
    m_ScreenBufferWidth = fields[0][0] + (fields[0][1] << 8);
    m_ScreenBufferHeight = fields[1][0] + (fields[1][1] << 8);
    m_Carrier = *(signed char *)fields[2];
    App_Main();
}

/* SetSealedSlotOpen 0x15930, 96 bytes */
void SetSealedSlotOpen(void) {
    int slots[6];
    int index = 0;
    do {
        slots[index] = IsSealedSaveDataSlot(index);
        index++;
    } while (index != 6);
    index = 0;
    do {
        if (!slots[index]) {
            OptionsRecord *option = &MyOption.record;
            slots[index] = 1;
            option->openSaveSlotMask = (unsigned char)(((slots[1] << 1) + (slots[2] << 2)) +
                slots[0] + (slots[3] << 3) + (slots[4] << 4) + (slots[5] << 5));
            return;
        }
        index++;
    } while (index != 6);
}

/* ClosePopup 0x15a2c, 96 bytes */
void ClosePopup(void) {
    int index = 1;
    do {
        gPopup[index - 1] = gPopup[index];
        PopupState.records[index - 1].first = PopupState.records[index].first;
        PopupState.records[index - 1].second = PopupState.records[index].second;
        PopupReadyFrame[index - 1] = PopupReadyFrame[index];
        index++;
    } while (index != 5);
    PopupState.records[4].first = 0;
    PopupState.records[4].second = 0;
    gPopup[4] = 0;
    PopupReadyFrame[4] = 0;
    PopupFrame.value = 0;
}

/* CallPopupFirst 0x15eb8, 100 bytes */
void CallPopupFirst(int kind, int first, int second) {
    int index = 4;
    do {
        gPopup[index] = gPopup[index - 1];
        PopupState.records[index].first = PopupState.records[index - 1].first;
        PopupState.records[index].second = PopupState.records[index - 1].second;
        PopupReadyFrame[index] = PopupReadyFrame[index - 1];
        index--;
    } while (index);
    gPopup[0] = (unsigned char)kind;
    PopupReadyFrame[0] = 0;
    PopupState.records[0].first = first;
    PopupState.records[0].second = second;
    PopupFrame.value = 0;
}

/* SetMapMovewithFade 0x294b4, 96 bytes */
void SetMapMovewithFade(int map, int a, int b, int c, int fade) {
    unsigned char masked;
    prevMapKind = cumap.kind;
    Xion.halves[0x43aa] = (unsigned short)map;
    masked = (unsigned char)fade;
    Xion.bytes[0x8824] = masked;
    Xion.bytes[0x8825] = masked;
    Xion.bytes[0x8826] = (unsigned char)a;
    Xion.bytes[0x8827] = (unsigned char)b;
    Xion.bytes[0x8828] = (unsigned char)c;
}
