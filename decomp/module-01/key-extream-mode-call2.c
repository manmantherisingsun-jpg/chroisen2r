#include "../include/event-state.h"
#include "../include/player.h"
#include "../include/popup.h"





extern void ClosePopup(void);
extern void CallPopup(int kind, int first, int second);
extern void CheckAchieve(int kind, int value);

/* KeyExtreamModeCall2 0x23ad4, 188 bytes */
void KeyExtreamModeCall2(int key)
{
    switch (key) {
    case -5:
        if (PopupState.values[0] == 0) {
            Xion.record.extreme = 1;
            Xion.record.extremePoints = 1;
            Xion.record.rebirthLevel = 250;
            if (Xion.record.rebirth == 0) {
                Xion.record.rebirth = 1;
            }
            Xion.record.extremePromptHandled = 1;
            gPopup[0] = 0;
            ClosePopup();
            CallPopup(95, 34, 0);
            nEventVal = 52;
            nEventVal_D = 0;
            nEventFlag = 1;
            CheckAchieve(1, 2);
        } else {
            Xion.record.extremePromptHandled = 1;
            gPopup[0] = 0;
        }
        break;
    case -4:
    case -3:
        PopupState.values[0] ^= 1;
        break;
    }
}
