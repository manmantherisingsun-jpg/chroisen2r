#include "../include/map.h"
#include "../include/menu-state.h"

extern unsigned TelePortTag[];

extern int GetMenuStateVal(int), GetTag(const void *, int), GetTelePortGold(int), GetGold(void);
extern void CallPopup(int kind, int first, int second);
extern void SetMenuStateVal(int, int), UseGold(int), LoadFuctionDial(int);
/* KeyTeleport 0x77d8c, 284 bytes */
void KeyTeleport(int key) {
    int selected;
    switch (key) {
    case -5:
        {
            switch(GetMenuStateVal(2)) {
            case 0:
                if (cumap.id == 500) return;
                break;
            case 1:
                if (cumap.id == 520) return;
                break;
            case 2:
                if (cumap.id == 540) return;
                break;
            case 3:
                if (cumap.id == 560) return;
                break;
            case 4:
                if (cumap.id == 580) return;
                break;
            case 5:
                if (cumap.id == 590) return;
                break;
            case 6:
                if (cumap.id == 399) return;
                break;
            }
            if (GetTag(TelePortTag, GetMenuStateVal(2)) != 0) {
                int cost = GetTelePortGold(GetMenuStateVal(2));
                if (cost > GetGold()) {
                    CallPopup(7, 0, 0);
                } else {
                    UseGold(GetTelePortGold(GetMenuStateVal(2)));
                    LoadFuctionDial(GetMenuStateVal(2) + 15);
                    nAdViewVal_Common = 1;
                }
            } else {
                CallPopup(13, 0, 0);
            }
        }
        break;
    case -16:
        SetMenuStateVal(-1, 1);
        break;
    case -2:
        selected = GetMenuStateVal(2) + 2;
        if (selected > 6) {
            selected -= 14;
            while (selected < 0) {
                selected += 2;
            }
        }
        SetMenuStateVal(selected, 2);
        break;
    case -1:
        selected = GetMenuStateVal(2) - 2;
        if (selected < 0) {
            selected += 14;
            while (selected > 6) {
                selected -= 2;
            }
        }
        SetMenuStateVal(selected, 2);
        break;
    case -4:
    case -3:
        selected = GetMenuStateVal(2);
        {
            int toggled = selected ^ 1;
            if (toggled > 6) toggled = selected;
            selected = toggled;
        }
        SetMenuStateVal(selected, 2);
        break;
    }
}
