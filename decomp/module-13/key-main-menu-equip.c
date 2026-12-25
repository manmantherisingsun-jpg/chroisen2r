#include "../include/comparison.h"
#include "../include/item-globals.h"
#include "../include/item-tables.h"
#include "../include/player.h"
#include "../include/text.h"

extern Item AliceItem[4];

extern void CallPopup(int kind, int first, int second);
extern void FormalMessage(const char *first, const char *second, int index, int timer, unsigned char color);
extern int GetMenuStateDepth(void), GetMenuStateVal(int), GetMenuStateVal2(int);
extern void SetMenuStateVal(int, int), SetMenuStateVal2(int, int);
extern int LoadEquipableItem(int, int), IsEquipedItem(int), SetEquip(Item *);
extern void UnsetEquip(Item *), LoadTargetItemIcon(Item *, int), SetpSelectedItem(Item *);
extern void setAliceBuff(int), setNextAliceBuff(void), LoadAliceItemIcon(void);
extern void SetCompareXion(int), UpdateCharacterData(void);

/* KeyMainMenuEquip 0x619c4, 1232 bytes */
/* equipment page: choose a slot (depth 2), then an item for it (depth 3). */
void KeyMainMenuEquip(int key) {
    int slot, next, count;
    switch (GetMenuStateDepth()) {
    case 2:
        switch (key) {
        case -5:
            if (GetMenuStateVal(2) == 5 && Xion.record.weaponKind != 3) {
                FormalMessage(ppStr.rows[497], "", 1, 20, 0);
                return;
            }
            LoadItemCount = LoadEquipableItem(GetMenuStateVal(2), 0);
            if (GetMenuStateVal(2) == 10) {
                if (Xion.record.mainQuest <= 11) return;
                if (LoadItemCount == 0) {
                    CallPopup(40, 0, 0);
                    return;
                }
                if (AliceItem[3].kind != 0) {
                    CallPopup(39, 0, 0);
                    return;
                }
            } else if (LoadItemCount == 0) {
                CallPopup(23, 0, 0);
                return;
            }
            count = LoadItemCount;
            if (count > 5) count = 5;
            LoadTargetItemIcon(Xion.record.items, count);
            SetMenuStateVal(0, 3);
            if (GetMenuStateVal(2) <= 8) CompareXion.equipmentSlots[GetMenuStateVal(2)] = TargetItemNumber[0];
            UpdateCharacterData();
            return;
        case -16:
            SetMenuStateVal(-1, 1);
            return;
        case -2:
            GetMenuStateVal(2);
            slot = GetMenuStateVal(2);
            next = slot + 3;
            if (next > 8) next = slot - 6;
            SetMenuStateVal(next, 2);
            if (next == 9) return;
            if (Xion.record.equipment[next] == 255) return;
            SetpSelectedItem(&Xion.record.items[Xion.record.equipment[next]]);
            return;
        case -1:
            GetMenuStateVal(2);
            slot = GetMenuStateVal(2);
            next = slot - 3;
            if (next < 0) next = slot + 6;
            if (next != 9 && Xion.record.equipment[next] != 255)
                SetpSelectedItem(&Xion.record.items[Xion.record.equipment[next]]);
            SetMenuStateVal(next, 2);
            return;
        case -4:
            switch (GetMenuStateVal(2)) {
            case 8:
                if (Xion.record.mainQuest > 11) {
                    next = 10;
                    break;
                }
                /* fall through */
            case 10:
                next = 6;
                break;
            default:
                slot = GetMenuStateVal(2);
                next = slot + 1;
                if (next % 3 == 0) next = slot - 2;
                break;
            }
            SetMenuStateVal(next, 2);
            if (next == 9) return;
            if (Xion.record.equipment[next] == 255) return;
            SetpSelectedItem(&Xion.record.items[Xion.record.equipment[next]]);
            return;
        case -3:
            switch (GetMenuStateVal(2)) {
            case 6:
                if (Xion.record.mainQuest > 11) {
                    next = 10;
                    break;
                }
                /* fall through */
            case 10:
                next = 8;
                break;
            default:
                slot = GetMenuStateVal(2);
                next = slot - 1;
                if (next < 0 || next % 3 == 2) next = slot + 2;
                break;
            }
            SetMenuStateVal(next, 2);
            if (next == 9) return;
            if (Xion.record.equipment[next] == 255) return;
            SetpSelectedItem(&Xion.record.items[Xion.record.equipment[next]]);
            return;
        }
        return;
    case 3:
        switch (key) {
        case -16:
            SetMenuStateVal(-1, 2);
            SetCompareXion(0);
            return;
        case -4:
            next = 0;
            if (GetMenuStateVal(3) + 1 < LoadItemCount) next = GetMenuStateVal(3) + 1;
            SetMenuStateVal(next, 3);
            if (GetMenuStateVal(3) - GetMenuStateVal2(3) > 4) {
                SetMenuStateVal2(GetMenuStateVal(3) - 4, 3);
                LoadItemCount = LoadEquipableItem(GetMenuStateVal(2), GetMenuStateVal2(3));
                count = LoadItemCount;
                if (count > 5) count = 5;
                LoadTargetItemIcon(Xion.record.items, count);
            } else if (GetMenuStateVal(3) - GetMenuStateVal2(3) < 0) {
                SetMenuStateVal2(GetMenuStateVal(3), 3);
                LoadItemCount = LoadEquipableItem(GetMenuStateVal(2), GetMenuStateVal2(3));
                count = LoadItemCount;
                if (count > 5) count = 5;
                LoadTargetItemIcon(Xion.record.items, count);
            }
            if (GetMenuStateVal(2) <= 8)
                CompareXion.equipmentSlots[GetMenuStateVal(2)] = TargetItemNumber[GetMenuStateVal(3) - GetMenuStateVal2(3)];
            UpdateCharacterData();
            return;
        case -3:
            if (GetMenuStateVal(3) <= 0)
                next = LoadItemCount - 1;
            else
                next = GetMenuStateVal(3) - 1;
            SetMenuStateVal(next, 3);
            if (GetMenuStateVal(3) - GetMenuStateVal2(3) > 4) {
                SetMenuStateVal2(GetMenuStateVal(3) - 4, 3);
                LoadItemCount = LoadEquipableItem(GetMenuStateVal(2), GetMenuStateVal2(3));
                count = LoadItemCount;
                if (count > 5) count = 5;
                LoadTargetItemIcon(Xion.record.items, count);
            } else if (GetMenuStateVal(3) < GetMenuStateVal2(3)) {
                SetMenuStateVal2(GetMenuStateVal(3), 3);
                LoadItemCount = LoadEquipableItem(GetMenuStateVal(2), GetMenuStateVal2(3));
                count = LoadItemCount;
                if (count > 5) count = 5;
                LoadTargetItemIcon(Xion.record.items, count);
            }
            if (GetMenuStateVal(2) <= 8)
                CompareXion.equipmentSlots[GetMenuStateVal(2)] = TargetItemNumber[GetMenuStateVal(3) - GetMenuStateVal2(3)];
            UpdateCharacterData();
            return;
        case -5:
            if (GetMenuStateVal(2) == 10) {
                setAliceBuff(TargetItemNumber[GetMenuStateVal(3) - GetMenuStateVal2(3)]);
                setNextAliceBuff();
                LoadAliceItemIcon();
                SetMenuStateVal(-1, 2);
                SetCompareXion(0);
                UpdateCharacterData();
                return;
            }
            if (IsEquipedItem(TargetItemNumber[GetMenuStateVal(3) - GetMenuStateVal2(3)]) != 0) {
                UnsetEquip(&Xion.record.items[TargetItemNumber[GetMenuStateVal(3) - GetMenuStateVal2(3)]]);
                FormalMessage(ppStr.rows[498], "", 1, 20, 0);
            } else if (SetEquip(&Xion.record.items[TargetItemNumber[GetMenuStateVal(3) - GetMenuStateVal2(3)]]) == 1) {
                FormalMessage(ppStr.rows[499], "", 1, 20, 0);
            }
            return;
        }
        return;
    }
}
