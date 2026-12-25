#include "../include/player.h"
#include <stddef.h>


_Static_assert(offsetof(struct Player, extremeSkills) == 0x8780, "extreme skill offset");
_Static_assert(sizeof(struct Player) == 34884, "player size");


/* SetExtreamSkill 0x9690c, 76 bytes */
int SetExtreamSkill(int kind) {
    int index;
    for (index = 0; index < 10; index++) {
        if (Xion.record.extremeSkills[index] == kind) return -1;
    }
    for (index = 0; index < 10; index++) {
        if (Xion.record.extremeSkills[index] == 0) {
            Xion.record.extremeSkills[index] = kind;
            return 1;
        }
    }
    return -2;
}
