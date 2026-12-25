#include "../include/player.h"
#include "../include/graphics-globals.h"


extern void ClosePopup(void);
extern int GetMenuStateVal(int depth);
extern int GetMenuStateDepth(void);
extern void SetMenuStateVal(int value, int depth);
extern int GetMenuStateVal2(int depth);
extern void LoadItemIcon(unsigned char *base, int icon, int first);
extern void SetpSelectedItem(unsigned char *item);
extern int GetItemSlotPos(const unsigned char *item);
extern void CheckAchieve(int kind, int value);
extern int getSubQuestCount(void);
extern void CallPopup(int kind, int first, int second);
extern int GetTouchArea(int x, int y);
extern void KeyTitleName(int key);
extern void KeyMainMenuSubmenu(int key);
extern int GetMagicGiveCount(const unsigned char *item);
extern int TextDrawSentence(const unsigned char *text, int x, int y, int width, int a, int b, int c,
                            int d, int e, int f, int scale, int g);

struct IconRow {
    unsigned char gap[5];
    unsigned char icon;
};

void Endfusion(void) {
    int slot;
    unsigned char *row;
    unsigned char icon;
    int column;
    ClosePopup();
    slot = GetMenuStateVal(2);
    row = Xion.bytes + slot;
    row += 0x87f8;
    icon = ((struct IconRow *)row)->icon;
    slot = GetMenuStateVal(2);
    LoadItemIcon(Xion.bytes + 0x30, icon, slot * 25);
    slot = GetMenuStateVal(2);
    column = GetMenuStateVal(3);
    SetpSelectedItem(Xion.bytes + 0x30 + (slot * 25 + column) * 0x114);
}

void EndPreFixReset(void) {
    int depth;
    int slot;
    unsigned char icon;
    int column;
    ClosePopup();
    depth = GetMenuStateDepth();
    SetMenuStateVal(-1, depth - 1);
    slot = GetMenuStateVal(2);
    {
        unsigned char *row = Xion.bytes + slot;
        row += 0x87f8;
        icon = ((struct IconRow *)row)->icon;
    }
    slot = GetMenuStateVal(2);
    LoadItemIcon(Xion.bytes + 0x30, icon, slot * 25);
    slot = GetMenuStateVal(2);
    column = GetMenuStateVal(3);
    SetpSelectedItem(Xion.bytes + 0x30 + (slot * 25 + column) * 0x114);
}

void SetStrenthen(unsigned char *dest, int delta) {
    int slot = GetItemSlotPos(dest);
    unsigned char *field;
    int level;
    if (slot < 0) return;
    if (delta == 1) {
        field = Xion.bytes + slot * 0x114 + 0x130;
        level = (unsigned char)(field[7] + 1);
        if ((unsigned)level > 20) level = 20;
        field[7] = (unsigned char)level;
    } else {
        field = Xion.bytes + slot * 0x114 + 0x130;
        level = (int)field[7] + delta;
        if (level < 0) level = 0;
        field[7] = (unsigned char)level;
    }
    field = Xion.bytes + slot * 0x114 + 0x130;
    dest[0x107] = field[7];
    CheckAchieve(2, field[7]);
}

void KeyMainMenuQuest(int key) {
    int next;
    int count;
    if (key == -2) {
        next = GetMenuStateVal(2) + 1;
        count = getSubQuestCount();
        if (!(count < next)) next = 0;
        SetMenuStateVal(next, 2);
        return;
    }
    if (key < -2) {
        if (key != -16) return;
        SetMenuStateVal(-1, 1);
        return;
    }
    if (key == -1) {
        next = GetMenuStateVal(2) - 1;
        if (next < 0) next = getSubQuestCount();
        SetMenuStateVal(next, 2);
        return;
    }
    if (key != 35) return;
    if (GetMenuStateVal(2) == 0) CallPopup(64, 0, 0);
    else CallPopup(65, 1, GetMenuStateVal(2));
}

void TouchTitleName(int x, int y) {
    int area = GetTouchArea(x, y);
    switch (area) {
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
        SetMenuStateVal(GetMenuStateVal2(3) + area - 7, 3);
        KeyTitleName(-5);
        break;
    case 14:
        KeyTitleName(-3);
        break;
    case 15:
        KeyTitleName(-4);
        break;
    case 16:
        KeyTitleName(35);
        break;
    }
}

void TouchMainMenuSubmenu(int x, int y) {
    int area = GetTouchArea(x, y);
    int depth = GetMenuStateDepth();
    switch (depth) {
    case 1:
        KeyMainMenuSubmenu(-5);
        SetMenuStateVal(area - 6, 2);
        KeyMainMenuSubmenu(-5);
        break;
    case 2:
        SetMenuStateVal(area - 6, 2);
        KeyMainMenuSubmenu(-5);
        break;
    case 3:
        if (GetMenuStateVal(2) != 3) return;
        if (area == 6) KeyMainMenuSubmenu(-3);
        else if (area == 7) KeyMainMenuSubmenu(-4);
        break;
    }
}

int GetItemDescriptLine(unsigned char *item, int y, int flag, int extra) {
    int lines;
    int scale;
    if (item == 0) return 0;
    if (item[0x104] <= 31) {
        lines = item[0x10e] == 0 ? 3 : 5;
        lines += *(unsigned short *)(item + 10) != 0;
        lines += extra != 0;
        if (item[0x111] != 255) lines += 2;
        return lines + GetMagicGiveCount(item);
    }
    lines = 1;
    scale = m_scale;
    if (flag == 0)
        lines = TextDrawSentence(item + 20, 0, 0, y - 28 * scale, 15, 10, 10, 999, 255, 0, scale, 0);
    return lines + TextDrawSentence(item + 60, 0, 0, y - 8 * scale, 15, 10, 10, 999, 255, 0, scale, 0) +
           (extra != 0);
}
