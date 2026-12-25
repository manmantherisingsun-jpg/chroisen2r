#include "../include/entity.h"
/* Signed byte promotion preserves the control-stack scan. */

extern int GetAIState(int), GetStanceChangeSkillIndex(int,int,int), getSkillVal(int);
extern void SetAIStateKey(int,int), SetEntityMotionFrame(int,int);
/* AddControlStack 0x35fc8, 336 bytes */
void AddControlStack(int key) {
 int n;
 for(n=0;n<7;n++) if (!gEntity.entities[0].controlQueue[n]) break;
 if(key % 40 == 5) {
  if(n==0) {
   if(GetAIState(0)==0 || GetAIState(0)==1) SetAIStateKey(0,5);
   else {
    if(GetAIState(0)==5 && GetStanceChangeSkillIndex(0,gEntity.entities[0].weaponKind*40+6,0)) gEntity.entities[0].controlQueue[0]=6;
    else if(GetAIState(0)==6 && GetStanceChangeSkillIndex(0,gEntity.entities[0].weaponKind*40+7,0)) gEntity.entities[0].controlQueue[0]=7;
    else if(GetAIState(0)==7 && GetStanceChangeSkillIndex(0,gEntity.entities[0].weaponKind*40+8,0)) gEntity.entities[0].controlQueue[0]=8;
   }
  } else if(n==1) {
   if(gEntity.entities[0].controlQueue[0]==6 && GetStanceChangeSkillIndex(0,gEntity.entities[0].weaponKind*40+7,0)) gEntity.entities[0].controlQueue[1]=7;
   else if(gEntity.entities[0].controlQueue[0]==7 && GetStanceChangeSkillIndex(0,gEntity.entities[0].weaponKind*40+8,0)) gEntity.entities[0].controlQueue[1]=8;
  }
 } else {
  SetAIStateKey(0,key);
  SetEntityMotionFrame(-1,0);
  gEntity.entities[0].repeatCount=getSkillVal(178)/10;
  gEntity.entities[0].unk_1100=1;
  gEntity.entities[0].actionFrame=255;
 }
}
