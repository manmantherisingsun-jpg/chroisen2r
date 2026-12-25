#include "../include/input-globals.h"
#include "../include/input-state.h"
#include "../include/network-state.h"
#include "../include/description-state.h"

extern int GetMenuStateVal(int);
extern void EditTouchAreaEx(int, int, int, int);
extern void InputDirect(int, int);
extern signed char GetTouchAreaNewEx(int x, int y);
extern signed char GetTouchAreaEx(int x, int y);

/* Touch_Release (0x8664c): commit editing and description dragging on release. */
void Touch_Release(int x, int y) {
    int menu = GetMenuStateVal(0);
    if (menu == 18 || GetMenuStateVal(0) == 19) {
        if (EditingUI != -1) {
            EditTouchAreaEx(EditingUI, EditingUIPos[0] - x,
                            EditingUIPos[1] - y, 0);
            EditingUIPos[0] = 0;
            EditingUIPos[1] = 0;
            EditingUI = -1;
            return;
        }
    }

    DpadPos[0] = 0;
    DpadPos[1] = 0;
    int slot = 0;
    do {
        if (TouchAreaReaction[slot] & 15) {
            TouchAreaReaction[slot] = 3;
        }
        slot++;
    } while (slot != 19);

    switch (GetTouchAreaNewEx(x, y)) {
    case 1:
        InputDirect(-1, -1);
        break;
    default:
        switch ((unsigned char)(GetTouchAreaEx(x, y) - 1)) {
        case 0: case 1: case 2: case 3: case 4: case 5: case 6:
        case 7: case 8: case 9: case 10: case 11: case 12:
        case 14: case 15: case 16:
            break;
        default:
            InputDirect(-1, -1);
            break;
        }
        break;
    }

    if (nAgreeState.signedValue >= 1 && nAgreeTouchPos[0]) {
        int change = nAgreeTouchPos[2];
        nAgreeScrollNext = change;
        DescriptionState *description = &Descript;
        if (change >= 0) {
            int lines = description->lines;
            int limit = lines - 15;
            unsigned short *position = description->position;
            if (limit > *position + change) {
                *position += change;
            } else {
                *position = lines - 16;
            }
        } else {
            unsigned short *position = description->position;
            int value = *position + change;
            if (value > 0) {
                *position = value;
            } else {
                *position = 0;
            }
        }
        nAgreeScrollNext = 0;
        nAgreeTouchPos[0] = 0;
        nAgreeTouchPos[1] = 0;
        nAgreeTouchPos[2] = 0;
    }
}
