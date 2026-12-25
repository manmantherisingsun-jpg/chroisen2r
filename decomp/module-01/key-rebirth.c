#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/world-tags.h"
#include "../include/event-state.h"
#include "../include/quest.h"
#include "../include/options.h"
#include "../include/entity.h"
#include "../include/player.h"

extern unsigned char TelePortTag[];



extern void ClosePopup(void),CheckAchieve(int,int),SetTag(void*,int,int),SaveOption(void),ResetSkill(void),FreeSkill(int);
#ifndef C2R_PORT
extern void *memset(void*,int,unsigned);
#endif
/* KeyREBIRTH 0x21f24, 368 bytes */
void KeyREBIRTH(int key) {
 int i;
 if(key!=-5)return;
 ClosePopup();
 Xion.record.mainQuest=-1;Xion.record.questAction=12;Xion.record.rebirth++;
 CheckAchieve(1,1);
 MyOption.record.rebirthUnlock=1;
 Xion.record.rebirthLevel=gEntity.entities[0].unsignedLevel;
 Xion.record.attributePoints+=10;
 TelePortTag[0]=0;SetTag(TelePortTag,6,1);
 memset(EnemyTownTelePortTag,0,3);
 DungeonTelePortTag[0]=0;DungeonTelePortTag[1]=0;
 memset(Xion.record.completedQuests,0,40);
 memset(Xion.record.sudden,0,30);
 for(i=1;i<8;i++) {memset(Quest.records+i,0,sizeof(QuestRecord));Quest.records[i].id=65535;}
 SetTag(TelePortTag,0,1);SaveOption();ResetSkill();
 Xion.record.job=Xion.record.job/3*3;Xion.record.jobAdvancement=0;
 FreeSkill(3);FreeSkill(2);FreeSkill(1);
 nEventVal=51;nEventVal_D=0;nEventFlag=1;
}
