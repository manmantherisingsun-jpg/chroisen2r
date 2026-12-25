#include "../include/map.h"
#include "../include/selected-items.h"
#include "../include/map-move.h"
#include "../include/quest.h"
#include "../include/player.h"
#include "../include/graphics-globals.h"


extern unsigned char atteff[];
extern unsigned char AniDigit[];
extern short TouchAreaNewEx[];
extern short TouchAreaEx[];




extern int GetGold(void);
extern void CallPopup(int kind, int first, int second);
extern void CheckAchieve(int, int);
extern void LoadSkill(int job, int sourceGroup, unsigned char group);
extern int GetMenuStateVal(int);
extern void SetMenuStateVal(int, int);
extern void UseGold(int);
extern void LoadFuctionDial(int);

/* HasUpgradeJobQuest 0x80a58, 52 bytes */
int HasUpgradeJobQuest(void) {
    int i = 0;
    do {
        unsigned char *record = Quest.bytes + i;
        unsigned short id = *(unsigned short *)(record + 0x21c);
        if ((unsigned)(id - 192) <= 1u) return 1;
        i += 0x210;
    } while (i != 0xe70);
    return 0;
}

/* getSubQuestCount 0x7f940, 56 bytes */
int getSubQuestCount(void) {
    int count = 0;
    int i = 0;
    do {
        unsigned char *record = Quest.bytes + i;
        unsigned short id = *(unsigned short *)(record + 0x21c);
        count += id != 0xffff;
        i += 0x210;
    } while (i != 0xe70);
    return count;
}

/* IsHasQuest 0x7e6f4, 60 bytes */
int IsHasQuest(unsigned id) {
    int i = 0;
    do {
        unsigned char *record = Quest.bytes + i;
        unsigned short slot = *(unsigned short *)(record + 0x21c);
        if (slot != 0xffff && slot == id) return 1;
        i += 0x210;
    } while (i != 0xe70);
    return 0;
}

/* IsAlertMap 0x7da0c, 48 bytes */
int IsAlertMap(int index) {
    unsigned short map = *(unsigned short *)(Quest.bytes + 18);
    if (map == 0) return 0;
    return gMapMove.records[index].destination == map;
}

/* SetAttackedEffect 0x937e8, 52 bytes */
void SetAttackedEffect(short a, short b, unsigned char c) {
    int index = 0;
    do {
        unsigned char *slot = atteff + index * 6;
        if ((signed char)slot[4] == 0) {
            slot[4] = 4;
            *(short *)slot = a;
            *(short *)(slot + 2) = b;
            slot[5] = c;
            return;
        }
        index++;
    } while (index != 10);
}

/* SetAniDigit 0x78e48, 56 bytes */
void SetAniDigit(int word, short a, short b, short c, unsigned char flag) {
    int index = 0;
    do {
        unsigned char *slot = AniDigit + (index << 4);
        if (*(unsigned short *)(slot + 4) == 0) {
            *(unsigned short *)(slot + 4) = 1;
            *(unsigned short *)(slot + 10) = (unsigned short)c;
            *(unsigned short *)(slot + 6) = (unsigned short)a;
            *(unsigned short *)(slot + 8) = (unsigned short)b;
            *(int *)slot = word;
            slot[12] = flag;
            return;
        }
        index++;
    } while (index != 20);
}

/* GetTouchAreaNewEx 0x85dc0, 72 bytes */
int GetTouchAreaNewEx(int x, int y) {
    int index = 0;
    do {
        short *area = TouchAreaNewEx + index * 4;
        if (area[3] >= y && area[1] <= y && area[2] >= x && area[0] <= x) return (signed char)index;
        index++;
    } while (index != 4);
    return -1;
}

/* GetTouchAreaEx 0x85d78, 72 bytes */
int GetTouchAreaEx(int x, int y) {
    int index = 0;
    do {
        short *area = TouchAreaEx + index * 4;
        if (area[3] >= y && area[1] <= y && area[2] >= x && area[0] <= x) return (signed char)index;
        index++;
    } while (index != 19);
    return -1;
}

/* SetTouchAreaNewEx 0x85758, 72 bytes */
void SetTouchAreaNewEx(int x, int y, int width, int height, int origin, int index) {
    unsigned short xu = (unsigned short)x;
    unsigned short yu = (unsigned short)y;
    unsigned short ou = (unsigned short)origin;
    short *area = TouchAreaNewEx + index * 4;
    area[0] = (short)(xu - ou);
    area[1] = (short)(yu - ou);
    unsigned short scale = (unsigned short)m_scale;
    area[2] = (short)(xu + (ou + (unsigned)width * scale));
    area[3] = (short)(ou + (yu + scale * (unsigned)height));
}

/* BuyItem 0x77238, 64 bytes */
void BuyItem(void) {
    unsigned char *obj = (unsigned char *)pSelectedItem.items[0];
    unsigned kind = obj[0x104];
    if ((unsigned)(kind - 1) <= 30u) {
        int which = GetGold() < *(int *)obj ? 7 : 6;
        CallPopup(which, 0, 0);
    } else if (kind <= 33u)
        CallPopup(130, 1, 0);
}

/* UpgradeJob 0x9319c, 56 bytes */
void UpgradeJob(void) {
    unsigned char job = Xion.bytes[0x8804];
    if (job > 1u) return;
    Xion.bytes[0x8804] = (unsigned char)(job + 1);
    CheckAchieve(1, 0);
    unsigned char now = Xion.bytes[0x8804];
    LoadSkill(Xion.bytes[0x8802], now, now);
}

/* KeyHarbor 0x77ed0, 156 bytes */
void KeyHarbor(int key) {
    if (key == -5) {
        if (GetMenuStateVal(2) != 0) {
            CallPopup(13, 0, 0);
            return;
        }
        if (cumap.id == (unsigned short)(135 << 2)) {
            if (GetGold() <= 4999) LoadFuctionDial(11);
            else {
                UseGold(5000);
                LoadFuctionDial(12);
            }
        } else if (cumap.id == (unsigned short)(140 << 2)) {
            if (GetGold() <= 4999) LoadFuctionDial(13);
            else {
                UseGold(5000);
                LoadFuctionDial(14);
            }
        }
        return;
    }
    if (key == -16) {
        SetMenuStateVal(-1, 1);
        return;
    }
    if (key == -3 || key == -4) SetMenuStateVal(GetMenuStateVal(2) ^ 1, 2);
}
