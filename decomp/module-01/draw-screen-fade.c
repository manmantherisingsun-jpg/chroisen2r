#include "../include/event.h"
#include "../include/player.h"


extern void FillRectShiftAll(int), FillRectShiftAllWhite(int);
/* DrawScreenFade 0x21e7c, 144 bytes */
void DrawScreenFade(void) {
    short v;
    unsigned char a, b;
    if (Xion.record.fade > 0) goto tail;
    if ((signed char) Xion.record.fadeFramesRemaining > 0) {
        Xion.record.fadeFramesRemaining = (unsigned char)(Xion.record.fadeFramesRemaining - 1);
        v = (unsigned char)(Xion.record.fadeFramesRemaining * 42);
        Xion.record.fadeIntensity = Xion.record.fadeIntensity < v ? v : Xion.record.fadeIntensity;
    }
    tail:
    if (DESet.record.fadeArgument2 == 0) {
        b = DESet.record.fadeSecond;
        if (b != 0) {
            a = Xion.record.fadeIntensity;
            if (a < b) a = b;
            Xion.record.fadeIntensity = a;
        }
    }
    if (Xion.record.fadeIntensity != 0) {
        if (DESet.record.fadeColor == 0) FillRectShiftAll(Xion.record.fadeIntensity);
        else FillRectShiftAllWhite(Xion.record.fadeIntensity);
    }
}
