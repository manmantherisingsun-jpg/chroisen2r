#include "../include/event.h"
#include "../include/item-globals.h"
#include "../include/item-tables.h"
#include "../include/menu.h"
#include "../include/menu-state.h"
#include "../include/player.h"
#include "../include/selected-items.h"

#include "../include/saved-menu-state.h"
extern void CallPopup(int, int, int);
extern int GetGold(void);
extern int GetItemCount(unsigned, unsigned);
extern int GetMagicGiveCount(const unsigned char *);
extern int GetMagicGiveGold(const unsigned char *, int);
extern int GetMenuStateDepth(void);
extern int GetMenuStateVal(int);
extern int GetMenuStateVal2(int);
extern void LoadItemIcon(const Item *, int, int);
extern int LoadMagicGiveItem(int);
extern void LoadSelectedItemIcon(Item **, int);
extern void LoadTargetItemIcon(Item *, int);
extern void SetMenuStateVal(int, int);
extern void SetMenuStateVal2(int, int);
extern void SetpSelectedItem(void *);

void KeyMagicGive(int key) {
    GetMenuStateVal(1);
    if (GetMenuStateDepth() == 1) {
        switch (key) {
        case -5:
            SetMenuStateVal(0, 2);
            return;
        case -16:
            if (PrevStateTag == 12) {
                SetMenuStateVal(12, 0);
                SetMenuStateVal(3, 1);
            } else if (PrevStateTag == 7) {
                DESet.record.magicGiveOpen = 0;
            } else {
                int page, position, capacity;
                SetMenuStateVal(9, 0);
                SetMenuStateVal(PrevStateVal.values[0], 1);
                SetMenuStateVal(PrevStateVal.values[1], 2);
                page = GetMenuStateVal(2);
                capacity = Xion.record.bagCapacity[page];
                page = GetMenuStateVal(2);
                LoadItemIcon(Xion.record.items, capacity, page * 25);
                SetMenuStateVal(PrevStateVal.values[2], 3);
                page = GetMenuStateVal(2);
                position = GetMenuStateVal(3);
                SetpSelectedItem(&Xion.record.items[page * 25 + position]);
            }
            return;
        case -4: {
            int selected = GetMenuStateVal(1) + 1;
            int start, count;
            Item *inventory;
            if (selected >= LoadItemCount) selected = 0;
            SetMenuStateVal(selected, 1);
            start = GetMenuStateVal2(1);
            inventory = Xion.record.items;
            if (start + 4 < selected) {
                SetMenuStateVal2(selected - 4, 1);
                start = GetMenuStateVal2(1);
                count = LoadMagicGiveItem(start);
                LoadItemCount = count;
                if (count > 5) count = 5;
                LoadTargetItemIcon(inventory, count);
            }
            start = GetMenuStateVal2(1);
            if (selected < start) {
                SetMenuStateVal2(selected, 1);
                start = GetMenuStateVal2(1);
                count = LoadMagicGiveItem(start);
                LoadItemCount = count;
                if (count > 5) count = 5;
                LoadTargetItemIcon(inventory, count);
            }
            selected = GetMenuStateVal(1);
            start = GetMenuStateVal2(1);
            SetpSelectedItem(&Xion.record.items[TargetItemNumber[selected - start]]);
            LoadSelectedItemIcon(pSelectedItem.items, 6);
            return;
        }
        case -3: {
            int selected = GetMenuStateVal(1) - 1;
            int start, count;
            Item *inventory;
            if (selected < 0) selected = LoadItemCount - 1;
            SetMenuStateVal(selected, 1);
            start = GetMenuStateVal2(1);
            inventory = Xion.record.items;
            if (start + 4 < selected) {
                SetMenuStateVal2(selected - 4, 1);
                start = GetMenuStateVal2(1);
                count = LoadMagicGiveItem(start);
                LoadItemCount = count;
                if (count > 5) count = 5;
                LoadTargetItemIcon(inventory, count);
            }
            start = GetMenuStateVal2(1);
            if (selected < start) {
                SetMenuStateVal2(selected, 1);
                start = GetMenuStateVal2(1);
                count = LoadMagicGiveItem(start);
                LoadItemCount = count;
                if (count > 5) count = 5;
                LoadTargetItemIcon(inventory, count);
            }
            selected = GetMenuStateVal(1);
            start = GetMenuStateVal2(1);
            SetpSelectedItem(&Xion.record.items[TargetItemNumber[selected - start]]);
            LoadSelectedItemIcon(pSelectedItem.items, 6);
            return;
        }
        }
    } else if (GetMenuStateDepth() == 2) {
        switch (key) {
        case -5: {
            Item *item = pSelectedItem.items[0];
            int socket = GetMenuStateVal(2);
            if (item->options[socket] != 0) {
                CallPopup(36, 0, 0);
            } else if (PrevStateTag != 9) {
                SetMenuStateVal(0, 3);
            } else {
                int cost;
                item = pSelectedItem.items[0];
                socket = GetMenuStateVal(3);
                cost = GetMagicGiveGold((const unsigned char *)item, socket);
                if (cost > GetGold()) {
                    CallPopup(7, 0, 0);
                } else if (GetItemCount(33, pSelectedItem.items[4]->number) < 1) {
                    CallPopup(21, 0, 0);
                } else {
                    SetMenuStateVal(3, 3);
                    SetMenuStateVal(0, 4);
                }
            }
            return;
        }
        case -3: {
            int socket = GetMenuStateVal(2) - 1;
            if (socket < 0) socket = GetMagicGiveCount((const unsigned char *)pSelectedItem.items[0]) - 1;
            SetMenuStateVal(socket, 2);
            return;
        }
        case -4: {
            int socket = GetMenuStateVal(2) + 1;
            if (GetMagicGiveCount((const unsigned char *)pSelectedItem.items[0]) <= socket) socket = 0;
            SetMenuStateVal(socket, 2);
            return;
        }
        case -16:
            SetMenuStateVal(-1, 1);
            return;
        }
    } else if (GetMenuStateDepth() == 3) {
        switch (key) {
        case -5: {
            Item *item = pSelectedItem.items[0];
            int socket = GetMenuStateVal(3);
            int cost = GetMagicGiveGold((const unsigned char *)item, socket);
            if (cost > GetGold()) {
                CallPopup(7, 0, 0);
            } else {
                int core = GetMenuStateVal(3);
                if (GetItemCount(33, pSelectedItem.items[core + 1]->number) < 1) {
                    CallPopup(21, 0, 0);
                } else {
                    SetMenuStateVal(0, 4);
                }
            }
            return;
        }
        case -3: {
            int core = GetMenuStateVal(3) - 1;
            if (core < 0) core = 3;
            SetMenuStateVal(core, 3);
            return;
        }
        case -4: {
            int core = GetMenuStateVal(3) + 1;
            if (core > 3) core = 0;
            SetMenuStateVal(core, 3);
            return;
        }
        case -16:
            SetMenuStateVal(-1, 2);
            return;
        }
    } else if (GetMenuStateDepth() == 4) {
        switch (key) {
        case -5:
            if (GetMenuStateVal(4) == 1) {
                SetMenuStateVal(-1, 3);
                if (PrevStateTag == 9) SetMenuStateVal(-1, 2);
            } else {
                SetMenuStateVal(0, 5);
            }
            return;
        case -16:
            SetMenuStateVal(-1, 3);
            if (PrevStateTag == 9) SetMenuStateVal(-1, 2);
            return;
        case -4:
        case -3:
            SetMenuStateVal(GetMenuStateVal(4) ^ 1, 4);
            return;
        }
    } else if (GetMenuStateDepth() == 5 && MenuState.records[5].frame >= 20) {
        if (key == -16 || key == -5) SetMenuStateVal(-1, 1);
    }
}
