#include "../include/entity.h"
#include "../include/player.h"
#include "../include/item.h"
extern int getItemCostumKind(int), getItemEquipKind(int);
extern void SetXionBaseCostume(void *, int), SetCostumeData(int,int), LoadEntitysImage(void);
extern void LoadEquipIcon(void), UpdateCharacterData(void), SetCompareXion(int);





/* UnsetEquip 0x95404, 112 bytes */
void UnsetEquip(struct Item *item) {
    int costume = getItemCostumKind(item->kind);
    int equip = getItemEquipKind(item->kind);
    if (costume < 0) {
        return;
    }
    if (costume != 6 && costume <= 7) {
        SetXionBaseCostume(&gEntity.entities[0], item->kind);
        SetCostumeData(0, gEntity.entities[0].partKind);
        LoadEntitysImage();
    }
    Xion.record.equipment[equip] = 255;
    LoadEquipIcon();
    UpdateCharacterData();
    SetCompareXion(0);
}

