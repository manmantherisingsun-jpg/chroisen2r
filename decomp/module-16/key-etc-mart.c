#include "../include/item-banks.h"
#include "../include/entity.h"
#include "../include/player.h"
#include "../include/item-globals.h"




extern int GetMenuStateVal(int),GetMenuStateVal2(int),getSelectedNpcMenu(int,int),LoadMartItem(int,int,int,int,int);
extern void SetSound(unsigned char value);
extern void BuyItem(void), SetMenuStateVal(int,int), SetMenuStateVal2(int,int), SetpSelectedItem(void *), LoadItemIcon(void *,int,int);
/* KeyETCMart 0x77838, 532 bytes */
void KeyETCMart(int key) {
 int n,old;
 switch(key) {
 case -16:SetMenuStateVal(-1,1);SetSound(130);goto scroll;
 case 35:Xion.bytes[0x8805]^=1;goto scroll;
 case -5:BuyItem();SetSound(130);goto scroll;
 case -2:old=GetMenuStateVal(2);n=old+5;if(LoadItemCount<=n)for(n=old-495;n<0;n+=5){};goto update;
 case -1:old=GetMenuStateVal(2);n=old-5;if(n<0)for(n=old+495;n>=LoadItemCount;n-=5){};
update:SetMenuStateVal(n,2);goto detail;
 case -4:n=GetMenuStateVal(2);n=n+1;if(LoadItemCount<=n)n=0;SetMenuStateVal(n,2);goto detail;
 case -3:n=GetMenuStateVal(2)-1;if(n<0)n=LoadItemCount-1;SetMenuStateVal(n,2);break;
 default:goto scroll;
 }
detail:
 n=GetMenuStateVal(2);old=GetMenuStateVal2(2);
 SetpSelectedItem(&MartItem.records[n-old*5]);
scroll:
 old=GetMenuStateVal2(2);n=GetMenuStateVal(2);
 if(old+4<n/5) {
  n=GetMenuStateVal(2);SetMenuStateVal2(n/5-4,2);
  int ent=gEntity.entities[*(int *)(Xion.bytes+0x86f8)].dialogue;
  n=GetMenuStateVal(1);n=getSelectedNpcMenu(ent,n);old=GetMenuStateVal2(2);
  LoadItemCount=LoadMartItem(n,0,old,0,200);LoadItemIcon(MartItem.records,25,0);
 }
 n=GetMenuStateVal(2);old=GetMenuStateVal2(2);
 if(n/5<old) {
  n=GetMenuStateVal(2);SetMenuStateVal2(n/5,2);
  int ent=gEntity.entities[*(int *)(Xion.bytes+0x86f8)].dialogue;
  n=GetMenuStateVal(1);n=getSelectedNpcMenu(ent,n);old=GetMenuStateVal2(2);
  LoadItemCount=LoadMartItem(n,0,old,0,200);LoadItemIcon(MartItem.records,25,0);
 }
}
