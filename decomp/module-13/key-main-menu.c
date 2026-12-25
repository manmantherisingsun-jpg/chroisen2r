#include "../include/event.h"
#include "../include/menu.h"
#include "../include/player.h"
#include "../include/item.h"






extern int GetMenuStateDepth(void),GetMenuStateVal(int);
extern void SetMenuStateVal(int,int),FreeMainUI(void),FreeTitleNameStr(void),SetCompareXion(int),LoadItemIcon(void *,int,int),LoadEquipIcon(void),LoadSkillIcon(int),SetpSelectedItem(void *),EndMainMenu(void);
extern void KeyMainMenuChar(int),KeyMainMenuInven(int),KeyMainMenuEquip(int),KeyMainMenuSkill(int),KeyMainMenuQuest(int),KeyMainMenuSubmenu(int),KeyNetMenu(int),KeySendPresnet(int);
/* KeyMainMenu */
void KeyMainMenu(int key) {
    int selection;
    if(GetMenuStateDepth()==0) {
        if(GetMenuStateVal(0)==9) {SetMenuStateVal(2,0);MenuState.records[0].frame=10;}
        FreeMainUI();FreeTitleNameStr();
        DESet.record.mainMenu=0;DESet.record.npcMenu=0;DESet.record.strenthenOpen=0;DESet.record.magicGiveOpen=0;
    } else if(GetMenuStateDepth()==1) {
        switch(key) {
        case -4:
            selection=GetMenuStateVal(1)+1;
            if(selection>5)selection=0;
            SetMenuStateVal(selection,1);
            if(selection==1) {SetCompareXion(0);LoadItemIcon(Xion.record.items,Xion.record.bagCapacity[GetMenuStateVal(2)],0);}
            else if(selection==2){SetCompareXion(0);LoadEquipIcon();}
            else if(selection==3)LoadSkillIcon(0);
            break;
        case -3:
            selection=GetMenuStateVal(1)-1;
            if(selection<0)selection=5;
            SetMenuStateVal(selection,1);
            if(selection==1)LoadItemIcon(Xion.record.items,Xion.record.bagCapacity[GetMenuStateVal(2)],0);
            else if(selection==2)LoadEquipIcon();
            else if(selection==3)LoadSkillIcon(0);
            break;
        case -5:case -2:
            SetMenuStateVal(0,2);
            if(GetMenuStateVal(1)==2 && Xion.record.equipment[0]!=255)SetpSelectedItem(&Xion.record.items[Xion.record.equipment[0]]);
            break;
        case -16:EndMainMenu();break;
        }
    } else {
        switch(GetMenuStateVal(1)) {
        case 0:KeyMainMenuChar(key);break;
        case 1:KeyMainMenuInven(key);break;
        case 2:KeyMainMenuEquip(key);break;
        case 3:KeyMainMenuSkill(key);break;
        case 4:KeyMainMenuQuest(key);break;
        case 5:KeyMainMenuSubmenu(key);break;
        case 6:KeyNetMenu(key);break;
        case 7:KeySendPresnet(key);break;
        }
    }
}
