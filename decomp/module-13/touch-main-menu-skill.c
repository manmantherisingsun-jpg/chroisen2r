#include "../include/skill-counts.h"
extern int GetTouchArea(int,int),GetMenuStateDepth(void),GetMenuStateVal(int);
extern void CallPopup(int kind, int first, int second);
extern void KeyMainMenu(int), KeyMainMenuSkill(int), SetMenuStateVal(int,int), LoadExtreamSkillSelect(void);

/* TouchMainMenuSkill 0x62ef4, 368 bytes */
void TouchMainMenuSkill(int x,int y) {
    int i; unsigned area=GetTouchArea(x,y); int depth=GetMenuStateDepth(); int tab;
    switch(depth) {
    case 1: tab=area-6;
        if((unsigned)tab<4) {
            KeyMainMenu(-5);
            for(i=0;i<tab;i++)KeyMainMenuSkill(-2);
        } else if((unsigned)(area-10)<10) {
            KeyMainMenu(-5);KeyMainMenu(-5);SetMenuStateVal(area-10,3);
        }
        break;
    case 2: tab=area-6;
        if((unsigned)tab<4) {
            if((unsigned)GetMenuStateVal(2)==area-6)KeyMainMenu(-5);
            else {
                KeyMainMenu(-16);KeyMainMenu(-5);
                for(i=0;i<tab;i++)KeyMainMenuSkill(-2);
            }
        } else if((unsigned)(area-10)<10) {
            KeyMainMenu(-5);
            if(gSkillCount[GetMenuStateVal(2)]==0) {
                for(i=0;i<(int)(unsigned)(area-10);i++)KeyMainMenuSkill(-4);
            } else SetMenuStateVal(area-10,3);
        } else if(area==20){CallPopup(232,0,0);LoadExtreamSkillSelect();}
        break;
    case 3: tab=area-6;
        if((unsigned)tab<4) {
            KeyMainMenu(-16);KeyMainMenu(-16);KeyMainMenu(-5);
            for(i=0;i<tab;i++)KeyMainMenuSkill(-2);
        } else if((unsigned)(area-10)<10) {
            if(gSkillCount[GetMenuStateVal(2)]==0) {
                KeyMainMenu(-16);KeyMainMenu(-5);
                for(i=0;i<(int)(unsigned)(area-10);i++)KeyMainMenuSkill(-4);
            } else if(area-10==(unsigned)GetMenuStateVal(3))KeyMainMenu(-5);
            else SetMenuStateVal(area-10,3);
        }
        break;
    case 4:SetMenuStateVal(area-6,4);KeyMainMenuSkill(-5);break;
    }
}
