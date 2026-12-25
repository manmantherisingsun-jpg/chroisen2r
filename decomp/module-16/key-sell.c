#include "../include/selected-items.h"
#include "../include/primitive.h"
#include "../include/player.h"

extern void CallPopup(int,int,int), SetMenuStateVal(int,int), SetpSelectedItem(Item *);
extern void LoadItemIcon(Item *,int,int);
extern int GetItCount(Item *), GetMenuStateDepth(void), GetMenuStateVal(int), IsEquipedItem(int);

/* KeySell 0x6d288, 624 bytes */
/* choose a bag (depth 2), then an item in it (depth 3), and confirm the sale. */
void KeySell(int key) {
#ifdef C2R_PORT
    extern int port_game_sell_key(int,int);
    if (port_game_sell_key(key,0)) return;
#endif
    int depth = GetMenuStateDepth();
    int selected, next;
    switch (depth) {
    case 2:
        switch (key) {
        case -16:
            SetMenuStateVal(-1, 1);
            return;
        case -2:
            selected = GetMenuStateVal(2) + 1;
            if (selected > 4) selected = 0;
            while (!Xion.record.bagCapacity[selected]) {
                selected++;
                if (selected > 4) selected = 0;
            }
            SetMenuStateVal(selected, 2);
            LoadItemIcon(Xion.record.items, 25, GetMenuStateVal(2) * 25);
            return;
        case -1:
            selected = GetMenuStateVal(2) - 1;
            if (selected < 0) selected = 4;
            while (!Xion.record.bagCapacity[selected]) {
                selected--;
                if (selected < 0) selected = 0;
            }
            SetMenuStateVal(selected, 2);
            LoadItemIcon(Xion.record.items, 25, GetMenuStateVal(2) * 25);
            return;
        case -5:
        case -4:
            SetMenuStateVal(0, 3);
            SetpSelectedItem(&Xion.record.items[GetMenuStateVal(2) * 25]);
            return;
        }
        break;
    case 3:
        switch (key) {
        case -5: {
            Item *item = pSelectedItem.items[0];
            if (item->kind == 0) return;
            if (item->kind >= 32)
                CallPopup(131, GetItCount(item), 0);
            else if (IsEquipedItem(GetMenuStateVal(2) * 25 + GetMenuStateVal(3)) == 1)
                CallPopup(57, 0, 0);
            else
                CallPopup(11, 0, 0);
            return;
        }
        case -16:
            SetMenuStateVal(-1, 2);
            return;
        case 35:
            Xion.record.showDescription ^= 1;
            return;
        case -2:
            selected = GetMenuStateVal(3);
            next = selected + 5;
            if (Xion.record.bagCapacity[GetMenuStateVal(2)] <= next) next = (selected + 30) % 5;
            SetMenuStateVal(next, 3);
            SetpSelectedItem(&Xion.record.items[GetMenuStateVal(2) * 25 + GetMenuStateVal(3)]);
            return;
        case -1:
            selected = GetMenuStateVal(3);
            next = selected - 5;
            if (next < 0) {
                next = selected + 20;
                while (next >= Xion.record.bagCapacity[GetMenuStateVal(2)]) next -= 5;
            }
            SetMenuStateVal(next, 3);
            SetpSelectedItem(&Xion.record.items[GetMenuStateVal(2) * 25 + GetMenuStateVal(3)]);
            return;
        case -4:
            next = GetMenuStateVal(3) + 1;
            if (Xion.record.bagCapacity[GetMenuStateVal(2)] <= next) next = 0;
            SetMenuStateVal(next, 3);
            SetpSelectedItem(&Xion.record.items[GetMenuStateVal(2) * 25 + GetMenuStateVal(3)]);
            return;
        case -3:
            next = GetMenuStateVal(3) - 1;
            if (next < 0) next = Xion.record.bagCapacity[GetMenuStateVal(2)] - 1;
            SetMenuStateVal(next, 3);
            SetpSelectedItem(&Xion.record.items[GetMenuStateVal(2) * 25 + GetMenuStateVal(3)]);
            return;
        default:
            return;
        }
        break;
    }
}
