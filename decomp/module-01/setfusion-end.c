#include "../include/selected-items.h"
#include "../include/menu-state.h"
#include "../include/player.h"
#include "../include/item.h"






extern int SaveData(int slot);
extern void LoadSelectedItemIcon(SelectedItemBank *item, int flag);
extern int GetMenuStateVal(int slot);
extern void LoadItemIcon(struct Item *items, int count, int frame);
extern void CheckTitleName(unsigned kind, unsigned variant, int amount);
extern void QuestValCheck_ETC(int kind);

_Static_assert(sizeof(struct Item) == 276, "item stride");
_Static_assert(sizeof(struct Player) == 34884, "player allocation");

/* SetfusionEnd 0x1a590, 104 bytes */
void SetfusionEnd(void)
{
    int count;
    SaveData(SelectedSaveSlot);
    LoadSelectedItemIcon(&pSelectedItem, 1);
    count = Xion.record.bagCapacity[GetMenuStateVal(2)];
    LoadItemIcon(Xion.record.items, count, 25 * GetMenuStateVal(2));
    CheckTitleName(10, -1, 1);
    QuestValCheck_ETC(4);
}
