#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/buff.h"
#include "../include/item-tables.h"
#include "../include/event.h"
#include "../include/dungeon.h"
#include "../include/entity.h"
#include "../include/player.h"
/* InitGameData (0x92678), called before save deserialization. */


extern unsigned char  PrevQuest[], SelectedShortCut;
extern unsigned char CurrentDirect;



#ifndef C2R_PORT
extern void *memset(void *, int, unsigned);
#endif
extern int SetAIState();
extern void FreeSkill(int), InitParticle(void);
/* InitGameData 0x92678, 404 bytes */
void InitGameData(void) {
    Buff.records[0].remaining = 0;
    Buff.records[1].remaining = 0;
    Buff.records[2].remaining = 0;
    Buff.records[3].remaining = 0;
    Buff.records[4].remaining = 0;
    Buff.records[5].remaining = 0;
    memset(ItemCoolTime.records, 0, 16);
    memset(PrevQuest, 0, 64);
    memset(ShortCutInfoKind, 0, 10);
    SelectedShortCut = 0;
    Xion.record.selectedTitle = 0;
    CurrentDirect = 255;
    SetAIState(0, (unsigned char)0);
    Xion.record.minimapMode = 1;
    Xion.record.unk_8840[0] = 255;
    gEntity.entities[0].aiKey = 65535;
    MyDungeon.active = 0;
    Xion.record.showDescription = 1;
    gEntity.entities[0].repeatCount = 0;
    gEntity.entities[0].repeatActive = 0;
    gEntity.entities[0].hitCooldown = 0;
    *(unsigned short *)(Xion.bytes + 0x8744) = 0;
    Xion.record.unk_880f[5] = 0;
    Xion.record.attackBonus = 0;
    Xion.record.rebirthLevel = 0;
    Xion.record.rebirth = 0;
    Xion.record.extreme = 0;
    Xion.record.extremePromptHandled = 0;
    Xion.record.extremePoints = 0;
    memset(Xion.record.extremeSkills, 0, 10);
    FreeSkill(0);
    FreeSkill(1);
    FreeSkill(2);
    FreeSkill(3);
    InitParticle();
    DESet.record.blockSave = 0;
    DESet.record.blockMapExit = 0;
    DESet.record.blockRegen = 0;
    DESet.record.blockNpcTalk = 0;
    Xion.record.graper[0] = 1;
    Xion.record.graper[1] = 1;
    Xion.record.graper[2] = 1;
}
