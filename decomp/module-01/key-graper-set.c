#include "../include/player.h"
#include "../include/popup.h"

extern void FreeOptionImage(void), ClosePopup(void);

/* KeyGraperSet 0x27a48, 192 bytes: option popup keys; values[0] is the
   selected row, rows 0..2 cycle Xion's three pickup (graper) settings. */
void KeyGraperSet(int key) {
    int row;
    switch (key) {
    case -1:
        if (PopupState.values[0] > 0)
            PopupState.values[0]--;
        else
            PopupState.values[0] = 3;
        break;
    case -2:
        PopupState.values[0]++;
        if (PopupState.values[0] == 4)
            PopupState.values[0] = 0;
        break;
    case -3:
        row = PopupState.values[0];
        if (row < 3) {
            if (Xion.record.graper[row])
                Xion.record.graper[row]--;
            else if (row < 1)
                Xion.record.graper[row] = 5;
            else
                Xion.record.graper[row] = 7;
        }
        break;
    case -4:
        row = PopupState.values[0];
        if (row < 3) {
            Xion.record.graper[row]++;
            if (row < 1) {
                if (Xion.record.graper[row] == 6)
                    Xion.record.graper[row] = 0;
            } else if (Xion.record.graper[row] == 8)
                Xion.record.graper[row] = 0;
        }
        break;
    case -16:
    case -5:
        FreeOptionImage();
        ClosePopup();
        break;
    }
}
