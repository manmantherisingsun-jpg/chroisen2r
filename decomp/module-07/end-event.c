#include "../include/entity.h"
#include "../include/player.h"
#include "../include/event-globals.h"


extern void FreeEvent(void),SetAIState(int,int),SetMenuStateVal(int,int),resetEvent(int);
extern void FreeMainUI(void),FreeTitleNameStr(void),LoadMainUI(void);

/* EndEvent 0x3f6dc, 128 bytes */
void EndEvent(void) {
    FreeEvent();
    SetAIState(0,0);
    SetMenuStateVal(2,0);
    resetEvent(0);
    FreeMainUI();
    FreeTitleNameStr();
    if(EventScriptKind==1) {
        SetMenuStateVal(12,0);
        SetMenuStateVal(0,1);
        LoadMainUI();
    }
    Xion.halves[0x43b2]=gEntity.entities[0].unsignedX;
    Xion.halves[0x43b3]=gEntity.entities[0].unsignedY;
}
