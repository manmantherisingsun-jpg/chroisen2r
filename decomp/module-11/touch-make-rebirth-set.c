#include "../include/port-integer.h"
#include "../include/item-banks.h"
#include "../include/options.h"
#include "../include/player.h"
#include "../include/item-globals.h"
extern int GetMenuStateDepth(void),GetMenuStateVal(int),GetMenuStateVal2(int);
extern void SetMenuStateVal(int,int),SetpSelectedItem(void *),LoadItemIcon(void *,int,int);
extern void KeyExInven2(int),KeyMainMenuInven(int),KeyMakeRebirthSet(int,int);
extern int LoadMakeRebirthSet(int,int);

struct Bags { unsigned char pad[5],count; };
void TouchExInven2(int area) {
    int depth=GetMenuStateDepth();
    switch(depth) {
    case 3: {
        if((unsigned)(area-6)<=4) {
            if((int)area-5>MyOption.bytes[147])return;
            area -= 6; SetMenuStateVal(area,3);
            LoadItemIcon(ExinvenData.records,25,area*25);
        } else if((unsigned)(area-11)<=24) {
            KeyExInven2(-5);SetMenuStateVal(area-11,4);
            int page=GetMenuStateVal(3),slot=GetMenuStateVal(4);
            SetpSelectedItem(&ExinvenData.records[page*25+slot]);
        } else if(area==36)KeyMainMenuInven(35);
    break; }
    case 4: {
        if((unsigned)(area-6)<=4) {
            if((int)area-5>MyOption.bytes[147])return;
            KeyExInven2(-16);area -= 6; SetMenuStateVal(area,3);
            LoadItemIcon(ExinvenData.records,((struct Bags *)((uintptr_t)Xion.bytes+area+0x87f8))->count,area*25);
        } else if((unsigned)(area-11)<=24) {
            if((unsigned)GetMenuStateVal(4)==area-11)KeyExInven2(-5);
            else {
                SetMenuStateVal(area-11,4);
                int page=GetMenuStateVal(3),slot=GetMenuStateVal(4);
                SetpSelectedItem(&ExinvenData.records[page*25+slot]);
            }
        }
    }
    }
}
void TouchMakeRebirthSet(int area,int kind) {
    if(GetMenuStateDepth()==2) {
        if((unsigned)(area-6)<=3) {
            area -= 6; SetMenuStateVal(area,2);
            LoadItemCount=LoadMakeRebirthSet(kind,area*3);
            LoadItemIcon(MartItem.records,LoadItemCount,0);
        } else if((unsigned)(area-11)<=24) {
            KeyMakeRebirthSet(-5,kind);SetMenuStateVal(area-11,3);
            int slot=GetMenuStateVal(3),page=GetMenuStateVal2(3);
            SetpSelectedItem(&MartItem.records[slot-page*5]);
        }
    } else if(GetMenuStateDepth()==3) {
        if((unsigned)(area-6)<=3) {
            KeyMakeRebirthSet(-16,kind);area -= 6; SetMenuStateVal(area,2);
            LoadItemCount=LoadMakeRebirthSet(kind,area*3);
            LoadItemIcon(MartItem.records,LoadItemCount,0);
        } else if((unsigned)(area-11)<=24) {
            int slot=GetMenuStateVal(3),page=GetMenuStateVal2(3);
            if((unsigned)(slot-page*5)==area-11)KeyMakeRebirthSet(-5,kind);
            else {
                SetMenuStateVal(area-11+GetMenuStateVal2(3)*5,3);
                slot=GetMenuStateVal(3);page=GetMenuStateVal2(3);
                SetpSelectedItem(&MartItem.records[slot-page*5]);
            }
        }
    }
}
