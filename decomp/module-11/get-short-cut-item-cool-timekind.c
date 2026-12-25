#include "../include/item-tables.h"
#include "../include/player.h"
#include "../include/item.h"






extern int GetItemSlotNum(int kind, int number);

extern void ClosePopup(void);
extern int GetMenuStateVal(int depth);
extern int GetMenuStateDepth(void);
extern void SetMenuStateVal(int value, int depth);
extern void LoadItemIcon(struct Item *base, int icon, int first);
extern void SetpSelectedItem(struct Item *item);
extern struct Item TempSavedItem[];
extern int tempsaveditemcount;
extern void SetItCount(struct Item *item, int count);
extern void CallPopup(int kind, int first, int second);

/* getShortCutItemCoolTimekind 0x4b108, 44 bytes */
int getShortCutItemCoolTimekind(int slot) {
    int slotIndex = GetItemSlotNum(32, ShortCutInfoNumber[slot]);
    struct Item *item = &Xion.record.items[slotIndex];
    return item->stats.values[ITEM_STAT_BONUS_KIND];
}

/* Endfusion 0x4b584, 92 bytes */
void Endfusion(void) {
    int slot;
    unsigned char icon;
    int column;

    ClosePopup();
    slot = GetMenuStateVal(2);
    icon = Xion.record.bagCapacity[slot];
    slot = GetMenuStateVal(2);
    LoadItemIcon(Xion.record.items, icon, slot * 25);
    slot = GetMenuStateVal(2);
    column = GetMenuStateVal(3);
    SetpSelectedItem(&Xion.record.items[slot * 25 + column]);
}

/* EndPreFixReset 0x500f0, 108 bytes */
void EndPreFixReset(void) {
    int depth;
    int slot;
    unsigned char icon;
    int column;

    ClosePopup();
    depth = GetMenuStateDepth();
    SetMenuStateVal(-1, depth - 1);
    slot = GetMenuStateVal(2);
    icon = Xion.record.bagCapacity[slot];
    slot = GetMenuStateVal(2);
    LoadItemIcon(Xion.record.items, icon, slot * 25);
    slot = GetMenuStateVal(2);
    column = GetMenuStateVal(3);
    SetpSelectedItem(&Xion.record.items[slot * 25 + column]);
}

/* SetTempSavedItem 0x55eb8, 76 bytes */
int SetTempSavedItem(int kind, int number, int count) {
    int result = 0;
    int saved = tempsaveditemcount;

    if (saved <= 8) {
        TempSavedItem[saved].kind = kind;
        TempSavedItem[saved].number = number;
        SetItCount(&TempSavedItem[saved], count);
        tempsaveditemcount++;
        CallPopup(146, result, result);
        result = 1;
    }
    return result;
}

/* GetItemSlotPos 0x4b794, 88 bytes */
int GetItemSlotPos(const struct Item *item) {
    int bag;

    for (bag = 0; bag < 5; bag++) {
        int slot;
        for (slot = 0; slot < Xion.record.bagCapacity[bag]; slot++) {
            int index = slot + bag * 25;
            if (item == &Xion.record.items[index]) {
                return index;
            }
        }
    }
    return -1;
}
