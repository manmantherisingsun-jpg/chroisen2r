#include "../include/menu-state.h"
#include "../include/input-state.h"
#include "../include/menu.h"
#include "../include/player.h"
/* Menu state changes and descendant reset. */






extern int LoadingStateChanging(int, int, int);
extern void SetSound(unsigned char value);

/* SetMenuStateVal 0x2a1e8, 200 bytes */
void SetMenuStateVal(int value, int depth) {
    int changed;
    if (value == 2) {
        if (Xion.record.extreme) {
            nViewVal = 11;
        } else if (Xion.record.rebirth) {
            nViewVal = 10;
        } else {
            nViewVal = 9;
        }
        nViewFlag = 1;
    }
    changed = LoadingStateChanging(depth, MenuState.records[depth].value, value);
    if (changed < 0) {
        return;
    }
    if (value != -1) {
        MenuState.records[depth].value = value;
    }
    if (IOProcessing == 1) {
        SetSound(140);
    }
    MenuState.records[depth].frame = 0;
    if (changed == 1) {
        MenuStateDepth = depth;
        for (depth++; depth < 10; depth++) {
            MenuState.records[depth].value = 0;
            MenuState.records[depth].selection = 0;
        }
    }
}
