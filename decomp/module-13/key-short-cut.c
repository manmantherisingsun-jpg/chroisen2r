#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/item-tables.h"
#include "../include/skill.h"
#include "../include/selected-items.h"
#include "../include/popup.h"
/* The early wrap and increment label keep the shared selection store. */





extern int GetMenuStateVal(int);
extern void CallPopup(int kind, int first, int second);
extern void SetShortCut(int,int,int,int), ClosePopup(void), FreeShortCutIcon(void);
#ifndef C2R_PORT
extern void *memset(void *,int,unsigned);
#endif
/* KeyShortCut 0x5addc, 352 bytes */
void KeyShortCut(int key) {
 switch(key) {
 case -4:
 if(PopupState.values[0]>9) { PopupState.values[0]^=1; break; }
 if(PopupState.values[0]%5!=4)goto increment;PopupState.values[0]-=4;break;
 increment:PopupState.values[0]++;break;
 case -3:
  if(PopupState.values[0]>9)PopupState.values[0]^=1;
  else if(PopupState.values[0]%5==0)PopupState.values[0]+=4;
  else PopupState.values[0]--;
  break;
 case -2: {
  unsigned selected=PopupState.values[0];
  if(selected==10)PopupState.values[0]=1;
  else if(selected==11)PopupState.values[0]=3;
  else if(selected-5<3)PopupState.values[0]=10;
  else if(selected-8<2)PopupState.values[0]=11;
  else PopupState.values[0]=selected+5;
  break;
 }
 case -1: {
  unsigned selected=PopupState.values[0];
  if(selected==10)PopupState.values[0]=6;
  else if(selected==11)PopupState.values[0]=8;
  else if(selected<3)PopupState.values[0]=10;
  else if(selected-3<2)PopupState.values[0]=11;
  else PopupState.values[0]=selected-5;
  break;
 }
 case -16:goto close;
 case -5:
  if(PopupState.values[0]==10) {
   memset(ShortCutInfoKind,0,10);FreeShortCutIcon();PopupState.values[0]=0;break;
  }
  if(PopupState.values[0]==11) {
 close:
   ClosePopup(); break;
  }
  {
   if(GetMenuStateVal(1)==1)SetShortCut(PopupState.values[0],2,PopupState.values[1],pSelectedItem.items[0]->icon);
   else {
    int selected=PopupState.values[0], page=PopupState.values[1];
    SkillRecord *skills=pSkill.groups[GetMenuStateVal(2)];
    int index=GetMenuStateVal(3);
    SetShortCut(selected,1,page,skills[index].icon+10000);
   }
   ClosePopup();CallPopup(28,0,0);break;
  }
 }
}
