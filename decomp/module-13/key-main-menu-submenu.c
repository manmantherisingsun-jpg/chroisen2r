#include "../include/event-state.h"
#include "../include/menu-state.h"
#include "../include/menu.h"
#include "../include/primitive.h"

extern int GetMenuStateDepth(void), GetMenuStateVal(int), NetOK(int), CanSave(void);
extern int SetValENCODE(int *, int);
extern void SetMenuStateVal(int, int), EndMainMenu(void), SetChroShopItemDetailData(int);
extern int SaveData(int slot);
extern void NetRequest(int, int, int), LoadOptionImage(void);
extern void CallPopup(int kind, int first, int second);
extern void FreeInfo(void), LoadInfo(int);

/* KeyMainMenuSubmenu 0x62718, 676 bytes */
/* Navigate the main-menu grid, its actions and the information pages. */
void KeyMainMenuSubmenu(int key)
{
    int depth = GetMenuStateDepth();
    int selected;
    int next;
    switch (depth) {
    case 2:
        switch (key) {
        case -16:
            SetMenuStateVal(-1, 1);
            break;
        case -2:
            selected = GetMenuStateVal(2);
            next = selected + 2;
            if (next > 6) {
                next = selected - 6;
                if (next < 0) next = selected - 4;
            }
            SetMenuStateVal(next, 2);
            break;
        case -1:
            selected = GetMenuStateVal(2);
            next = selected - 2;
            if (next < 0) {
                next = selected + 6;
                if (next > 6) next = selected + 4;
            }
            SetMenuStateVal(next, 2);
            break;
        case -4:
        case -3:
            next = GetMenuStateVal(2) ^ 1;
            if (next > 6) next = 6;
            SetMenuStateVal(next, 2);
            break;
        case -5:
            switch (GetMenuStateVal(2)) {
            case 0:
                SetMenuStateVal(-1, 1);
                EndMainMenu();
                break;
            case 1:
                if (NetOK(4)) {
                    switch (CanSave()) {
                    case 1:
                        CallPopup(95, 16, 0);
                        break;
                    case 2:
                        CallPopup(95, 17, 0);
                        break;
                    case 3:
                        CallPopup(95, 18, 0);
                        break;
                    default:
                        SetMenuStateVal(20, 0);
                        SetChroShopItemDetailData(0);
                        SetMenuStateVal(0, 1);
                        SetMenuStateVal(0, 2);
                        MyCHROKey = SetValENCODE(&MyCHRO, 0);
                        NetRequest(4, 0, 0);
                        nViewVal = 4;
                        nViewFlag = 1;
                        nEventVal = 0;
                        nEventVal_D = 0;
                        nEventFlag = 1;
                        break;
                    }
                }
                break;
            case 2:
                if (NetOK(4)) CallPopup(96, 0, 0);
                break;
            case 3:
                SetMenuStateVal(0, 3);
                LoadInfo(0);
                break;
            case 4:
                switch (CanSave()) {
                case 1:
                    CallPopup(95, 19, 0);
                    break;
                case 2:
                    CallPopup(95, 20, 0);
                    break;
                case 3:
                    CallPopup(95, 21, 0);
                    break;
                default:
                    SaveData(SelectedSaveSlot);
                    CallPopup(3, 0, 0);
                    break;
                }
                break;
            case 5:
                LoadOptionImage();
                SetMenuStateVal(11, 0);
                break;
            case 6:
                CallPopup(18, 1, 0);
                break;
            }
            break;
        }
        break;
    case 3:
        if (GetMenuStateVal(2) == 3) {
            switch (key) {
            case -16:
                SetMenuStateVal(-1, 2);
                FreeInfo();
                break;
            case -4:
                next = GetMenuStateVal(3) + 1;
                if (next > 17) next = 0;
                SetMenuStateVal(next, 3);
                FreeInfo();
                LoadInfo(next);
                break;
            case -3:
                next = GetMenuStateVal(3) - 1;
                if (next < 0) next = 17;
                SetMenuStateVal(next, 3);
                FreeInfo();
                LoadInfo(next);
                break;
            case -2:
                MenuState.records[3].selection++;
                break;
            case -1:
                MenuState.records[3].selection--;
                break;
            }
        } else {
            switch (key) {
            case -16:
                SetMenuStateVal(-1, 2);
                break;
            case -4:
                SetMenuStateVal(GetMenuStateVal(3) < 6 ? GetMenuStateVal(3) + 1 : 0, 3);
                break;
            case -3:
                SetMenuStateVal(GetMenuStateVal(3) > 0 ? GetMenuStateVal(3) - 1 : 6, 3);
                break;
            }
        }
        break;
    }
}
