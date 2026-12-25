#include "../include/item-banks.h"
#include "../include/primitive.h"
#include "../include/entity.h"
#include "../include/player.h"
#include "../include/item-globals.h"

extern void BuyItem(void), SetSound(int), LoadItemIcon(Item *, int, int), SetpSelectedItem(Item *);
extern void SetMenuStateVal(int, int), SetMenuStateVal2(int, int);
extern int GetMenuStateDepth(void), GetMenuStateVal(int), GetMenuStateVal2(int);
extern int getSelectedNpcMenu(int, int), LoadMartItem(int, int, int, int, int);

/* KeyMart 0x77278, 1032 bytes */
/* choose a shop tab (depth 2), then an item on the current page (depth 3), and buy it. */
void KeyMart(int key) {
    int menu, selected;
    if (GetMenuStateDepth() == 2) {
        switch (key) {
        case -5:
        case -4:
            SetMenuStateVal(0, 3);
            SetpSelectedItem(MartItem.records);
            return;
        case -16:
            SetMenuStateVal(-1, 1);
            return;
        case -2:
            selected = GetMenuStateVal(2) + 1;
            if (selected > 3) selected = 0;
            SetMenuStateVal(selected, 2);
            menu = getSelectedNpcMenu(gEntity.entities[Xion.record.npc].dialogue, GetMenuStateVal(1));
            LoadItemCount = LoadMartItem(menu, GetMenuStateVal(2), 0, gEntity.entities[Xion.record.npc].level,
                                         gEntity.entities[Xion.record.npc].level + 20);
            LoadItemIcon(MartItem.records, 25, 0);
            return;
        case -1:
            selected = GetMenuStateVal(2) - 1;
            if (selected < 0) selected = 3;
            SetMenuStateVal(selected, 2);
            menu = getSelectedNpcMenu(gEntity.entities[Xion.record.npc].dialogue, GetMenuStateVal(1));
            LoadItemCount = LoadMartItem(menu, GetMenuStateVal(2), 0, gEntity.entities[Xion.record.npc].level,
                                         gEntity.entities[Xion.record.npc].level + 20);
            LoadItemIcon(MartItem.records, 25, 0);
            return;
        }
        return;
    }
    if (GetMenuStateDepth() != 3) return;
    switch (key) {
    case -16:
        SetMenuStateVal(-1, 2);
        SetSound(130);
        break;
    case 35:
        Xion.record.showDescription ^= 1;
        break;
    case -5:
        BuyItem();
        SetSound(130);
        break;
    case -2:
        selected = GetMenuStateVal(3) + 5;
        /* the wrap adds the item count, not a multiple of five: the column can shift (as shipped) */
        if (LoadItemCount <= selected) selected = (selected + LoadItemCount) % 5;
        SetMenuStateVal(selected, 3);
        SetpSelectedItem(&MartItem.records[GetMenuStateVal(3) - GetMenuStateVal2(3) * 5]);
        break;
    case -1:
        selected = GetMenuStateVal(3) - 5;
        if (selected < 0) {
            selected += LoadItemCount;
            while (selected >= LoadItemCount) selected -= 5;
        }
        SetMenuStateVal(selected, 3);
        SetpSelectedItem(&MartItem.records[GetMenuStateVal(3) - GetMenuStateVal2(3) * 5]);
        break;
    case -4:
        selected = GetMenuStateVal(3) + 1;
        if (LoadItemCount <= selected) selected = 0;
        SetMenuStateVal(selected, 3);
        SetpSelectedItem(&MartItem.records[GetMenuStateVal(3) - GetMenuStateVal2(3) * 5]);
        break;
    case -3:
        selected = GetMenuStateVal(3) - 1;
        if (selected < 0) selected = LoadItemCount - 1;
        SetMenuStateVal(selected, 3);
        SetpSelectedItem(&MartItem.records[GetMenuStateVal(3) - GetMenuStateVal2(3) * 5]);
        break;
    }
    if (GetMenuStateVal2(3) + 4 < GetMenuStateVal(3) / 5) {
        SetMenuStateVal2(GetMenuStateVal(3) / 5 - 4, 3);
        menu = getSelectedNpcMenu(gEntity.entities[Xion.record.npc].dialogue, GetMenuStateVal(1));
        LoadItemCount = LoadMartItem(menu, GetMenuStateVal(2), GetMenuStateVal2(3), gEntity.entities[Xion.record.npc].level,
                                     gEntity.entities[Xion.record.npc].level + 20);
        LoadItemIcon(MartItem.records, 25, 0);
        SetpSelectedItem(&MartItem.records[GetMenuStateVal(3) - GetMenuStateVal2(3) * 5]);
    }
    if (GetMenuStateVal(3) / 5 < GetMenuStateVal2(3)) {
        SetMenuStateVal2(GetMenuStateVal(3) / 5, 3);
        menu = getSelectedNpcMenu(gEntity.entities[Xion.record.npc].dialogue, GetMenuStateVal(1));
        LoadItemCount = LoadMartItem(menu, GetMenuStateVal(2), GetMenuStateVal2(3), gEntity.entities[Xion.record.npc].level,
                                     gEntity.entities[Xion.record.npc].level + 20);
        LoadItemIcon(MartItem.records, 25, 0);
        SetpSelectedItem(&MartItem.records[GetMenuStateVal(3) - GetMenuStateVal2(3) * 5]);
    }
}
