#include "../include/menu.h"
#include "../include/menu-globals.h"
#include "../include/player.h"

/* GetNextState 0x2a60c, 128 bytes. */
extern void SetMenuStateVal(int, int);

int GetNextState(void) {
    if (NextState.ticks < -9) return 0;
    NextState.ticks--;
    if (NextState.ticks == 1) SetMenuStateVal(NextState.menu, NextStateDepth);
    if (NextStateFadeEffect == 1) {
        /* Each fade arm raises the screen fade to at least its own level. */
        if (NextState.ticks >= 0) {
            Xion.record.fadeIntensity = (unsigned char)((5 - NextState.ticks) * 51) < Xion.record.fadeIntensity
                                       ? Xion.record.fadeIntensity
                                       : (5 - NextState.ticks) * 51;
        } else if (NextState.ticks >= -4) {
            Xion.record.fadeIntensity = (unsigned char)((NextState.ticks + 5) * 51) < Xion.record.fadeIntensity
                                       ? Xion.record.fadeIntensity
                                       : (NextState.ticks + 5) * 51;
        }
    }
    return NextState.ticks;
}
