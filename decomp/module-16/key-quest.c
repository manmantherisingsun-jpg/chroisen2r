#include "../include/menu.h"
#include "../include/entity.h"
#include "../include/player.h"


#include "../include/sub-quest.h"

extern int GetMenuStateDepth(void),GetMenuStateVal(int),LoadSubQuestEvent(unsigned short,int),LoadSubQuest(unsigned short);
extern void CallPopup(int kind, int first, int second);
extern void SetMenuStateVal(int,int), NPChasRequestQuest(void), LoadNPCQuestList(int);
/* KeyQuest */
void KeyQuest(int key) {
    switch(key) {
    case -16:
        SetMenuStateVal(-1,1);
        break;
    case -5: {
        int depth=GetMenuStateDepth();
        int slot=GetMenuStateVal(depth);
        int result=LoadSubQuestEvent(NPCSubQuest[slot].id,0);
        if(result==0) {
            depth=GetMenuStateDepth();slot=GetMenuStateVal(depth);
            result=LoadSubQuest(NPCSubQuest[slot].id);
            if(result>0) {
                CallPopup(121,result,0);SetMenuStateVal(-1,1);NPChasRequestQuest();LoadNPCQuestList(0);
            }
        } else if(result==-1) CallPopup(67,0,0);
        break;
    }
    case -1: {
        int depth=GetMenuStateDepth();
        int d=GetMenuStateDepth();
        MenuState.records[depth].value=GetMenuStateVal(d)-1;
        depth=GetMenuStateDepth();
        if(MenuState.records[depth].value<0){depth=GetMenuStateDepth();MenuState.records[depth].value=0;}
        break;
    }
    case -2: {
        int depth=GetMenuStateDepth();
        int d=GetMenuStateDepth();
        MenuState.records[depth].value=GetMenuStateVal(d)+1;
        depth=GetMenuStateDepth();
        int actor=Xion.record.npc;
        if(MenuState.records[depth].value>=gEntity.entities[actor].subQuestCount) {
            depth=GetMenuStateDepth();
            actor=Xion.record.npc;
            MenuState.records[depth].value=gEntity.entities[actor].subQuestCount-1;
        }
        break;
    }
    }
}
