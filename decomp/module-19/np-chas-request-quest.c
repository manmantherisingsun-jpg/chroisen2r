#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/quest.h"
#include "../include/primitive.h"
#include "../include/file.h"
#include "../include/entity.h"
#include "../include/player.h"
#include "../include/world-globals.h"
#include "../include/language.h"
/* Field names describe observed quest parsing and checks; unk_ fields remain unidentified. */
#include <stddef.h>








extern int IsCompleteSubQuest(int),IsCompletePrecedeQuest(int),IsHasQuest(int);
extern int IsCorrectQuestNPC(Entity*,int,int);


extern _Bool FileOpen(const char *path, int mode);
extern int FileClose(void), setQuestData(int);
extern int QuestValCheck_GetItem(unsigned kind, unsigned item, int unused);
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned), *memset(void *, int, unsigned);
extern char *strcpy(char *, const char *);
#endif
_Static_assert(sizeof(QuestRecord) == 528, "quest stride");
_Static_assert(offsetof(QuestRecord, name) == 222, "quest name offset");
_Static_assert(sizeof(Entity) == 4356, "entity stride");
_Static_assert(offsetof(Entity, type) == 4341, "entity kind");

/* NPChasRequestQuest 0x7ea08, 716 bytes */
void NPChasRequestQuest(void) {
 QuestRecord record;
 int count;
 int id;
 int entityIndex;
 Byte *source;
 Byte *text;
 unsigned short length;
 int enabled;
 FileOpen("data/squest.dat",1);
 count=(FilePoint.data[1]+FilePoint.data[2]*256)>>2;
 for(entityIndex=1;entityIndex<gEntityCount;entityIndex++)gEntity.entities[entityIndex].subQuestCount=0;
 for(id=0;id<count;id++){
  source=FilePoint.data+FilePoint.data[id*4+2]*256+FilePoint.data[id*4+1];
  memset(&record,0,sizeof(record));
    record.id = id;
    record.mainQuest = source[0];
    record.repeatPolicy = source[1];
    record.preceding = source[2] + source[3] * 256;
    record.nextQuest = source[4] + source[5] * 256;
    enabled = source[6];
    record.primaryType = source[9];
    record.primaryMap = source[10] + source[11] * 256;
    record.primaryA = source[12];
    record.primaryB = source[13];
    record.primaryC = source[14];
    record.primaryD = source[15];
    record.primaryE = source[16];
    record.packedA = source[17] + (source[18] << 8) + (source[19] << 16) + (source[20] << 24);
    record.packedB = source[21] + (source[22] << 8) + (source[23] << 16) + (source[24] << 24);
    record.rewardKind = source[25];
    record.rewardIndex = source[26];
    record.rewardCount = source[27];
    record.npc = source[28];
    record.job = source[29];
    record.alternateNpc = source[30];
    record.alternateJob = source[31];

  length=source[32]+source[33]*256;
  memset(record.name,0,50);
  if(length>50)strcpy(record.name,"Quest NameLen Over");
  else memcpy(record.name,source+34,length);
  text=source+length+34;
  length=text[0]+text[1]*256;
  memset(record.description,0,256);
  if(length>255)strcpy(record.description,"Quest DescLen Over");
  else memcpy(record.description,text+2,length);
  /* Retail reads the first loaded quest slot here, not the parsed record. */
  switch(Quest.records[0].primaryType) {
  case 1:case 2:case 3:case 7:case 8:record.required=1;break;
  case 4:case 5:record.required=record.primaryA;break;
  case 6:record.required=record.primaryA;break;
  }
  if(enabled==1 && record.repeatPolicy!=255 && record.mainQuest<Xion.record.mainQuest &&
     (record.repeatPolicy!=1 || IsCompleteSubQuest(id)!=1) &&
     IsCompletePrecedeQuest(record.preceding)!=0 && IsHasQuest(id)!=1){
      for(entityIndex=1;entityIndex<gEntityCount;entityIndex++){
          if(gEntity.entities[entityIndex].type==255 && IsCorrectQuestNPC(&gEntity.entities[entityIndex],record.npc,record.job)!=0){
              gEntity.entities[entityIndex].subQuestCount++;break;
          }
      }
  }
 }
 FileClose();
}
