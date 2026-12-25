#include "../include/menu-state.h"
#include "../include/entity.h"
#include "../include/player.h"
#include "../include/graphics-globals.h"
#include "../include/popup.h"

extern unsigned char PrevQuest[] __attribute__((aligned(4)));

extern void CallPopup(int kind, int first, int second);
extern int SaveData(int slot);
extern void GetExp(int), AddGold(int), SetTempSavedItem(int,int,int), LoadMainUI(void), ClosePopup(void), CheckNCallNewSubQuest(int);
extern int getItemKind(int kind,unsigned number,int count);
extern int SetQuestPrizeSelectedItem(int,int,int), GetHScreenSizeX(void), GetHScreenSizeY(void);
extern void setDescript(int,int,int,int,int,int,int,int,int,unsigned short *,void *);
/* KeyMainQuestPop 0x7f300, 452 bytes */
void KeyMainQuestPop(int key) {
    if(key!=-5)return;
#ifdef C2R_PORT
    extern int port_game_quest(int,unsigned);
    extern void port_game_rewarded(int);
    int reward = port_game_quest(0,Xion.record.mainQuest);
    if (!reward) return;
#endif
    if(*(short *)(Xion.bytes+0x8704)==0 && gEntity.entities[0].level==1)SaveData(SelectedSaveSlot);
    if(*(int *)(PrevQuest+4)) {GetExp(*(int *)(PrevQuest+4));*(int *)(PrevQuest+4)=0;}
    if(*(int *)PrevQuest) {AddGold(*(int *)PrevQuest);*(int *)PrevQuest=0;}
    unsigned kind=PrevQuest[60];
    if(kind) {
        if(kind<=33) {
            if(getItemKind(kind,PrevQuest[61],PrevQuest[62])==-1)SetTempSavedItem(PrevQuest[60],PrevQuest[61],PrevQuest[62]);
        } else if(kind==50)CallPopup(160,0,SetQuestPrizeSelectedItem(1,PrevQuest[61],PrevQuest[62]));
        else if(kind==51)CallPopup(161,0,SetQuestPrizeSelectedItem(2,PrevQuest[61],PrevQuest[62]));
        else if(kind==52)CallPopup(162,0,SetQuestPrizeSelectedItem(1,PrevQuest[61],PrevQuest[62]));
        else if(kind==53)CallPopup(163,0,SetQuestPrizeSelectedItem(2,PrevQuest[61],PrevQuest[62]));
        else if(kind==54)CallPopup(164,0,0);
        else if(kind==55)CallPopup(165,0,0);
        else if(kind==56) {
            CallPopup(166,0,0);LoadMainUI();
            unsigned char value=(Xion.bytes[0x8802]/3u)*3;
            int x=GetHScreenSizeX()-m_scale*95;
            int y=GetHScreenSizeY()-m_scale*40;
            setDescript(4,value,x,y,m_scale*187,m_scale*140,m_scale*15,1,10,0,PopupState.values+1);
        } else if(kind==57)CallPopup(167,0,0);
        else if(kind==59)CallPopup(168,0,0);
    }
    ClosePopup();CheckNCallNewSubQuest(0);
#ifdef C2R_PORT
    port_game_rewarded(reward);
#endif
}
