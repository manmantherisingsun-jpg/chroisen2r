#include "../include/selected-items.h"
#include "../include/popup.h"


extern int GetGold(void),GetPopup(void),GetItCount(void*);
extern void CallPopup(int kind, int first, int second);
extern void ClosePopup(void);
/* KeyPopupSelectCount 0x17b4c, 364 bytes */
void KeyPopupSelectCount(int key) {
 int tens,ones,value;
 PopupRecord *popup;
 switch(key) {
 case -5:
  if(PopupState.values[0]==0){PopupState.values[0]=1;break;}
  if(GetGold()<pSelectedItem.items[0]->signedPrice*PopupState.values[0] && GetPopup()==130) {
   ClosePopup();CallPopup(7,0,0);break;
  }
  PopupState.values[1]=0;
  value=PopupState.values[0];
  if(GetPopup()==131) {ClosePopup();CallPopup(11,0,value);}
  else if(GetPopup()==132){ClosePopup();CallPopup(62,0,value);}
  else {ClosePopup();CallPopup(6,0,value);}
  break;
 case -16: PopupState.values[1]=0;ClosePopup();break;
 case -4: case -3: PopupState.values[1]^=1;break;
 case -1:
  popup=&PopupState.records[0];
  tens=popup->first/10;ones=popup->first%10;
  if(popup->second==1){if(tens==0)tens=10;tens--;}
  else {if(ones==0)ones=10;ones--;}
  popup->first=tens*10+ones;
  if(GetPopup()==132 && popup->first>GetItCount(pSelectedItem.items[0]))popup->first=GetItCount(pSelectedItem.items[0]);
  if(GetPopup()==131 && popup->first>GetItCount(pSelectedItem.items[0]))popup->first=GetItCount(pSelectedItem.items[0]);
  break;
 case -2:
  popup=&PopupState.records[0];
  tens=popup->first/10;ones=popup->first%10;
  if(popup->second==1){if(tens==9)tens=-1;tens++;}
  else {if(ones==9)ones=-1;ones++;}
  popup->first=tens*10+ones;
  if(GetPopup()==132 && popup->first>GetItCount(pSelectedItem.items[0]))popup->first=GetItCount(pSelectedItem.items[0]);
  if(GetPopup()==131 && popup->first>GetItCount(pSelectedItem.items[0]))popup->first=GetItCount(pSelectedItem.items[0]);
  break;
 }
}
