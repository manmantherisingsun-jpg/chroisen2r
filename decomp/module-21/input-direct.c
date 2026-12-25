#include "../include/options.h"
#include "../include/player.h"
extern signed char CurrentDirect;
extern unsigned char DpadReaction[4];




extern void KeyProc(int, int, int);

/* InputDirect 0x85394, 396 bytes */
/* direction changes, repeat, and release routing. */
void InputDirect(int mode, int direction) {
    if (mode == -1) {
        signed char previous = CurrentDirect;
        switch (previous) {
        case 0:
            CurrentDirect = -1;
            if (MyOption.record.rotatedInput == 0) KeyProc(3, -1, 0);
            else KeyProc(3, -4, 0);
            DpadReaction[0] = 2;
            break;
        case 1:
            CurrentDirect = -1;
            if (MyOption.record.rotatedInput == 0) KeyProc(3, -4, 0);
            else KeyProc(3, -2, 0);
            DpadReaction[1] = 2;
            break;
        case 2:
            CurrentDirect = -1;
            if (MyOption.record.rotatedInput == 0) KeyProc(3, -2, 0);
            else KeyProc(3, -3, 0);
            DpadReaction[2] = 2;
            break;
        case 3:
            CurrentDirect = -1;
            if (MyOption.record.rotatedInput == 0) KeyProc(3, -3, 0);
            else KeyProc(3, -1, 0);
            DpadReaction[3] = 2;
            break;
        default:
            return;
        }
        CurrentDirect = -1;
        Xion.record.unk_8840[0] = 255;
        return;
    }
    {
        signed char previous = CurrentDirect;
        if (previous == direction) {
            if (mode != 1) return;
        } else if (mode == 0) {
            switch (previous) {
            case 0: DpadReaction[0] = 2; break;
            case 1: DpadReaction[1] = 2; break;
            case 2: DpadReaction[2] = 2; break;
            case 3: DpadReaction[3] = 2; break;
            }
        }
    }
    {
        switch (direction) {
        case 0:
            if (MyOption.record.rotatedInput == 0) KeyProc(2, -1, 0);
            else KeyProc(2, -4, 0);
            DpadReaction[0] = 3;
            break;
        case 1:
            if (MyOption.record.rotatedInput == 0) KeyProc(2, -4, 0);
            else KeyProc(2, -2, 0);
            DpadReaction[1] = 3;
            break;
        case 2:
            if (MyOption.record.rotatedInput == 0) KeyProc(2, -2, 0);
            else KeyProc(2, -3, 0);
            DpadReaction[2] = 3;
            break;
        case 3:
            if (MyOption.record.rotatedInput == 0) KeyProc(2, -3, 0);
            else KeyProc(2, -1, 0);
            DpadReaction[3] = 3;
            break;
        default:
            if (direction > 3) return;
            break;
        }
    }
    CurrentDirect = direction;
}
