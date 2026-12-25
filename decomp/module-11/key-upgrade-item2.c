#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/item-banks.h"
#include "../include/selected-items.h"
#include "../include/item-state.h"
#include "../include/menu-state.h"
#include "../include/player.h"
#include "../include/item.h"
#include "../include/popup.h"








extern void ClosePopup(void);
extern void Endfusion(void);
extern int GetIdleSlotNum(void);
extern int GetMenuStateVal(int depth);
extern void LoadItemIcon(void *items, int count, int first);
extern int SaveData(int slot);
extern void TrashItem(struct Item *item, int count);
extern void TrashItemKind(unsigned kind, unsigned index, int count);
#ifndef C2R_PORT
extern void *memcpy(void *destination, const void *source, unsigned size);
#endif
/* KeyUpgradeItem2 0x55978, 220 bytes */
void KeyUpgradeItem2(int key) {
    switch (key) {
    case -16:
        ClosePopup();
        Endfusion();
        break;
    case -2:
    case -1:
        PopupState.values[0] ^= 1;
        break;
    case -5:
    {
        int index, page, capacity;
        if (!SelectItem.records[PopupState.values[0]].kind) return;
        TrashItem(pSelectedItem.items[0], 1);
        TrashItemKind(32, tempuseitem + 72, 1);
        index = GetIdleSlotNum();
        memcpy(&Xion.record.items[index], &SelectItem.records[PopupState.values[0]], sizeof(struct Item));
        ClosePopup();
        page = GetMenuStateVal(2);
        capacity = Xion.record.bagCapacity[page];
        page = GetMenuStateVal(2);
        LoadItemIcon(Xion.record.items, capacity, page * 25);
        SaveData(SelectedSaveSlot);
        Endfusion();
    }
    }
}
