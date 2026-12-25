#include "../include/audio-state.h"
#include "../include/popup.h"
#include "../include/menu.h"
#include "../include/options.h"
#include "../include/menu-globals.h"
#include "../include/runtime-globals.h"
/* Original state helpers, 0x158e0, 0x15990,
   0x29098..0x290b8, 0x2911c..0x2927c. */



/* GetMaxSaveDataSlot 0x158c4, 28 bytes */
int GetMaxSaveDataSlot(void) { int result = 4; if (MyOption.bytes[0x6c]) result = 6; return result; }
/* IsSealedSaveDataSlot 0x158e0, 24 bytes */
int IsSealedSaveDataSlot(unsigned slot) { return (MyOption.bytes[0x72] >> slot) & 1; }
/* GetPopup 0x15990, 16 bytes */
unsigned GetPopup(void) { return gPopup[0]; }
/* pauseClet 0x29098, 16 bytes */
void pauseClet(void) { Pause = 1; }
/* resumeClet 0x290a8, 16 bytes */
void resumeClet(void) { Pause = 2; }
/* destroyClet 0x290b8, 2 bytes */
void destroyClet(void) {}
/* GetStateFrame 0x2911c, 20 bytes */
int GetStateFrame(int slot) { return MenuState.records[slot].frame; }
/* SetMenuStateVal2 0x29130, 20 bytes */
void SetMenuStateVal2(int value, int slot) { MenuState.records[slot].selection = value; }
/* GetMenuStateVal 0x29144, 20 bytes */
int GetMenuStateVal(int slot) { return MenuState.records[slot].value; }
/* GetMenuStateVal2 0x29258, 20 bytes */
int GetMenuStateVal2(int slot) { return MenuState.records[slot].selection; }
/* GetMenuStateDepth 0x2926c, 16 bytes */
int GetMenuStateDepth(void) { return MenuStateDepth; }

/* SetNextState; SetInverseState. */


/* SetNextState 0x2927c, 44 bytes */
void SetNextState(int menu, int depth, int ticks, int fade) {
    NextState.ticks = ticks; NextState.menu = menu;
    NextStateDepth = depth; NextStateFadeEffect = fade;
}
/* SetInverseState 0x292a8, 48 bytes */
void SetInverseState(int menu, int depth, int ticks) {
    InverseState[0] = menu; InverseState[2] = ticks;
    InverseStateDepth = depth; MenuState.records[depth].frame = ticks;
}

/* StateFrameGo. Each delayed slot consumes one inverse tick. */
/* StateFrameGo 0x290e0, 60 bytes */
void StateFrameGo(void) {
    int inverse = InverseState[2];
    int slot;
    for (slot = 0; slot != 10; slot++) {
        if (MenuState.records[slot].frame < 10) {
            if (inverse > 0) { MenuState.records[slot].frame--; inverse--; }
            else MenuState.records[slot].frame++;
        }
    }
    InverseState[2] = inverse;
}
