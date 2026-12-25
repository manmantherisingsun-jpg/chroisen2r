#include "../include/player.h"
#include "../include/world-globals.h"




extern int GetAIState(int), GetItemCount(int, int), NPCCanTake(int), QuestValCheck_NPC(int), DialCheck(int);

extern void CallPopup(int kind, int first, int second);
extern void SetAIState(int, int);

void KeyXionDead(int key) {
    switch (key) {
    case - 1:
        {
            int value = Xion.record.deathSelection;
            Xion.record.deathSelection = value > 0 ? value - 1 : 3;
        }
        break;
    case - 2:
        {
            int value = Xion.record.deathSelection;
            Xion.record.deathSelection = value < 3 ? value + 1 : 0;
        }
        break;
    case - 5:
        switch (Xion.record.deathSelection) {
        case 0:
            CallPopup(98, 1, 0);
            break;
        case 1:
            {
                int actor;
                for (actor = 1; actor < gEntityCount; actor++) if (GetAIState(actor) == 57) SetAIState(actor, 0);
            }
            if (GetItemCount(33, 191) == 0) CallPopup(79, 1, 0);
            else CallPopup(76, 1, 0);
            break;
        case 2:
            CallPopup(77, 0, 0);
            break;
        case 3:
            CallPopup(78, 0, 0);
            break;
        }
        break;
    }
}
