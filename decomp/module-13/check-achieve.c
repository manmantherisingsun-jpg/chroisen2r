#include "../include/player.h"
extern void SetAchieve(int id);
/* CheckAchieve 0x5f358, 176 bytes */
/* Grants every achievement whose threshold `value` has reached. Kind 0 and
 * kind 2 are count ladders; kind 1 is a one-off event, where event 0 grants
 * 6, plus 7 when the player's unk_8804 state is 2. */
void CheckAchieve(int kind, int value) {
    if (kind == 0) {
        if (value >= 10) SetAchieve(0);
        if (value >= 20) SetAchieve(1);
        if (value >= 50) SetAchieve(2);
        if (value >= 100) SetAchieve(3);
        if (value >= 200) SetAchieve(4);
        if (value >= 300) SetAchieve(5);
    } else if (kind == 1) {
        if (value == 0) {
            if (Xion.record.jobAdvancement == 1) {
                SetAchieve(6);
            } else if (Xion.record.jobAdvancement == 2) {
                SetAchieve(6);
                SetAchieve(7);
            }
        } else if (value == 1) {
            SetAchieve(8);
        } else if (value == 2) {
            SetAchieve(9);
        }
    } else if (kind == 2) {
        if (value >= 10) SetAchieve(10);
        if (value >= 15) SetAchieve(11);
        if (value >= 18) SetAchieve(12);
        if (value >= 19) SetAchieve(13);
    }
}
