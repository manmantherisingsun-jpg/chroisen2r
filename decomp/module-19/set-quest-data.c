#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/primitive.h"
#include "../include/text.h"
/* Flat quest record, as in the exact QuestValCheck_* units; member names follow
 * include/quest.h, whose byte-field union changes the address bases. */
typedef struct QuestRecord {
    unsigned packedA;
    unsigned packedB;
    unsigned short primaryMap;
    unsigned short alternateMap;
    unsigned short id;
    unsigned short preceding;
    unsigned short nextQuest;
    unsigned short exitMap;
    Byte mainQuest;
    Byte repeatPolicy;
    Byte primaryType;
    Byte primaryA;
    Byte primaryB;
    Byte primaryC;
    Byte primaryD;
    Byte primaryE;
    Byte alternateType;
    Byte alternateA;
    Byte alternateB;
    Byte alternateC;
    Byte rewardKind;
    Byte rewardIndex;
    Byte rewardCount;
    Byte npc;
    Byte job;
    Byte alternateNpc;
    Byte alternateJob;
    Byte required;
    Byte alternateRequired;
    Byte current;
    char mapName[40];
    Byte unk_52[40];
    char targetName[40];
    char rewardName[60];
    char name[50];
    char description[256];
} QuestRecord;

extern QuestRecord Quest[8];
/* Field names describe observed quest parsing and checks; unk_ fields remain unidentified. */
#include <stddef.h>





extern void GetItemGradeName(char *,int);
extern void SystemOut(const char *,unsigned);
extern void getEnemyName(char *,int,int),getEnemyTownName(char *,int);
extern void getItemName(char *,int,int),getMapName(char *,int),getNPCName(char *,int,int);
#ifndef C2R_PORT
extern void *memset(void *,int,unsigned);
extern int sprintf(char *,const char *,...);
extern char *strcpy(char *,const char *);
extern unsigned strlen(const char *);
#endif
_Static_assert(sizeof(QuestRecord) == 528, "quest stride");
_Static_assert(offsetof(QuestRecord, targetName) == 122, "quest target name");
_Static_assert(offsetof(QuestRecord, name) == 222, "quest title");

/* setQuestData 0x7dec8, 1000 bytes */
void setQuestData(int slot) {
    char log[256];
    unsigned kind;
    char *name;
    switch(Quest[slot].primaryType) {
    case 1:case 2:case 3:Quest[slot].required=1;break;
    case 7:case 8:Quest[slot].required=Quest[slot].primaryB;break;
    case 4:case 5:Quest[slot].required=Quest[slot].primaryC;break;
    case 6:case 9:case 10:Quest[slot].required=Quest[slot].primaryA;break;
    }
    if(Quest[slot].required==0)Quest[slot].required=1;
    Quest[slot].current=0;
    switch(Quest[slot].alternateType) {
    case 1:case 2:case 3:Quest[slot].alternateRequired=1;break;
    case 7:case 8:Quest[slot].alternateRequired=Quest[slot].alternateB;break;
    case 4:case 5:Quest[slot].alternateRequired=Quest[slot].alternateC;break;
    case 6:case 9:case 10:Quest[slot].alternateRequired=Quest[slot].alternateA;break;
    }
    if(Quest[slot].alternateRequired==0)Quest[slot].alternateRequired=1;
    if(Quest[slot].alternateType==0) {
        Quest[slot].alternateType=Quest[slot].primaryType;
        Quest[slot].alternateRequired=Quest[slot].required;
        Quest[slot].alternateMap=Quest[slot].primaryMap;
        Quest[slot].alternateA=Quest[slot].primaryA;
        Quest[slot].alternateB=Quest[slot].primaryB;
        Quest[slot].alternateC=Quest[slot].primaryC;
    }
    name=Quest[slot].mapName;
    memset(name,0,40);
    if(Quest[slot].alternateType==11)getEnemyTownName(name,Quest[slot].alternateMap);
    else getMapName(name,Quest[slot].alternateMap);
    sprintf(log,"10~%s~",Quest[0].name);
    SystemOut(log,strlen(Quest[0].name));
    name=Quest[slot].targetName;
    memset(name,0,40);
    switch(Quest[slot].alternateType) {
    case 1:getNPCName(name,Quest[slot].alternateNpc,Quest[slot].alternateJob);break;
    case 2:case 3:case 6:case 9:case 10:getMapName(name,Quest[slot].alternateMap);break;
    case 11:getEnemyTownName(name,Quest[slot].alternateMap);break;
    case 4:
        getNPCName(name,Quest[slot].alternateA,Quest[slot].alternateB);
        if(name[0]==0)getEnemyName(name,Quest[slot].alternateA,Quest[slot].alternateB);
        break;
    case 5:case 7:getItemName(name,Quest[slot].alternateA,Quest[slot].alternateB);break;
    }
    sprintf(log,"11~%s~",Quest[0].name);
    SystemOut(log,strlen(Quest[0].name));
    name=Quest[slot].rewardName;
    memset(name,0,60);
    kind=Quest[slot].rewardKind;
    switch(kind) {
    case 50:
        GetItemGradeName(TEMPchar.text,Quest[slot].rewardIndex);
        sprintf(name,"%s%s",TEMPchar.text,ppStr.rows[632]);break;
    case 51:
        GetItemGradeName(TEMPchar.text,Quest[slot].rewardIndex);
        sprintf(name,"%s%s",TEMPchar.text,ppStr.rows[633]);break;
    case 52:
        GetItemGradeName(TEMPchar.text,Quest[slot].rewardIndex);
        sprintf(name,"%s%s",TEMPchar.text,ppStr.rows[634]);break;
    case 53:
        GetItemGradeName(TEMPchar.text,Quest[slot].rewardIndex);
        sprintf(name,"%s%s",TEMPchar.text,ppStr.rows[635]);break;
    case 54:strcpy(name,ppStr.rows[636]);break;
    case 55:strcpy(name,ppStr.rows[637]);break;
    case 56:strcpy(name,ppStr.rows[638]);break;
    case 57:strcpy(name,ppStr.rows[639]);break;
    case 59:strcpy(name,ppStr.rows[640]);break;
    default:
        if(kind-1>32)break;
        memset(TEMPchar.text,0,255);
        getItemName(TEMPchar.text,kind,Quest[slot].rewardIndex);
        if(Quest[slot].rewardKind>31)sprintf(name,"%s %d%s",TEMPchar.text,(unsigned)Quest[slot].rewardCount,ppStr.rows[641]);
        else strcpy(name,TEMPchar.text);
        break;
    }
    sprintf(log,"12~%s~",Quest[0].name);
    SystemOut(log,strlen(Quest[0].name));
}
