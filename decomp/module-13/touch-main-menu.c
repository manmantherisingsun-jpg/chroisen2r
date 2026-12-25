#include "../include/player.h"
#include "../include/item.h"



extern int GetTouchArea(int, int), GetMenuStateVal(int), GetMenuStateDepth(void);
extern int CompareXionStatCompare(void);
extern void CallPopup(int kind, int first, int second);
extern void WINECallMCenter(void), SetMenuStateVal(int, int);
extern void LoadItemIcon(void *, int, int), LoadEquipIcon(void), LoadSkillIcon(int);
extern void TouchMainMenuChar(int, int), TouchMainMenuInven(int, int);
extern void TouchMainMenuEquip(int, int), TouchMainMenuSkill(int, int);
extern void TouchMainMenuQuest(int, int), TouchMainMenuSubmenu(int, int);
extern void TouchNetMenu(int, int), TouchSendPresnet(int, int);

/* TouchMainMenu */
void TouchMainMenu(int x, int y) {
    int area = GetTouchArea(x, y);
    if (area <= 5 && GetMenuStateVal(1) != 6) {
        if (GetMenuStateVal(1) == 5 && GetMenuStateDepth() == 3 && area == 0) {
            WINECallMCenter();
            return;
        }
        if (GetMenuStateVal(1) == area) {
            return;
        }
        if (CompareXionStatCompare() == 1) {
            CallPopup(4, 0, area);
            return;
        }
        SetMenuStateVal(area, 1);
        if (area == 1) {
            int bag = GetMenuStateVal(2);
            LoadItemIcon(Xion.record.items, Xion.record.bagCapacity[bag], 0);
        } else if (area == 2) {
            LoadEquipIcon();
        } else if (area == 3) {
            LoadSkillIcon(0);
        }
    } else {
        switch (GetMenuStateVal(1)) {
        case 0: TouchMainMenuChar(x, y); break;
        case 1: TouchMainMenuInven(x, y); break;
        case 2: TouchMainMenuEquip(x, y); break;
        case 3: TouchMainMenuSkill(x, y); break;
        case 4: TouchMainMenuQuest(x, y); break;
        case 5: TouchMainMenuSubmenu(x, y); break;
        case 6: TouchNetMenu(x, y); break;
        case 7: TouchSendPresnet(x, y); break;
        }
    }
}
