#include "../include/dungeon.h"
#include "../include/map-move.h"
#include "../include/popup.h"

extern void CallPopup(int, int, int), SetDungeon(int);

/* DungeonIn 0x2aff0, 132 bytes */
int DungeonIn(int index) {
    if (gPopup[0] == 0) {
        unsigned char status = MyDungeon.active;
        if (status == 0 && gMapMove.records[index].gate > 199) {
            CallPopup(201, 0, 0);
            SetDungeon(gMapMove.records[index].gate - 200);
        } else {
            if (PopupState.values[0] != 0) {
                return 0;
            }
            if (status != 1 || gMapMove.records[index].gate != 0) {
                return 0;
            }
            CallPopup(200, 0, 0);
        }
        return 1;
    }
    return 0;
}
