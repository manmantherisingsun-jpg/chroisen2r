#include "../include/item-banks.h"
#include "../include/item-tables.h"
#include "../include/selected-items.h"
#include "../include/item-state.h"
#include "../include/player.h"
#include "../include/item-globals.h"
#include "../include/item.h"
#include "../include/popup.h"








extern void ClosePopup(void),CallPopup(int,int,int),LoadUpgradedItem(struct Item *,struct Item *,struct Item *),Endfusion(void),LoadTargetItemIcon(struct Item *,int);
extern int LoadUpgradableItem(unsigned, int);
/* KeyUpgradeItem 0x5304c, 392 bytes */
void KeyUpgradeItem(int key) {
    int value;
    switch (key) {
    case -5:
        ClosePopup();
        CallPopup(143, 0, 0);
        LoadUpgradedItem(pSelectedItem.items[0], &SelectItem.records[0], &SelectItem.records[1]);
        return;
    case -2:
        value = PopupState.values[0] + 5;
        if (LoadItemCount <= value) value = (PopupState.values[0] + 30) % 5;
        PopupState.values[0] = value;
        break;
    case -1:
        value = PopupState.values[0] - 5;
        if (value < 0) {
            value += 125;
            while (value >= LoadItemCount) value -= 5;
        }
        PopupState.values[0] = value;
        break;
    case -4:
        value = PopupState.values[0] + 1;
        if (LoadItemCount <= value) value = 0;
        PopupState.values[0] = value;
        break;
    case -3:
        value = PopupState.values[0] - 1;
        if (value < 0) value = LoadItemCount - 1;
        PopupState.values[0] = value;
        break;
    case 35:
        Xion.record.showDescription ^= 1;
        return;
    case -16:
        Endfusion();
        return;
    }
    int *popup = PopupState.values;
    int row = popup[0] / 5;
    Item *inventory = Xion.record.items;
    if (popup[1] + 1 < row) {
        popup[1] = row - 1;
        int count = LoadUpgradableItem(tempuseitem, popup[1]);
        LoadItemCount = count;
        if (count > 15) count = 15;
        LoadTargetItemIcon(inventory, count);
    }
    row = popup[0] / 5;
    if (row < popup[1]) {
        popup[1] = row;
        int count = LoadUpgradableItem(tempuseitem, popup[1]);
        LoadItemCount = count;
        if (count > 15) count = 15;
        LoadTargetItemIcon(inventory, count);
    }
    int page = popup[1];
    Item **selection = pSelectedItem.items;
    int position = popup[0];
    selection[0] = &Xion.record.items[TargetItemNumber[position - page * 5]];
}
