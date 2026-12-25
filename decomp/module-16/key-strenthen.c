#include "../include/event.h"
#include "../include/event-state.h"
#include "../include/item-banks.h"
#include "../include/item-globals.h"
#include "../include/item-tables.h"
#include "../include/menu-state.h"
#include "../include/player.h"
#include "../include/saved-menu-state.h"
#include "../include/selected-items.h"

extern void CallPopup(int, int, int), CheckQuest(void);
extern int GetGold(void), GetItemCount(int, int), GetStrenthenGold(Item *);
extern int GetStrenthenStonCount(Item *), GetProtectBookCount(Item *), LoadStrenthenItem(int);
extern int GetMenuStateDepth(void), GetMenuStateVal(int), GetMenuStateVal2(int);
extern void SetMenuStateVal(int, int), SetMenuStateVal2(int, int);
extern void LoadItemIcon(Item *, int, int), LoadTargetItemIcon(Item *, int);
extern void LoadSelectedItemIcon(Item **, int), SetpSelectedItem(Item *);

/* KeyStrenthen 0x6d674, 1144 bytes */
/* strengthening: pick the item (depth 1), the stone (2), the protection book (3), confirm (4). */
void KeyStrenthen(int key) {
    int selected, count;
    GetMenuStateVal(1);
    if (GetMenuStateDepth() == 1) {
        switch (key) {
        case -5:
            if (pSelectedItem.items[0]->strengthen > 19) return;
            if (GetStrenthenGold(pSelectedItem.items[0]) > GetGold()) {
                CallPopup(7, 0, 0);
                return;
            }
            SetMenuStateVal(0, 2);
            if (PrevStateTag == 9) {
                SetMenuStateVal(3, 2);
#ifdef C2R_PORT
                extern int port_game_book_choice(void);
                SetMenuStateVal(port_game_book_choice(), 3);
#else
                SetMenuStateVal(0, 3);
#endif
            }
            return;
        case -16:
            if (PrevStateTag == 7) {
                DESet.record.strenthenOpen = 0;
                DESet.record.magicGiveOpen = 0;
            } else if (PrevStateTag == 12) {
                SetMenuStateVal(12, 0);
                SetMenuStateVal(1, 1);
            } else {
                SetMenuStateVal(PrevStateTag, 0);
                SetMenuStateVal(PrevStateVal.values[0], 1);
                SetMenuStateVal(PrevStateVal.values[1], 2);
                LoadItemIcon(Xion.record.items, Xion.record.bagCapacity[GetMenuStateVal(2)], GetMenuStateVal(2) * 25);
                SetMenuStateVal(PrevStateVal.values[2], 3);
                SetpSelectedItem(&Xion.record.items[GetMenuStateVal(2) * 25 + GetMenuStateVal(3)]);
            }
            return;
        case -4:
            selected = GetMenuStateVal(1) + 1;
            if (selected >= LoadItemCount) selected = 0;
            SetMenuStateVal(selected, 1);
            if (GetMenuStateVal2(1) + 4 < selected) {
                SetMenuStateVal2(selected - 4, 1);
                count = LoadStrenthenItem(GetMenuStateVal2(1));
                LoadItemCount = count;
                if (count > 5) count = 5;
                LoadTargetItemIcon(Xion.record.items, count);
            }
            if (selected < GetMenuStateVal2(1)) {
                SetMenuStateVal2(selected, 1);
                count = LoadStrenthenItem(GetMenuStateVal2(1));
                LoadItemCount = count;
                if (count > 5) count = 5;
                LoadTargetItemIcon(Xion.record.items, count);
            }
            SetpSelectedItem(&Xion.record.items[TargetItemNumber[GetMenuStateVal(1) - GetMenuStateVal2(1)]]);
            LoadSelectedItemIcon(pSelectedItem.items, 6);
            return;
        case -3:
            selected = GetMenuStateVal(1) - 1;
            if (selected < 0) selected = LoadItemCount - 1;
            SetMenuStateVal(selected, 1);
            if (GetMenuStateVal2(1) + 4 < selected) {
                SetMenuStateVal2(selected - 4, 1);
                count = LoadStrenthenItem(GetMenuStateVal2(1));
                LoadItemCount = count;
                if (count > 5) count = 5;
                LoadTargetItemIcon(Xion.record.items, count);
            }
            if (selected < GetMenuStateVal2(1)) {
                SetMenuStateVal2(selected, 1);
                count = LoadStrenthenItem(GetMenuStateVal2(1));
                LoadItemCount = count;
                if (count > 5) count = 5;
                LoadTargetItemIcon(Xion.record.items, count);
            }
            SetpSelectedItem(&Xion.record.items[TargetItemNumber[GetMenuStateVal(1) - GetMenuStateVal2(1)]]);
            LoadSelectedItemIcon(pSelectedItem.items, 6);
            return;
        }
    } else if (GetMenuStateDepth() == 2) {
        switch (key) {
        case -5:
            count = GetItemCount(SelectItem.records[GetMenuStateVal(2)].kind, SelectItem.records[GetMenuStateVal(2)].number);
            if (count < GetStrenthenStonCount(pSelectedItem.items[0])) {
                CallPopup(16, 0, 0);
            } else if (GetMenuStateVal(2) == 0 && pSelectedItem.items[0]->strengthen > 11) {
                CallPopup(73, 0, 0);
            } else if (GetMenuStateVal(2) == 1 && pSelectedItem.items[0]->strengthen > 14) {
                CallPopup(74, 0, 0);
            } else {
#ifdef C2R_PORT
                extern int port_game_book_choice(void);
                SetMenuStateVal(port_game_book_choice(), 3);
#else
                SetMenuStateVal(0, 3);
#endif
            }
            return;
        case -3:
            selected = GetMenuStateVal(2) - 1;
            if (selected < 0) selected = 3;
            SetMenuStateVal(selected, 2);
            return;
        case -4:
            selected = GetMenuStateVal(2) + 1;
            if (selected > 3) selected = 0;
            SetMenuStateVal(selected, 2);
            return;
        case -16:
            SetMenuStateVal(-1, 1);
            return;
        }
    } else if (GetMenuStateDepth() == 3) {
        switch (key) {
        case -5:
            count = GetItemCount(SelectItem.records[4].kind, SelectItem.records[4].number);
            if (count < GetProtectBookCount(pSelectedItem.items[0]) && GetMenuStateVal(3) == 0) {
                CallPopup(17, 1, 0);
                nEventVal = 40;
                nEventVal_D = 1;
                nEventFlag = 1;
                return;
            }
            if (GetMenuStateVal(3) == 0) {
                nEventVal = 40;
                nEventVal_D = 0;
            } else {
                nEventVal = 41;
                nEventVal_D = 0;
            }
            nEventFlag = 1;
            SetMenuStateVal(0, 4);
            return;
        case -16:
            SetMenuStateVal(-1, 2);
            if (PrevStateTag == 9) SetMenuStateVal(-1, 1);
            return;
        case -4:
        case -3:
            SetMenuStateVal(GetMenuStateVal(3) ^ 1, 3);
            return;
        }
    } else if (GetMenuStateDepth() == 4) {
        switch (key) {
        case -5:
            if (GetMenuStateVal(4) == 1)
                SetMenuStateVal(-1, 3);
            else
                SetMenuStateVal(0, 5);
            return;
        case -16:
            SetMenuStateVal(-1, 3);
            return;
        case -4:
        case -3:
            SetMenuStateVal(GetMenuStateVal(4) ^ 1, 4);
            return;
        }
    } else if (GetMenuStateDepth() == 6) {
        if (key == -16 || key == -5) {
            SetMenuStateVal(-1, 1);
            if (LoadItemCount == 0) {
                KeyStrenthen(-16);
                CallPopup(15, 0, 0);
            }
            CheckQuest();
        }
    }
}
