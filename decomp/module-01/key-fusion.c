#include "../include/item-tables.h"
#include "../include/selected-items.h"
#include "../include/menu-state.h"
#include "../include/player.h"
#include "../include/item-globals.h"
#include "../include/popup.h"




extern void ClosePopup(void), CallPopup(int, int, int), Endfusion(void), EndPreFixReset(void);
extern void LoadSelectedItemIcon(void *, int);
extern int LoadFusionItem(int page), LoadPreFixResetItem(int page);
extern void LoadTargetItemIcon(void *, int), MakeItemPreFix(int, int, void *, void *);
extern int SaveData(int slot);
extern void TrashItemKind(unsigned kind, unsigned index, int count);

/* KeyFusion 0x15c90, 364 bytes */
void KeyFusion(int key) {
    int selected;
    switch (key) {
    case -16:
        Endfusion();
        return;
    case -5:
        ClosePopup();
        CallPopup(125, 0, 0);
        LoadSelectedItemIcon(pSelectedItem.items, 2);
        return;
    case 35:
        Xion.bytes[0x8805] ^= 1;
        return;
    case -2:
        selected = PopupState.values[0] + 5;
        if (LoadItemCount <= selected) selected = (PopupState.values[0] + 30) % 5;
        PopupState.values[0] = selected;
        break;
    case -1:
        selected = PopupState.values[0] - 5;
        if (selected < 0) {
            selected = PopupState.values[0] + 120;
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
    Player *player = &Xion.record;
    if (popup[1] + 2 < row) {
        popup[1] = row - 2;
        int count = LoadFusionItem(popup[1]);
        LoadItemCount = count;
        if (count > 15) count = 15;
        LoadTargetItemIcon(player->items, count);
    }
    row = popup[0] / 5;
    if (row < popup[1]) {
        popup[1] = row;
        int count = LoadFusionItem(popup[1]);
        LoadItemCount = count;
        if (count > 15) count = 15;
        LoadTargetItemIcon(player->items, count);
    }
    /* The original reads the popup fields separately, in page/position order. */
    int page = popup[1];
    Item **selection = pSelectedItem.items;
    int position = popup[0];
    selection[1] = &player->items[TargetItemNumber[position - page * 5]];
}

/* KeyPreFixReset 0x5466c, 388 bytes */
void KeyPreFixReset(int key) {
    int selected;
    switch (key) {
    case -16:
        EndPreFixReset();
        return;
    case -5: {
        unsigned char *item = (unsigned char *)pSelectedItem.items[0];
        /* Preserve the original call's grade-before-kind argument reads. */
        int grade = ((volatile unsigned char *)item)[261];
        int kind = ((volatile unsigned char *)item)[260];
        MakeItemPreFix(kind, grade, item + 270, item + 271);
        TrashItemKind(33, 189, 1);
        SaveData(SelectedSaveSlot);
        EndPreFixReset();
        return;
    }
    case 35:
        Xion.bytes[0x8805] ^= 1;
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
    Player *player = &Xion.record;
    if (popup[1] + 2 < row) {
        popup[1] = row - 2;
        int count = LoadPreFixResetItem(popup[1]);
        LoadItemCount = count;
        if (count > 15) count = 15;
        LoadTargetItemIcon(player->items, count);
    }
    row = popup[0] / 5;
    if (row < popup[1]) {
        popup[1] = row;
        int count = LoadPreFixResetItem(popup[1]);
        LoadItemCount = count;
        if (count > 15) count = 15;
        LoadTargetItemIcon(player->items, count);
    }
    int page = ((volatile int *)popup)[1];
    Item **selection = pSelectedItem.items;
    int position = ((volatile int *)popup)[0];
    selection[0] = &player->items[TargetItemNumber[position - page * 5]];
}
