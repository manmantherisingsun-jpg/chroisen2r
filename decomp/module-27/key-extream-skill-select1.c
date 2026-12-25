#include "../include/skill-counts.h"
#include "../include/player.h"
#include "../include/popup.h"
/* KeyExtreamSkillSelect1 -- switch skill pages and select a skill. */




extern void ClosePopup(void), CallPopupFirst(int, int, int);
extern void LoadSkill(int job, int sourceGroup, unsigned char group);
extern void LoadSkillIcon(int);

/* KeyExtreamSkillSelect1 0x96350, 368 bytes */
void KeyExtreamSkillSelect1(int key) {
    if (PopupState.values[0] == 0) {
        switch (key) {
        case -16:
            ClosePopup();
            break;
        case -4: {
            int page = (PopupState.values[1] >> 4) + 1;
            int selected = PopupState.values[1] & 15;
            unsigned char job;
            unsigned char group;
            if (page > 2) {
                page = 0;
            }
            PopupState.values[1] = selected + page * 16;
            job = (unsigned)Xion.record.job % 12;
            group = (unsigned)job / 3;
            LoadSkill(group * 3 + (PopupState.values[1] >> 4), 2, 4);
            LoadSkillIcon(4);
            break;
        }
        case -3: {
            int page = PopupState.values[1] >> 4;
            int selected = PopupState.values[1] & 15;
            page--;
            unsigned char job;
            unsigned char group;
            if (page < 0) {
                page = 2;
            }
            PopupState.values[1] = selected + page * 16;
            job = (unsigned)Xion.record.job % 12;
            group = (unsigned)job / 3;
            LoadSkill(group * 3 + (PopupState.values[1] >> 4), 2, 4);
            LoadSkillIcon(4);
            break;
        }
        case -5:
        case -2:
            PopupState.values[0] = 1;
            break;
        }
    } else {
        switch (key) {
        case -16:
            PopupState.values[0] = 0;
            break;
        case -4: {
            int page = PopupState.values[1] >> 4;
            int selected = (PopupState.values[1] & 15) + 1;
            if (selected >= gSkillCount[4]) {
                selected = 0;
            }
            PopupState.values[1] = selected + page * 16;
            break;
        }
        case -3: {
            int page = PopupState.values[1] >> 4;
            int selected = PopupState.values[1] & 15;
            int previous;
            if (selected == 0) {
                previous = gSkillCount[4] - 1;
            } else {
                previous = selected - 1;
            }
            PopupState.values[1] = previous + page * 16;
            break;
        }
        case -2: {
            int page = PopupState.values[1] >> 4;
            int selected = (PopupState.values[1] & 15) + 5;
            if (selected >= gSkillCount[4]) {
                selected %= 5;
            }
            PopupState.values[1] = selected + page * 16;
            break;
        }
        case -1: {
            int page = PopupState.values[1] >> 4;
            int selected = PopupState.values[1] & 15;
            int next = selected - 5;
            if (next < 0) {
                next = selected + 5;
                if (next >= gSkillCount[4]) {
                    next %= 5;
                }
            }
            PopupState.values[1] = next + page * 16;
            break;
        }
        case -5:
            CallPopupFirst(233, 0, PopupState.values[1]);
            break;
        }
    }
}
