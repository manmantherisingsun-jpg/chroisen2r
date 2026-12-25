#include "../include/primitive.h"
#include "../include/menu-state.h"
#include "../include/event-state.h"
#include "../include/player.h"
#include "../include/options.h"
#include "../include/entity.h"

/* Save index records.
   */
typedef struct SaveSlot {
    unsigned long long timestamp;   /* 0: empty slot */
    unsigned char job;
    unsigned char unk_9;
    unsigned short level;
    unsigned unk_c;
} SaveSlot;

_Static_assert(sizeof(SaveSlot) == 16, "save index stride");

extern SaveSlot GameData[6];   /* 0x4c74f8, 96 bytes: local save slots */
extern SaveSlot NetData[4];    /* 0x4c7910, 64 bytes: server save slots */

enum {
    KEY_BACK = -16,
    KEY_SELECT = -5,
    KEY_LEFT = -4,
    KEY_RIGHT = -3,
    KEY_UP = -2,
    KEY_DOWN = -1,
    KEY_POUND = 35
};

extern int GetMenuStateDepth(void), GetMenuStateVal(int), GetMenuStateVal2(int);
extern void SetMenuStateVal(int value, int depth), SetMenuStateVal2(int value, int depth);
extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern void WINESetCursor(int, int, int);
extern int HasSaveData(void);
extern int GetMaxSaveDataSlot(void);
extern int IsSealedSaveDataSlot(int slot);
extern int setSaveDataindex(int server);
extern void NetRequest(int, int, int);
extern void CallPopup(int kind, int first, int second);
extern void FreeInfo(void), LoadInfo(int);
extern void FreeTitle(void), FreeOptionImage(void);
extern void LoadData(int slot);
extern void SetNextState(int, int, int, int);
extern void AdmobMainView(void);

/* KeyTitleMenu 0x84480, 1372 bytes: key handling of the title menu, slot lists and info pages. */
void KeyTitleMenu(int key)
{
    int next;
    int i;

    switch (GetMenuStateDepth()) {
    case 1:
        switch (GetMenuStateVal(1)) {
        case 0:
            switch (key) {
            case KEY_BACK:
                SetMenuStateVal(1, 0);
                break;
            case KEY_DOWN:
                SetMenuStateVal(3, 1);
                break;
            case KEY_SELECT:
                if (HasSaveData() != 0)
                    SetMenuStateVal(7, 1);
                else
                    SetMenuStateVal(6, 1);
                break;
            case KEY_UP:
                SetMenuStateVal(1, 1);
                break;
            }
            break;
        case 1:
            switch (key) {
            case KEY_SELECT:
                SetMenuStateVal(0, 2);
                LoadInfo(20);
                break;
            case KEY_BACK:
                SetMenuStateVal(1, 0);
                break;
            case KEY_UP:
                SetMenuStateVal(2, 1);
                break;
            case KEY_DOWN:
                SetMenuStateVal(0, 1);
                break;
            }
            break;
        case 2:
            switch (key) {
            case KEY_BACK:
                SetMenuStateVal(1, 0);
                break;
            case KEY_UP:
                SetMenuStateVal(3, 1);
                break;
            case KEY_DOWN:
                SetMenuStateVal(1, 1);
                break;
            case KEY_SELECT:
                WINESetCursor(GetHScreenSizeX() - 55, GetHScreenSizeY() - 105, 0);
                SetMenuStateVal(10, 0);
                SetMenuStateVal(0, 1);
                break;
            }
            break;
        case 3:
            switch (key) {
            case KEY_BACK:
                SetMenuStateVal(1, 0);
                break;
            case KEY_UP:
                SetMenuStateVal(0, 1);
                break;
            case KEY_DOWN:
                SetMenuStateVal(2, 1);
                break;
            case KEY_SELECT:
                SetMenuStateVal(0, 2);
                LoadInfo(0);
                break;
            }
            break;
        case 4:
            switch (key) {
            case KEY_SELECT:
                NetRequest(25, 0, 0);
                break;
            case KEY_BACK:
                SetMenuStateVal(1, 0);
                break;
            case KEY_UP:
                SetMenuStateVal(0, 1);
                break;
            case KEY_DOWN:
                SetMenuStateVal(3, 1);
                break;
            }
            break;
        case 5:
            switch (key) {
            case KEY_SELECT:
                CallPopup(99, 0, 0);
                break;
            case KEY_BACK:
                SetMenuStateVal(1, 0);
                break;
            case KEY_UP:
                SetMenuStateVal(0, 1);
                break;
            case KEY_DOWN:
                SetMenuStateVal(4, 1);
                break;
            }
            break;
        case 6:
            switch (key) {
            case KEY_SELECT:
                SetMenuStateVal(8, 1);
                SetMenuStateVal2(setSaveDataindex(0), 1);
                break;
            case KEY_BACK:
                SetMenuStateVal(0, 1);
                break;
            case KEY_UP:
            case KEY_DOWN:
                SetMenuStateVal(7, 1);
                break;
            }
            break;
        case 7:
            switch (key) {
            case KEY_SELECT:
                SetMenuStateVal(9, 1);
                SetMenuStateVal2(setSaveDataindex(1), 1);
                break;
            case KEY_BACK:
                SetMenuStateVal(0, 1);
                break;
            case KEY_UP:
            case KEY_DOWN:
                SetMenuStateVal(6, 1);
                break;
            }
            break;
        case 8:
            switch (key) {
            case KEY_SELECT:
                SelectedSaveSlot = GetMenuStateVal2(1);
                if (SelectedSaveSlot >= GetMaxSaveDataSlot()) {
                    CallPopup(95, 1, 0);
                } else if (IsSealedSaveDataSlot(SelectedSaveSlot) == 0) {
                    CallPopup(95, 39, 0);
                } else if (GameData[SelectedSaveSlot].timestamp != 0) {
                    CallPopup(2, 1, 0);
                } else {
                    SetMenuStateVal(3, 0);
                }
                break;
            case KEY_BACK:
                SetMenuStateVal(6, 1);
                break;
            case KEY_LEFT:
            case KEY_RIGHT:
                SetMenuStateVal2(GetMenuStateVal2(1) ^ 1, 1);
                break;
            case KEY_UP:
                SetMenuStateVal2((GetMenuStateVal2(1) + 2) % 6, 1);
                break;
            case KEY_DOWN:
                next = GetMenuStateVal2(1);
                if (next < 2)
                    next += 6;
                SetMenuStateVal2(next - 2, 1);
                break;
            case KEY_POUND:
                if (GameData[GetMenuStateVal2(1)].timestamp != 0)
                    CallPopup(1, 1, 0);
                break;
            }
            break;
        case 9:
            switch (key) {
            case KEY_LEFT:
            case KEY_RIGHT:
                SetMenuStateVal2(GetMenuStateVal2(1) ^ 1, 1);
                break;
            case KEY_UP:
                SetMenuStateVal2((GetMenuStateVal2(1) + 2) % 6, 1);
                break;
            case KEY_DOWN:
                next = GetMenuStateVal2(1);
                if (next < 2)
                    next += 6;
                SetMenuStateVal2(next - 2, 1);
                break;
            case KEY_SELECT:
                SelectedSaveSlot = GetMenuStateVal2(1);
                if (SelectedSaveSlot >= GetMaxSaveDataSlot()) {
                    CallPopup(95, 1, 0);
                } else if (IsSealedSaveDataSlot(SelectedSaveSlot) == 0) {
                    CallPopup(95, 39, 0);
                } else if (GameData[SelectedSaveSlot].timestamp == 0) {
                    CallPopup(42, 0, 0);
                } else {
                    FreeTitle();
                    FreeOptionImage();
                    LoadData(SelectedSaveSlot);
                    SetNextState(2, 0, 5, 1);
                    if (Xion.record.extreme != 0) {
                        nViewVal = 8;
                        nEventVal = 72;
                    } else if (Xion.record.rebirth != 0) {
                        nViewVal = 7;
                        nEventVal = 71;
                    } else {
                        nViewVal = 2;
                        nEventVal = 70;
                    }
                    nViewFlag = 1;
                    nEventVal_D = gEntity.entities[0].level;
                    nEventFlag = 1;
                    if (MyOption.record.adViewEnabled == 1)
                        AdmobMainView();
                }
                break;
            case KEY_BACK:
                SetMenuStateVal(7, 1);
                break;
            case KEY_POUND:
                if (GameData[GetMenuStateVal2(1)].timestamp != 0)
                    CallPopup(1, 1, 0);
                break;
            }
            break;
        case 10:
            switch (key) {
            case KEY_UP:
                SetMenuStateVal2((GetMenuStateVal2(1) + 2) % 10, 1);
                break;
            case KEY_DOWN:
                next = GetMenuStateVal2(1);
                if (next < 2)
                    next += 10;
                SetMenuStateVal2(next - 2, 1);
                break;
            case KEY_LEFT:
            case KEY_RIGHT:
                SetMenuStateVal2(GetMenuStateVal2(1) ^ 1, 1);
                break;
            case KEY_SELECT:
                if (GetMenuStateVal2(1) >= GetMaxSaveDataSlot()) {
                    CallPopup(95, 1, 0);
                    break;
                }
                {
                    SaveSlot *slot;

                    if (GetMenuStateVal2(1) < 6)
                        slot = &GameData[GetMenuStateVal2(1)];
                    else
                        slot = &NetData[GetMenuStateVal2(1) - 6];
                    if (slot->timestamp == 0) {
                        CallPopup(42, 0, 0);
                        break;
                    }
                }
                if (GetMenuStateVal2(1) < 6) {
                    if (NetData[0].timestamp != 0
                        && NetData[1].timestamp != 0
                        && NetData[2].timestamp != 0
                        && NetData[3].timestamp != 0)
                        CallPopup(85, 0, 0);
                    else
                        CallPopup(86, 0, 0);
                } else {
                    for (i = 0; i < 6; i++)
                        if (GameData[i].timestamp == 0)
                            break;
                    if (i == 6)
                        CallPopup(87, 0, 0);
                    else
                        CallPopup(88, i, 0);
                }
                break;
            case KEY_BACK:
                SetMenuStateVal(6, 0);
                break;
            case KEY_POUND:
                if (GetMenuStateVal2(1) < 6) {
                    if (GameData[GetMenuStateVal2(1)].timestamp != 0)
                        CallPopup(1, 1, 0);
                } else {
                    if (NetData[GetMenuStateVal2(1) - 6].timestamp != 0)
                        CallPopup(89, 1, 0);
                }
                break;
            }
            break;
        }
        break;
    case 2:
        if (GetMenuStateVal(1) == 1) {
            switch (key) {
            case KEY_UP:
                SetMenuStateVal2(GetMenuStateVal2(2) + 1, 2);
                break;
            case KEY_DOWN:
                SetMenuStateVal2(GetMenuStateVal2(2) - 1, 2);
                break;
            case KEY_LEFT:
                next = GetMenuStateVal(2) + 1;
                if (next > 1)
                    next = 0;
                SetMenuStateVal(next, 2);
                FreeInfo();
                LoadInfo(next + 20);
                break;
            case KEY_RIGHT:
                next = GetMenuStateVal(2) - 1;
                if (next < 0)
                    next = 1;
                SetMenuStateVal(next, 2);
                FreeInfo();
                LoadInfo(next + 20);
                break;
            case KEY_BACK:
                SetMenuStateVal(1, 1);
                break;
            }
        }
        if (GetMenuStateVal(1) == 3) {
            switch (key) {
            case KEY_UP:
                SetMenuStateVal2(GetMenuStateVal2(2) + 1, 2);
                break;
            case KEY_DOWN:
                SetMenuStateVal2(GetMenuStateVal2(2) - 1, 2);
                break;
            case KEY_LEFT:
                next = GetMenuStateVal(2) + 1;
                if (next > 17)
                    next = 0;
                SetMenuStateVal(next, 2);
                FreeInfo();
                LoadInfo(next);
                break;
            case KEY_RIGHT:
                next = GetMenuStateVal(2) - 1;
                if (next < 0)
                    next = 17;
                SetMenuStateVal(next, 2);
                FreeInfo();
                LoadInfo(next);
                break;
            case KEY_BACK:
                SetMenuStateVal(3, 1);
                FreeInfo();
                break;
            }
        }
        break;
    }
}
