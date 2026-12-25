#include "../include/event.h"
#include "../include/entity.h"
#include "../include/player.h"
#include "../include/world-globals.h"
#include "../include/runtime-globals.h"








extern long long MC_knlCurrentTime(void);
extern int NPCCanTake(int), QuestValCheck_NPC(int), DialCheck(int);
extern void SetMenuStateVal(int, int), LoadMainUI(void);
/* NpcCheck 0x77cb4, 216 bytes */
int NpcCheck(void) {
    long long now = MC_knlCurrentTime();
    if ((now-NODialTime > 999 || NODialTime == 0) && DESet.record.blockNpcTalk != 1) {
        int slot;
        for (slot = 1; slot < gEntityCount; slot++) {
            if (gEntity.entities[slot].type == 255 && NPCCanTake(slot)) {
                Xion.record.npc = slot;
                if (!QuestValCheck_NPC(slot)) {
                    if (!gEntity.entities[slot].dialogue) break;
                    if (!DialCheck(slot)) {
                        SetMenuStateVal(12,0);
                        SetMenuStateVal(0,1);
                        LoadMainUI();
                    }
                }
                return 1;
            }
        }
    }
    return 0;
}
