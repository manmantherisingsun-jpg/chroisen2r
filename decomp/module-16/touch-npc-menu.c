#include "../include/entity.h"
#include "../include/player.h"
extern int GetTouchArea(int,int), GetMenuStateDepth(void),GetMenuStateVal(int),getSelectedNpcMenu(int,int);
extern void SetMenuStateVal(int,int), KeyNpcMenu(int),TouchMakeRebirthSet(int,int);



extern void TouchQuest(int);
extern void TouchMart(int);
extern void TouchMagicGive(int);
extern void TouchETCMart(int);
extern void TouchSell(int);
extern void TouchExInven(int);
extern void TouchAuction(int);
extern void TouchTeleport(int);
extern void TouchHairStyle(int);
extern void TouchHarbor(int);
extern void TouchEnemyTownItem(int);
extern void TouchDungeonDescript(int);
extern void TouchEnemyTownTelePort(int);
extern void TouchArenaMenu(int);
extern void TouchDungeonTelePort(int);
/* TouchNpcMenu 0x78644, 260 bytes */
void TouchNpcMenu(int x,int y) {
    unsigned area=GetTouchArea(x,y);
    if(GetMenuStateDepth()==1) {
        if(area<=20) { SetMenuStateVal(area,1); KeyNpcMenu(-5); }
        return;
    }
    int menu=gEntity.entities[*(int *)(Xion.bytes+0x86f8)].dialogue;
    switch(getSelectedNpcMenu(menu,GetMenuStateVal(1))) {
    case 1: TouchQuest(area); break;
    case 3: TouchMart(area); break;
    case 4: TouchMagicGive(area); break;
    case 5: TouchETCMart(area); break;
    case 6: TouchSell(area); break;
    case 7: TouchExInven(area); break;
    case 8: TouchAuction(area); break;
    case 11: TouchTeleport(area); break;
    case 10: TouchHairStyle(area); break;
    case 13: TouchHarbor(area); break;
    case 15: TouchEnemyTownItem(area); break;
    case 17: TouchDungeonDescript(area); break;
    case 18: TouchEnemyTownTelePort(area); break;
    case 20: TouchArenaMenu(area); break;
    case 19: TouchDungeonTelePort(area); break;
    case 21: TouchMakeRebirthSet(area,0); break;
    case 22: TouchMakeRebirthSet(area,1); break;
    }
}
