#include "../include/popup.h"

extern void ClosePopup(void);
extern void CallPopup(int kind, int first, int second);
/* KeyDungeonInfo 0x2c730, 80 bytes */
void KeyDungeonInfo(int key) {
    switch (key) {
    case - 5:
        {
            int page = PopupState.values[0];
            if (page == 1) {
                ClosePopup();
                CallPopup(200, 0, page);
            } else {
                ClosePopup();
            }
            break;
        }
    case - 4:
    case - 3:
        PopupState.values[0] ^= 1;
        break;
    case - 16:
        ClosePopup();
        break;
    }
}
