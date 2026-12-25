#include "../include/item-banks.h"
#include "../include/entity.h"
#include "../include/player.h"
#include "../include/item-globals.h"
#include "../include/item.h"

extern int GetMenuStateDepth(void), GetMenuStateVal(int), GetMenuStateVal2(int);
extern int getSelectedNpcMenu(int,int), LoadMartItem(int,int,int,int,int);
extern void KeyMart(int), SetMenuStateVal(int,int), SetpSelectedItem(struct Item *), LoadItemIcon(struct Item *,int,int);
/* TouchMart 0x77680, 440 bytes */
void TouchMart(int area) {
    int depth = GetMenuStateDepth();
    int menu;
    int category;
    short level;

    int dialogue;
    int option;
    if (depth == 2) {
        if ((unsigned)(area - 6) <= 3) {
            SetMenuStateVal(area - 6, depth);
            dialogue = gEntity.entities[Xion.record.npc].dialogue;
            option = GetMenuStateVal(1);
            menu = getSelectedNpcMenu(dialogue, option);
            category = GetMenuStateVal(depth);
            level = gEntity.entities[Xion.record.npc].level;
            LoadItemCount = LoadMartItem(menu, category, 0, level, level + 20);
            LoadItemIcon(MartItem.records, 25, 0);
            return;
        } else {
            if ((unsigned)(area - 11) > 24) return;
            KeyMart(-5);
            SetMenuStateVal(area - 11, 3);
            int slot = GetMenuStateVal(3);
            slot -= GetMenuStateVal2(3) * 5;
            SetpSelectedItem(&MartItem.records[slot]);
        }
    } else {
        if (GetMenuStateDepth() != 3) return;
        if ((unsigned)(area - 6) <= 3) {
            KeyMart(-16);
            SetMenuStateVal(area - 6, 2);
            dialogue = gEntity.entities[Xion.record.npc].dialogue;
            option = GetMenuStateVal(1);
            menu = getSelectedNpcMenu(dialogue, option);
            category = GetMenuStateVal(2);
            level = gEntity.entities[Xion.record.npc].level;
            LoadItemCount = LoadMartItem(menu, category, 0, level, level + 20);
            LoadItemIcon(MartItem.records, 25, 0);
            return;
        } else {
            int selected;
            int page;
            int slot;
            int touched;
            touched = area - 11;
            if ((unsigned)touched > 24) return;
            selected = GetMenuStateVal(3);
            page = GetMenuStateVal2(3);
            if (selected - page * 5 == touched) {
                KeyMart(-5);
                return;
            }
            page = GetMenuStateVal2(3);
            SetMenuStateVal(touched + page * 5, 3);
            slot = GetMenuStateVal(3);
            slot -= GetMenuStateVal2(3) * 5;
            SetpSelectedItem(&MartItem.records[slot]);
        }
    }

}
