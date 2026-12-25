#include "../include/item-banks.h"
#include "../include/entity.h"
#include "../include/player.h"
#include "../include/item-globals.h"

extern int GetMenuStateDepth(void), GetMenuStateVal(int), GetMenuStateVal2(int);
extern int GetIdleSlotCount(void), GetItemCount(int, int);
extern int getMakeRebirthSetRequestItemCount(int, int), LoadMakeRebirthSet(int, int);
extern int getSelectedNpcMenu(int, int), LoadMartItem(int, int, int, int, int);
extern void SetSound(unsigned char value);
extern void SetMenuStateVal(int, int), SetMenuStateVal2(int, int);
extern void CallPopup(int kind, int first, int second);
extern void LoadItemIcon(void *, int, int), SetpSelectedItem(Item *);
extern void TrashItemKind(unsigned kind, unsigned index, int count);
extern int getItemKind(int kind,unsigned number,int count);

/* KeyMakeRebirthSet 0x54860, 1060 bytes */
/* Choose a rebirth-set group, then make the selected set from its required materials. */
void KeyMakeRebirthSet(int key, int kind)
{
    int menu;
    int next;
    if (GetMenuStateDepth() == 2) {
        switch (key) {
        case -5:
        case -2:
            SetMenuStateVal(0, 3);
            SetpSelectedItem(MartItem.records);
            break;
        case -16:
            SetMenuStateVal(-1, 1);
            break;
        case -4:
            next = GetMenuStateVal(2) + 1;
            if (next > 3) next = 0;
            SetMenuStateVal(next, 2);
            LoadItemCount = LoadMakeRebirthSet(kind, next * 3);
            LoadItemIcon(&MartItem, LoadItemCount, 0);
            break;
        case -3:
            next = GetMenuStateVal(2) - 1;
            if (next < 0) next = 3;
            SetMenuStateVal(next, 2);
            LoadItemCount = LoadMakeRebirthSet(kind, next * 3);
            LoadItemIcon(&MartItem, LoadItemCount, 0);
            break;
        }
    } else if (GetMenuStateDepth() == 3) {
        switch (key) {
        case -5:
            if (GetIdleSlotCount() <= 0) {
                CallPopup(10, 0, 0);
            } else if (kind == 0) {
                if (GetItemCount(33, 215) >= getMakeRebirthSetRequestItemCount(kind, GetMenuStateVal(3))) {
                    getItemKind(MartItem.records[GetMenuStateVal(3)].kind,
                                MartItem.records[GetMenuStateVal(3)].number, 1);
                    TrashItemKind(33, 215, getMakeRebirthSetRequestItemCount(kind, GetMenuStateVal(3)));
                    CallPopup(95, 35, 0);
                } else {
                    CallPopup(95, 36, 0);
                }
            } else {
                if (GetItemCount(33, 219) >= getMakeRebirthSetRequestItemCount(kind, GetMenuStateVal(3))) {
                    getItemKind(MartItem.records[GetMenuStateVal(3)].kind,
                                MartItem.records[GetMenuStateVal(3)].number, 1);
                    TrashItemKind(33, 219, getMakeRebirthSetRequestItemCount(kind, GetMenuStateVal(3)));
                    CallPopup(95, 35, 0);
                } else {
                    CallPopup(95, 36, 0);
                }
            }
            break;
        case -16:
            SetMenuStateVal(-1, 2);
            SetSound(130);
            break;
        case -2:
            next = GetMenuStateVal(3) + 5;
            if (LoadItemCount <= next) next = (next + LoadItemCount) % 5;
            SetMenuStateVal(next, 3);
            SetpSelectedItem(&MartItem.records[GetMenuStateVal(3) - GetMenuStateVal2(3) * 5]);
            break;
        case -1:
            next = GetMenuStateVal(3) - 5;
            if (next < 0) {
                next += LoadItemCount;
                while (next >= LoadItemCount) next -= 5;
            }
            SetMenuStateVal(next, 3);
            SetpSelectedItem(&MartItem.records[GetMenuStateVal(3) - GetMenuStateVal2(3) * 5]);
            break;
        case -4:
            next = GetMenuStateVal(3) + 1;
            if (LoadItemCount <= next) next = 0;
            SetMenuStateVal(next, 3);
            SetpSelectedItem(&MartItem.records[GetMenuStateVal(3) - GetMenuStateVal2(3) * 5]);
            break;
        case -3:
            next = GetMenuStateVal(3) - 1;
            if (next < 0) next = LoadItemCount - 1;
            SetMenuStateVal(next, 3);
            SetpSelectedItem(&MartItem.records[GetMenuStateVal(3) - GetMenuStateVal2(3) * 5]);
            break;
        }
        /* Scroll the five-column item page to keep the selection visible. */
        if (GetMenuStateVal2(3) + 4 < GetMenuStateVal(3) / 5) {
            SetMenuStateVal2(GetMenuStateVal(3) / 5 - 4, 3);
            menu = getSelectedNpcMenu(gEntity.entities[Xion.record.npc].dialogue, GetMenuStateVal(1));
            LoadItemCount = LoadMartItem(menu, GetMenuStateVal(2), GetMenuStateVal2(3),
                                         gEntity.entities[Xion.record.npc].level,
                                         gEntity.entities[Xion.record.npc].level + 20);
            LoadItemIcon(&MartItem, 25, 0);
            SetpSelectedItem(&MartItem.records[GetMenuStateVal(3) - GetMenuStateVal2(3) * 5]);
        }
        if (GetMenuStateVal(3) / 5 < GetMenuStateVal2(3)) {
            SetMenuStateVal2(GetMenuStateVal(3) / 5, 3);
            menu = getSelectedNpcMenu(gEntity.entities[Xion.record.npc].dialogue, GetMenuStateVal(1));
            LoadItemCount = LoadMartItem(menu, GetMenuStateVal(2), GetMenuStateVal2(3),
                                         gEntity.entities[Xion.record.npc].level,
                                         gEntity.entities[Xion.record.npc].level + 20);
            LoadItemIcon(&MartItem, 25, 0);
            SetpSelectedItem(&MartItem.records[GetMenuStateVal(3) - GetMenuStateVal2(3) * 5]);
        }
    }
}
