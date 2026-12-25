#include "../include/map.h"
#include "../include/entity.h"
/* NPC payment/menu services: KeyHarbor (0x77ed0), RunInn (0x7808c). */


extern int GetMenuStateVal(int), GetGold(void);
extern void CallPopup(int kind, int first, int second);
extern void SetMenuStateVal(int,int), UseGold(int), LoadFuctionDial(int);
extern void EndNpcMenu(void);
/* KeyHarbor 0x77ed0, 156 bytes */
void KeyHarbor(int key) {
    /* The original lowers the four key codes as one switch: -5, -16, -4/-3.
       The -4 and -3 cases share the menu-state toggle block. */
    switch (key) {
    case -5:
        if (GetMenuStateVal(2) == 0) {
            if (cumap.id == 540) {
                if (GetGold() >= 5000) {
                    UseGold(5000);
                    LoadFuctionDial(12);
                }
                else {
                    LoadFuctionDial(11);
                }
            } else if (cumap.id == 560) {
                if (GetGold() >= 5000) {
                    UseGold(5000);
                    LoadFuctionDial(14);
                }
                else {
                    LoadFuctionDial(13);
                }
            }
        } else CallPopup(13,0,0);
        break;
    case -16:
        SetMenuStateVal(-1,1);
        break;
    case -4:
    case -3:
        SetMenuStateVal(GetMenuStateVal(2) ^ 1, 2);
        break;
    }
}
/* RunInn 0x7808c, 224 bytes */
void RunInn(void) {
    EndNpcMenu();
    if (cumap.id <= 519) {
        int gold = GetGold();
        int level = gEntity.entities[0].level;
        if (gold < level * 100) {
            if (level <= 9) {
                LoadFuctionDial(0);
            }
            else {
                LoadFuctionDial(1);
            }
        } else {
            UseGold(level * 100);
            LoadFuctionDial(2);
        }
    } else if (cumap.id <= 539) {
        if (GetGold() < gEntity.entities[0].level * 100) {
            LoadFuctionDial(3);
        }
        else {
            UseGold(gEntity.entities[0].level * 100);
            LoadFuctionDial(4);
        }
    } else if (cumap.id <= 559) {
        if (GetGold() < gEntity.entities[0].level * 100) {
            LoadFuctionDial(5);
        }
        else {
            UseGold(gEntity.entities[0].level * 100);
            LoadFuctionDial(6);
        }
    } else if (cumap.id <= 579) {
        if (GetGold() < gEntity.entities[0].level * 100) {
            LoadFuctionDial(7);
        }
        else {
            UseGold(gEntity.entities[0].level * 100);
            LoadFuctionDial(8);
        }
    } else {
        if (GetGold() < gEntity.entities[0].level * 100) {
            LoadFuctionDial(9);
        }
        else {
            UseGold(gEntity.entities[0].level * 100);
            LoadFuctionDial(10);
        }
    }
}
