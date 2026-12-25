#include "../include/text.h"
#include "../include/entity.h"
#include "../include/player.h"
#include "../include/item.h"
#ifndef C2R_PORT
_Static_assert(sizeof(int) == 4 && sizeof(long) == 4 && sizeof(void *) == 4, "ARM32 matching widths");
#endif





extern int getItemEquipKind(int kind);
extern int getItemCostumKind(int), CanEquipable(int, int);
extern int GetItemSlotPos(const struct Item *item);
extern int GetLevelDes(void *);
extern void CallPopup(int kind, int first, int second);
extern void FormalMessage(const char *first, const char *second, int index, int timer, unsigned char color);
extern void SetCostumeData(int, int), LoadEntitysImage(void), LoadEquipIcon(void);
/* SetXionSkillIndex takes the entity index and its weapon kind: LoadEntity passes
   (index, variant) and this caller leaves the new weapon kind in r1. */
extern void SetXionSkillIndex(int, int), UpdateCharacterData(void), SetCompareXion(int);
/* SetEquip 0x95474, 344 bytes */
int SetEquip(struct Item *item) {
    int costume = getItemCostumKind(item->kind);
    int slot = getItemEquipKind(item->kind);
    if (costume >= 0) {
        if (!CanEquipable(item->kind, Xion.record.job)) {
            CallPopup(24, 0, 0);
            return 0;
        }
        if (item->level > gEntity.entities[0].level + GetLevelDes(item)) { CallPopup(35, 0, 0); return 0; } {
            unsigned char kind = item->kind;
            if (kind == 25 && Xion.record.weaponKind != 3) {
                FormalMessage(ppStr.rows[658], ppStr1.rows[658], 1, 20, 0);
                return 0;
            }
            if (costume != 6 && costume < 8) {
                gEntity.entities[0].costumes[costume] = item->costume;
                if (kind != 4 && kind < 13) {
                    gEntity.entities[0].costumes[1] = 0;
                    Xion.record.equipment[5] = 255;
                }
                SetCostumeData(0, gEntity.entities[0].partKind);
                LoadEntitysImage();
            }
            Xion.record.equipment[slot] = GetItemSlotPos(item);
            LoadEquipIcon();
            {
                unsigned char weapon = item->kind - 1;
                if (weapon < 12 && Xion.record.weaponKind != item->kind - 1) {
                    Xion.record.weaponKind = weapon;
                    gEntity.entities[0].weaponKind = weapon;
                    SetXionSkillIndex(0, weapon);
                }
            }
            UpdateCharacterData();
            SetCompareXion(0);
            return 1;
        }

    }
    return 0;
}
