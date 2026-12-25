#include "../include/event.h"
#include "../include/audio-state.h"
#include "../include/menu-state.h"
#include "../include/input-state.h"
#include "../include/menu.h"
#include "../include/options.h"
#include "../include/primitive.h"
#include "../include/entity.h"
#include "../include/player.h"



#define CONCAT22(a,b) (((UInt)(a)<<16)|(unsigned short)(b))
extern unsigned char NetNotice[] __attribute__((aligned(4))),NetProcessing[] __attribute__((aligned(4)));
extern int EventControl();
extern int GetAIState();
extern int GetMenuStateVal();
extern int GetPopup();
extern int KeyCharacterSelect();
extern int KeyChroShop();
extern int KeyDungeonMap();
extern int KeyGAMING();
extern int KeyMagicGive();
extern int KeyMainMenu();
extern int KeyNetNotice();
extern int KeyNpcMenu();
extern int KeyPopup();
extern int KeyStrenthen();
extern int KeySubWayMap();
extern int KeyTitleMenu();
extern int KeyWorldMap();
extern int KeyXionDead();
extern int NetOK();
extern int SetAIState();
extern int SetMenuStateVal();
extern int TouchSpecialPopup();
extern int keyOptions();










/* KeyProc 0x57488, 632 bytes */
void KeyProc(int event,int key) {
    if(NextState.ticks>=0 || *(char *)NetProcessing)return;
    if(event==2)IOProcessing=1;
    if(*(signed char *)(Xion.bytes+0x8825)>0)return;
    if(event==2) {
        if(CantDoubleKey==1)return;
        if(CantDoubleKey==0)CantDoubleKey=1;
    }
    if(GetPopup()!=170 && GetPopup()!=172 && GetPopup()!=173) {
        if(key==50)key=-1;
        else if(key==56)key=-2;
        else if(key==52)key=-3;
        else if(key==54)key=-4;
        else if(key==53)key=-5;
    }
    if(MyOption.bytes[0x67]==1) {
        switch(key) {
        case -1:key=-3;break;
        case -2:key=-4;break;
        case -3:key=-2;break;
        case -4:key=-1;break;
        }
    }
    if(Pause) {Pause=0;return;}
    if(GetPopup()!=0 && event==2) {KeyPopup(key);return;}
    int special=999;
    if(nSecialPopupKind!=special && (unsigned)(nSecialPopupKind+1)>2) {
        TouchSpecialPopup(special,special);return;
    }
    switch(event) {
    case 2:
        if(NetNotice[8]==1){KeyNetNotice(key);return;}
        switch(GetMenuStateVal(0)) {
        case 9:KeyMainMenu(key);break;
        case 10:case 11:keyOptions(key);break;
        case 1:if(NetOK(1)==1) {SetMenuStateVal(6,0);}break;
        case 6:KeyTitleMenu(key);break;
        case 3:KeyCharacterSelect(key);break;
        case 12:KeyNpcMenu(key);break;
        case 7:EventControl(key);break;
        case 2:KeyGAMING(key);break;
        case 22:KeyStrenthen(key);break;
        case 21:KeyMagicGive(key);break;
        case 16:KeyXionDead(key);break;
        case 13:KeySubWayMap(key);break;
        case 14:KeyWorldMap(key);break;
        case 15:KeyDungeonMap(key);break;
        case 20:KeyChroShop(key);break;
        }
        break;
    case 3:
        if(GetPopup()==0) {
            switch(GetMenuStateVal(0)) {
            case 7:DESet.bytes[0x583]=0;DESet.bytes[0x580]=1;break;
            case 2:
                switch(key) {
                case -1:
                    if(!gEntity.entities[0].stepFlagFirst && GetAIState(0)==1)SetAIState(0,0);
                    break;
case -2:
                    if(!gEntity.entities[0].stepFlagFirst && GetAIState(0)==1)SetAIState(0,0);
                    break;
case -3:
                    if(!gEntity.entities[0].stepFlagFirst && GetAIState(0)==1)SetAIState(0,0);
                    break;
case -4:
                    if(!gEntity.entities[0].stepFlagFirst && GetAIState(0)==1)SetAIState(0,0);
                    break;
                }
            }
        }
        return;
    }
    if(event==2)IOProcessing=0;
}
