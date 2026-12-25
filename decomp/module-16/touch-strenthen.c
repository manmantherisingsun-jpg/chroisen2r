#include "../include/item-tables.h"
#include "../include/selected-items.h"
#include "../include/player.h"
#include "../include/item.h"






extern int GetMenuStateDepth(void), GetMenuStateVal(int), GetMenuStateVal2(int);
extern void SetMenuStateVal(int, int), SetpSelectedItem(void *);
extern void LoadSelectedItemIcon(void *, int), KeyStrenthen(int);
/* TouchStrenthen */
void TouchStrenthen(int selected) {
    switch (GetMenuStateDepth()) {
    case 1:
        {
            int value = GetMenuStateVal2(1);
            int page;
            SetMenuStateVal(selected + value, 1);
            value = GetMenuStateVal(1);
            page = GetMenuStateVal2(1);
            SetpSelectedItem(&Xion.record.items[TargetItemNumber[value - page]]);
            LoadSelectedItemIcon(& pSelectedItem, 6);
            KeyStrenthen(-5);
            break;
        }
    case 2:
        if ((unsigned)(selected - 5) <= 3) {
            SetMenuStateVal(selected - 5, 2);
            KeyStrenthen(-5);
        }
        break;
    case 3:
        if ((unsigned)(selected - 5) <= 1) {
            SetMenuStateVal(selected - 5, 3);
            KeyStrenthen(-5);
        }
        break;
    case 4:
        if ((unsigned)(selected - 5) <= 1) {
            SetMenuStateVal(selected - 5, 4);
            KeyStrenthen(-5);
        }
        break;
    case 6:
        if (selected == 5) KeyStrenthen(-5);
        break;
    }
}
