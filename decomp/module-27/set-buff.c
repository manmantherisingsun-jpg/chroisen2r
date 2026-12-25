#include "../include/buff.h"
/* SetBuff (0x955cc), called by item and skill use to replace timed buffs. */


extern void LoadBuffImage(void), UpdateCharacterData(void);

/* SetBuff 0x955cc, 220 bytes */
void SetBuff(int kind1, int value1, int kind2, int value2, int kind3, int value3,
    int duration, int icon) {
    int i;
    for (i = 0; i < 6; i++) {
        if (!Buff.records[i].remaining ||
            (Buff.records[i].kinds[0] == kind1 && Buff.records[i].kinds[1] == kind2 && Buff.records[i].kinds[2] == kind3)) {
            Buff.records[i].values[0] = value1;
            Buff.records[i].kinds[0] = kind1;
            Buff.records[i].kinds[1] = kind2;
            Buff.records[i].values[1] = value2;
            Buff.records[i].values[2] = value3;
            Buff.records[i].kinds[2] = kind3;
            Buff.records[i].duration = duration;
            Buff.records[i].remaining = duration;
            Buff.records[i].icon = icon;
            goto refresh;
        }
    }
    for (i = 0; i < 5; i++) {
        Buff.records[i].values[0] = Buff.records[i + 1].values[0];
        Buff.records[i].kinds[0] = Buff.records[i + 1].kinds[0];
        Buff.records[i].values[1] = Buff.records[i + 1].values[1];
        Buff.records[i].kinds[1] = Buff.records[i + 1].kinds[1];
        Buff.records[i].values[2] = Buff.records[i + 1].values[2];
        Buff.records[i].kinds[2] = Buff.records[i + 1].kinds[2];
        Buff.records[i].duration = Buff.records[i + 1].duration;
        Buff.records[i].remaining = Buff.records[i + 1].remaining;
        Buff.records[i].icon = Buff.records[i + 1].icon;
    }
    Buff.records[5].values[0] = value1;
    Buff.records[5].kinds[0] = kind1;
    Buff.records[5].values[1] = value2;
    Buff.records[5].kinds[1] = kind2;
    Buff.records[5].values[2] = value3;
    Buff.records[5].kinds[2] = kind3;
    Buff.records[5].duration = duration;
    Buff.records[5].remaining = duration;
    Buff.records[5].icon = icon;
refresh:
    LoadBuffImage();
    UpdateCharacterData();
}
