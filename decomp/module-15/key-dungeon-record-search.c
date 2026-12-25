#include "../include/network-state.h"
/* Original menu controllers from the v5 export. */
extern int GetMenuStateDepth(void), GetMenuStateVal(int), GetMenuStateVal2(int);
extern void SetMenuStateVal(int,int), SetMenuStateVal2(int,int);
extern void CallPopup(int kind, int first, int second);
extern void NetRequest(int,int,int);

struct NetData { unsigned char prefix[20]; int selection,mode; };
extern struct NetData gNetData;
/* KeyDungeonRecordSearch 0x6a01c, 348 bytes */
void KeyDungeonRecordSearch(int key) {
    int selected;
    if (GetMenuStateDepth() == 3) {
        switch (key) {
        case -5:
            if (GetMenuStateVal(3) > 25) {
                int odd=GetMenuStateVal(3)&1;
                if(!odd) { CallPopup(95,57,odd); return; }
            }
            gNetData.selection = GetMenuStateVal(3)/2;
            gNetData.mode = 1;
            if (GetMenuStateVal(3)&1) gNetData.mode=2;
            RankingKind=0;
            NetRequest(16,0,0); return;
        case -16: SetMenuStateVal(-1,2); return;
        case -2:
            selected=GetMenuStateVal(3)+2;
            if (selected-GetMenuStateVal2(3)*2>7)
                SetMenuStateVal2(GetMenuStateVal2(3)+1,3);
            if(selected>31) { selected &=1; SetMenuStateVal2(0,3); }
            goto set_selected;
        case -1:
            selected=GetMenuStateVal(3)-2;
            if(selected<0) {
                selected+=100;
                while(selected>31) selected-=2;
                SetMenuStateVal2(12,3);
            }
            if(GetMenuStateVal2(3)*2>selected)
                SetMenuStateVal2(GetMenuStateVal2(3)-1,3);
set_selected:
            SetMenuStateVal(selected,3); return;
        case -4: case -3: SetMenuStateVal(GetMenuStateVal(3)^1,3); return;
        default: return;
        }
    } else {
        switch(key) {
        case -16: case -5:
            if(!GetMenuStateVal(4)) SetMenuStateVal(-1,3);
            else { if(RankingKind==1) NetRequest(16,0,0); else NetRequest(30,0,0); }
            break;
        case -4: case -3: SetMenuStateVal(GetMenuStateVal(4)^1,4); break;
        }
    }
}

