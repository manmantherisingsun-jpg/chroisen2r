#include "../include/geometry.h"
#include "../include/player.h"
#include "../include/graphics-globals.h"
#include "../include/popup.h"
#include "../include/effects.h"
extern unsigned __aeabi_uidiv(unsigned,unsigned);



extern void CallPopup(int kind, int first, int second);
extern void UpgradeJob(void), ClosePopup(void), FreeMainUI(void), SetMenuStateVal(int,int), LoadItemIcon(void *,int,int);
extern int GetMenuStateVal(int),CallEffectSet(int,int,int,int,int),GetHScreenSizeX(void),GetHScreenSizeY(void);
extern void setDescript(int,int,int,int,int,int,int,int,int,unsigned short *,int *);
/* KeySelectChangeJob 0x9437c, 396 bytes */
void KeySelectChangeJob(int key) {
    switch(key) {
    case -5: {
        int effect;
        if(!Xion.record.jobAdvancement)Xion.record.job=__aeabi_uidiv(Xion.record.job,3)*3+PopupState.values[0];
        UpgradeJob();
        ClosePopup();CallPopup(68,0,0);
        if(GetMenuStateVal(0)!=9)FreeMainUI();
        effect=CallEffectSet(292,ScreenSize_Scoped.values[0]/2,ScreenSize_Scoped.values[1]/2-70,1,1);
        if(effect>=0)EffSet.records[effect].frame=0;
        SetMenuStateVal(-1,1);SetMenuStateVal(-1,2);SetMenuStateVal(-1,3);
        LoadItemIcon(Xion.bytes+48,Xion.record.bagCapacity[0],0);
        break;
    }
    case -3:
        if(PopupState.values[0]>0){
            unsigned char job=--PopupState.values[0]+__aeabi_uidiv(Xion.record.job,3)*3;
            int x=GetHScreenSizeX()-95*m_scale;
            setDescript(4,job,x,GetHScreenSizeY()-40*m_scale,187*m_scale,140*m_scale,15*m_scale,1,10,0,PopupState.values+1);
            PopupState.values[1]=0;
        }
        break;
    case -4:
        if(PopupState.values[0]<2){
            unsigned char job=++PopupState.values[0]+__aeabi_uidiv(Xion.record.job,3)*3;
            int x=GetHScreenSizeX()-95*m_scale;
            setDescript(4,job,x,GetHScreenSizeY()-40*m_scale,187*m_scale,140*m_scale,15*m_scale,1,10,0,PopupState.values+1);
            PopupState.values[1]=0;
        }
        break;
    case -2:PopupState.values[1]++;break;
    case -1:PopupState.values[1]--;break;
    }
}
/* KeySelectChangeJobTemp 0x945ac, 408 bytes */
void KeySelectChangeJobTemp(int key) {
    switch(key) {
    case -5: {
        int effect;
        if(!Xion.record.jobAdvancement)Xion.record.job=__aeabi_uidiv(Xion.record.job,3)*3+PopupState.values[0];
        UpgradeJob();
        UpgradeJob();
        ClosePopup();CallPopup(68,0,0);
        CallPopup(167,0,0);
        if(GetMenuStateVal(0)!=9)FreeMainUI();
        effect=CallEffectSet(292,ScreenSize_Scoped.values[0]/2,ScreenSize_Scoped.values[1]/2-70,1,1);
        if(effect>=0)EffSet.records[effect].frame=0;
        SetMenuStateVal(-1,1);SetMenuStateVal(-1,2);SetMenuStateVal(-1,3);
        LoadItemIcon(Xion.bytes+48,Xion.record.bagCapacity[0],0);
        break;
    }
    case -3:
        if(PopupState.values[0]>0){
            unsigned char job=--PopupState.values[0]+__aeabi_uidiv(Xion.record.job,3)*3;
            int x=GetHScreenSizeX()-95*m_scale;
            setDescript(4,job,x,GetHScreenSizeY()-40*m_scale,187*m_scale,140*m_scale,15*m_scale,1,10,0,PopupState.values+1);
            PopupState.values[1]=0;
        }
        break;
    case -4:
        if(PopupState.values[0]<2){
            unsigned char job=++PopupState.values[0]+__aeabi_uidiv(Xion.record.job,3)*3;
            int x=GetHScreenSizeX()-95*m_scale;
            setDescript(4,job,x,GetHScreenSizeY()-40*m_scale,187*m_scale,140*m_scale,15*m_scale,1,10,0,PopupState.values+1);
            PopupState.values[1]=0;
        }
        break;
    case -2:PopupState.values[1]++;break;
    case -1:PopupState.values[1]--;break;
    }
}
