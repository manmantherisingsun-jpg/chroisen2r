#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/comparison.h"
#include "../include/item-tables.h"
#include "../include/selected-items.h"
#include "../include/entity.h"
#include "../include/player.h"
#include "../include/popup.h"

extern unsigned char gNetData[], MyHeader[];

#ifndef C2R_PORT
extern unsigned strlen(const char *);
#endif
#ifdef C2R_PORT
extern int TelNumCheck(const char *);
#else
extern int strcmp(const char *, const char *), TelNumCheck(const char *);
#endif
extern int GetMenuStateDepth(void), GetMenuStateVal(int), GetMenuStateVal2(int);
extern void CallPopup(int kind, int first, int second);
extern void SetMenuStateVal(int, int), ClosePopup(void), CallPopupFirst(int, int, int), SetNSendItem(void);
extern void KeyMagicGive(int), SetpSelectedItem(void *), LoadSelectedItemIcon(void *, int), KeyMainMenuEquip(int), UpdateCharacterData(void);
extern int GetTouchArea(int, int);
#ifndef C2R_PORT
extern void * memcpy(void *, const void *, unsigned);
#endif
void KeySendItem(int key);
void TouchMagicGive(int area);
void TouchMainMenuEquip(int x, int y) {
    int area = GetTouchArea(x, y), depth = GetMenuStateDepth();
    switch (depth) {
    case 1:
        {
            if ((unsigned) area - 6 > 10) return;
            int selected = area - 6;
            KeyMainMenuEquip(- 5);
            SetMenuStateVal(selected, 2);
            if (area == 15) return;
            unsigned char item = Xion.record.equipment[selected];
            if (255 != item) SetpSelectedItem(&Xion.record.items[item]);
            return;
        }
    case 2:
        {
            int selected = area - 6;
            if (selected == GetMenuStateVal(2)) {
                KeyMainMenuEquip(- 5);
                return;
            }
            SetMenuStateVal(selected, 2);
            if (area == 15) return;
            unsigned char item = Xion.record.equipment[selected];
            if (255 != item) SetpSelectedItem(&Xion.record.items[item]);
            return;
        }
    case 3:
        {
            if (area == 6) {
                KeyMainMenuEquip(- 16);
                return;
            }
            if ((unsigned) area - 7 > 4) return;
            int selected = area - 7;
            int slot = GetMenuStateVal(3), start = GetMenuStateVal2(3);
            if (selected == slot - start) {
                KeyMainMenuEquip(- 5);
                return;
            }
            start = GetMenuStateVal2(3);
            SetMenuStateVal(selected + start, 3);
            if (GetMenuStateVal(2) > 8) {
                UpdateCharacterData();
                return;
            }
            int kind = GetMenuStateVal(2), index = GetMenuStateVal(3), first = GetMenuStateVal2(3);
            CompareXion.equipmentSlots[kind] = TargetItemNumber[index - first];
            UpdateCharacterData();
            return;
        }
    }
}
