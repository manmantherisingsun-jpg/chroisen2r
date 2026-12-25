#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/menu-state.h"
#include "../include/player.h"
#include "../include/item.h"
struct NetNoticeData {
    unsigned char unk_0[8];
    unsigned char unk_8;
};
struct NetData {
    unsigned char unk_0[214];
    unsigned char goldInput[11];
    unsigned char unk_e1[6];
    unsigned char unk_e7;
};


extern struct NetNoticeData NetNotice;
extern struct NetData gNetData;


extern int GetMenuStateDepth(void),GetMenuStateVal(int),CanSave(void),GetGold(void);
extern void CallPopup(int kind, int first, int second);
extern void SetMenuStateVal(int,int), NetRequest(int,int,int), LoadItemIcon(void *,int,int), KeyPresentBox(int), KeyDungeonRecordSearch(int);
#ifndef C2R_PORT
extern void *memset(void *,int,unsigned);
#endif
/* KeyNetMenu 0x5edac, 472 bytes */
/* navigate network actions and their save checks. */
void KeyNetMenu(int key) {
    int val;
    if(GetMenuStateDepth()==2) {
        val=GetMenuStateVal(2);
        switch(key) {
        case -2:
            val+=2;
            if(val>4) {val-=10;while(val<0)val+=2;}
            SetMenuStateVal(val,2);break;
        case -1:
            val-=2;
            if(val<0) {val+=10;while(val>4)val-=2;}
            SetMenuStateVal(val,2);break;
        case -4:case -3:
            val=(val^1)<=4 ? val^1 : val;
            SetMenuStateVal(val,2);break;
        case -5:
            switch(GetMenuStateVal(2)) {
            case 0:NetNotice.unk_8=1;break;
            case 1:
                switch(CanSave()) {
                case 1:CallPopup(95,16,0);break;
                case 2:CallPopup(95,17,0);break;
                case 3:CallPopup(95,18,0);break;
                default:SetMenuStateVal(0,3);break;
                }break;
            case 2:
                switch(CanSave()) {
                case 1:CallPopup(95,16,0);break;
                case 2:CallPopup(95,17,0);break;
                case 3:CallPopup(95,18,0);break;
                default:gNetData.unk_e7=0;NetRequest(7,0,0);break;
                }break;
            case 3:SetMenuStateVal(0,3);break;
            case 4:SetMenuStateVal(5,1);break;
            }break;
        case -16:SetMenuStateVal(5,1);break;
        }
    } else if(GetMenuStateDepth()>2) {
        val=GetMenuStateVal(2);
        switch(val) {
        case 1:
            switch(key) {
            case -1:SetMenuStateVal((GetMenuStateVal(3)+2)%3,3);break;
            case -2:SetMenuStateVal((GetMenuStateVal(3)+1)%3,3);break;
            case -5:
                if(GetMenuStateVal(3)==0) {
                    SetMenuStateVal(7,1);
                    LoadItemIcon(Xion.record.items,Xion.record.bagCapacity[GetMenuStateVal(2)],0);
                    SetMenuStateVal(0,2);
                } else if(GetMenuStateVal(3)==1) {
                    if(GetGold()==0)CallPopup(95,9,0);
                    else {SetMenuStateVal(1,2);memset(gNetData.goldInput,0,sizeof(gNetData.goldInput));tPresentGoldInput=1;}
                } else SetMenuStateVal(val,2);
                break;
            case -16:SetMenuStateVal(val,2);break;
            }
            break;
        case 2:KeyPresentBox(key);break;
        case 3:KeyDungeonRecordSearch(key);break;
        }
    }
}
