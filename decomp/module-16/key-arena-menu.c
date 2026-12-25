#include "../include/world-state.h"
/* KeyArenaMenu (0x77f98), handles arena-page movement and entry payment. */

extern int GetMenuStateVal(int), GetMenuStateVal2(int), GetDungeonTelePortGold(int), GetGold(void);
extern void SetMenuStateVal(int, int), SetMenuStateVal2(int, int), UseGold(int);
extern void CallPopup(int kind, int first, int second);
extern void EndNpcMenu(void), LoadFuctionDial(int);
/* KeyArenaMenu 0x77f98, 244 bytes */
void KeyArenaMenu(int key) {
    int selected;
    switch (key) {
    case -5:
        {
            int cost = GetDungeonTelePortGold(GetMenuStateVal(2));
            if (cost > GetGold()) {
                CallPopup(7, 0, 0);
            } else {
                UseGold(GetDungeonTelePortGold(GetMenuStateVal(2)));
                selected = GetMenuStateVal(2);
                EndNpcMenu();
                LoadFuctionDial(selected + 22);
                arenatag = 1;
            }
        }
        break;
    case -16:
        SetMenuStateVal(-1, 1);
        break;
    case -2:
        selected = GetMenuStateVal(2) + 2;
        if (selected - GetMenuStateVal2(2) * 2 > 5) {
            SetMenuStateVal2(GetMenuStateVal2(2) + 1, 2);
        }
        if (selected > 22) {
            selected &= 1;
            SetMenuStateVal2(0, 2);
        }
        SetMenuStateVal(selected, 2);
        break;
    case -1:
        selected = GetMenuStateVal(2) - 2;
        if (selected < 0) {
            selected += 100;
            while (selected > 22) {
                selected -= 2;
            }
            SetMenuStateVal2(9, 2);
        }
        {
            int page = GetMenuStateVal2(2);
            if (page * 2 > selected) {
                SetMenuStateVal2(GetMenuStateVal2(2) - 1, 2);
            }
        }
        SetMenuStateVal(selected, 2);
        break;
    case -4:
    case -3:
        selected = GetMenuStateVal(2) ^ 1;
        SetMenuStateVal(selected, 2);
        break;
    }
}
