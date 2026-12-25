#include "../include/player.h"
#include "../include/popup.h"
/* TouchExtreamSkillSelect1 (0x964c0), selects extreme-skill pages and rows. */


extern void LoadSkill(int, int, int), LoadSkillIcon(int);
extern void KeyExtreamSkillSelect1(int);
/* TouchExtreamSkillSelect1 0x964c0, 148 bytes */
void TouchExtreamSkillSelect1(unsigned selected) {
    int page = PopupState.values[1] >> 4;
    if (selected < 3) {
        unsigned char group;
        if (page == selected) {
            return;
        }
        PopupState.values[1] = selected << 4;
        group = Xion.bytes[0x8802] % 12;
        group = group / 3;
        LoadSkill(group * 3 + selected, 2, 4);
        LoadSkillIcon(4);
        PopupState.values[0] = 0;
        return;
    }
    selected -= 10;
    /* The store is written in both arms; GCC merges them but then keeps the
       popup base in r4 and page in r6, as the original does. */
    if (PopupState.values[0] == 0) {
        if (selected > 9) {
            return;
        }
        KeyExtreamSkillSelect1(-5);
        /* A signed sum retains the original Thumb add operand order. */
        PopupState.values[1] = (int)selected + (page << 4);
    } else {
        if (selected > 9) {
            return;
        }
        if (selected == (PopupState.values[1] & 15U)) {
            KeyExtreamSkillSelect1(-5);
            return;
        }
        PopupState.values[1] = (int)selected + (page << 4);
    }
}
