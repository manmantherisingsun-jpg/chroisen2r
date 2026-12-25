#include "../include/entity.h"
/* Entity AI substate and target coordinates. */



extern int IsHeatableEntity(int);
extern void SetAIState(int, int);

/* SetAISubState 0x361cc, 116 bytes */
void SetAISubState(int slot, int substate, int x, int y) {
    if (!IsHeatableEntity(slot) && substate) {
        return;
    }
    if (gEntity.entities[slot].aiSubState == 19 && substate) {
        return;
    }
    gEntity.entities[slot].aiSubState = substate;
    gEntity.entities[slot].target.x = x;
    gEntity.entities[slot].target.y = y;
    if (substate == 1) {
        SetAIState(slot, 0);
    }
    if (substate == 19) {
        SetAIState(slot, 0);
    }
    if (substate == 2) {
        SetAIState(slot, 0);
    }
    if (substate == 6) {
        SetAIState(slot, 0);
    }
    if (substate == 14) {
        SetAIState(slot, 0);
    }
}
