#include "../include/dungeon.h"
#include "../include/player.h"
#include "../include/popup.h"

extern unsigned char TwoSquare(int);
extern int NetOK(int);
extern void CallPopup(int kind, int first, int second);
extern void CallPopupFirst(int, int, int);
extern void ClosePopup(void), XionNotIn(void), UnSetDungeon(void);

/* KeyDungeonInPopup 0x2cae0, 232 bytes */
void KeyDungeonInPopup(int key) {
    switch (key) {
    case -5: {
        unsigned char flags = MyDungeon.flags;
        int *selection = PopupState.values;
        unsigned char bit = TwoSquare(*selection);
        if (!(flags & bit) && *selection < 3) {
            CallPopupFirst(95, 49, 0);
        } else {
            switch (*selection) {
            case 0:
                CallPopupFirst(41, 0, 0);
                break;
            case 1:
                if (NetOK(6)) {
                    CallPopupFirst(69, 0, 0);
                }
                break;
            case 2:
                if (NetOK(7)) {
                    if (Xion.record.rebirth) {
                        CallPopupFirst(70, 0, 0);
                    } else {
                        ClosePopup();
                        XionNotIn();
                        UnSetDungeon();
                        CallPopup(72, 0, 0);
                    }
                }
                break;
            case 3:
                ClosePopup();
                XionNotIn();
                UnSetDungeon();
            }
        }
        break;
    }
    case -2:
        PopupState.values[0]++;
        if (PopupState.values[0] > 3) {
            PopupState.values[0] = 0;
        }
        break;
    case -1:
        PopupState.values[0]--;
        if (PopupState.values[0] < 0) {
            PopupState.values[0] = 3;
        }
        break;
    case -16:
        ClosePopup();
        XionNotIn();
        UnSetDungeon();
        break;
    }
}
