#include "../include/menu-state.h"
#include "../include/quest.h"
#include "../include/popup.h"
/* KeyBossAlert -- handle the three choices in the boss warning popup. */

_Static_assert(sizeof(QuestRecord) == 528, "guest quest stride");



extern int SaveData(int slot);
extern void ClosePopup(void), MapMoveCheck(int), XionNotIn(void);

/* KeyBossAlert 0x7dcb4, 144 bytes */
void KeyBossAlert(int key) {
    switch (key) {
    case -2:
        PopupState.values[0]++;
        if (PopupState.values[0] > 2) {
            PopupState.values[0] = 0;
        }
        break;
    case -1:
        PopupState.values[0]--;
        if (PopupState.values[0] < 0) {
            PopupState.values[0] = 2;
        }
        break;
    case -5:
        switch (PopupState.values[0]) {
        case 0:
            Quest.records[0].exitMap = 0;
            ClosePopup();
            SaveData(SelectedSaveSlot);
            MapMoveCheck(1);
            break;
        case 1:
            Quest.records[0].exitMap = 0;
            ClosePopup();
            MapMoveCheck(1);
            break;
        case 2:
            ClosePopup();
            XionNotIn();
            break;
        }
        break;
    }
}
