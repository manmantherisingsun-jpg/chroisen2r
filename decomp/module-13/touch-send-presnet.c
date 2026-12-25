#include "../include/player.h"
#include "../include/item.h"



extern int GetTouchArea(int,int), GetMenuStateDepth(void), GetMenuStateVal(int);
extern void SetMenuStateVal(int,int), KeySendPresnet(int), SetpSelectedItem(struct Item *), LoadItemIcon(struct Item *,int,int);
/* TouchSendPresnet 0x63064, 300 bytes */
void TouchSendPresnet(int x, int y) {
    int area = GetTouchArea(x,y);
    int depth = GetMenuStateDepth();
    switch (depth) {
    case 2: {
        unsigned page = area - 6;
        if (page <= 4) {
            if (!Xion.record.bagCapacity[page]) return;
            SetMenuStateVal(page, depth);
            LoadItemIcon(Xion.record.items, Xion.record.bagCapacity[page], page * 25);
        } else if (area <= 35) {
            int page = GetMenuStateVal(depth);
            int slot = area - 11;
            if (slot > Xion.record.bagCapacity[page]) return;
            KeySendPresnet(-5);
            SetMenuStateVal(slot, 3);
            page = GetMenuStateVal(depth);
            slot = GetMenuStateVal(3);
            SetpSelectedItem(&Xion.record.items[page * 25 + slot]);
        }
        break;
    }
    case 3: {
        unsigned page = area - 6;
        if (page <= 4) {
            if (!Xion.record.bagCapacity[page]) return;
            KeySendPresnet(-16);
            SetMenuStateVal(page, 2);
            LoadItemIcon(Xion.record.items, Xion.record.bagCapacity[page], page * 25);
        } else if (area <= 35) {
            int page = GetMenuStateVal(2);
            int slot = area - 11;
            if (slot > Xion.record.bagCapacity[page]) return;
            if (area == GetMenuStateVal(depth) + 11) KeySendPresnet(-5);
            else {
                SetMenuStateVal(slot, depth);
                page = GetMenuStateVal(2);
                slot = GetMenuStateVal(depth);
                SetpSelectedItem(&Xion.record.items[page * 25 + slot]);
            }
        }
    }
    }
}
