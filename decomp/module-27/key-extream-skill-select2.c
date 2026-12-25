#include "../include/skill.h"
#include "../include/player.h"
#include "../include/popup.h"





extern int SetExtreamSkill(int kind);
extern void LoadExtSkill(void);
extern void ClosePopup(void);
extern void CallPopup(int kind, int first, int second);
extern void LoadSkillIcon(int group);

/* KeyExtreamSkillSelect2 0x96958, 148 bytes */
void KeyExtreamSkillSelect2(int key)
{
    switch (key) {
    case -5:
        if (PopupState.values[0] == 0) {
            if (SetExtreamSkill(pSkill.groups[4][PopupState.values[1] & 15].family) == 1) {
                Xion.record.extremePoints--;
                LoadExtSkill();
                ClosePopup();
                ClosePopup();
                CallPopup(95, 33, 0);
                LoadSkillIcon(3);
            }
        } else {
            ClosePopup();
            ClosePopup();
        }
        break;
    case -4:
    case -3:
        PopupState.values[0] ^= 1;
        break;
    case -16:
        ClosePopup();
        break;
    }
}
