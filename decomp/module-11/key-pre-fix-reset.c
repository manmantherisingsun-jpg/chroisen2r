#include "../include/item-tables.h"
#include "../include/selected-items.h"
#include "../include/menu-state.h"
#include "../include/player.h"
#include "../include/item-globals.h"
#include "../include/popup.h"

extern void EndPreFixReset(void);
extern int LoadPreFixResetItem(int page);
extern void LoadTargetItemIcon(Item *, int);
extern int MakeItemPreFix(int, int, unsigned char *, unsigned char *);
extern int SaveData(int slot);
extern void TrashItemKind(unsigned kind, unsigned index, int count);

void KeyPreFixReset(int key) {
    int selected;
    switch (key) {
    case -16:
        EndPreFixReset();
        return;
    case -5: {
        Item *item = pSelectedItem.items[0];
        MakeItemPreFix(item->kind, item->grade, &item->prefix, &item->prefixValue);
        TrashItemKind(33, 189, 1);
        SaveData(SelectedSaveSlot);
        EndPreFixReset();
        return;
    }
    case 35:
        Xion.record.showDescription ^= 1;
        return;
    case -2:
        selected = PopupState.values[0] + 5;
        if (LoadItemCount <= selected) selected = (PopupState.values[0] + 30) % 5;
        PopupState.values[0] = selected;
        break;
    case -1:
        selected = PopupState.values[0] - 5;
        if (selected < 0) {
            selected = PopupState.values[0] + 20;
            while (selected >= LoadItemCount) selected -= 5;
        }
        PopupState.values[0] = selected;
        break;
    case -4:
        selected = PopupState.values[0] + 1;
        if (LoadItemCount <= selected) selected = 0;
        PopupState.values[0] = selected;
        break;
    case -3:
        selected = PopupState.values[0] - 1;
        if (selected < 0) selected = LoadItemCount - 1;
        PopupState.values[0] = selected;
        break;
    }
    int *popup = PopupState.values;
    int row = popup[0] / 5;
    Item *inventory = Xion.record.items;
    if (popup[1] + 2 < row) {
        popup[1] = row - 2;
        int count = LoadPreFixResetItem(popup[1]);
        LoadItemCount = count;
        if (count > 15) count = 15;
        LoadTargetItemIcon(inventory, count);
    }
    row = popup[0] / 5;
    if (row < popup[1]) {
        popup[1] = row;
        int count = LoadPreFixResetItem(popup[1]);
        LoadItemCount = count;
        if (count > 15) count = 15;
        LoadTargetItemIcon(inventory, count);
    }
    int page = popup[1];
    Item **selection = pSelectedItem.items;
    int position = popup[0];
    selection[0] = &Xion.record.items[TargetItemNumber[position - page * 5]];
}
