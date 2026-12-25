#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/item-tables.h"
#include "../include/selected-items.h"
#include "../include/entity.h"
#include "../include/player.h"
#include "../include/popup.h"

extern unsigned char gNetData[],MyHeader[],CompareXion[];

#ifndef C2R_PORT
extern unsigned strlen(const char *);
#endif
#ifdef C2R_PORT
extern int TelNumCheck(const char *);
#else
extern int strcmp(const char *,const char *),TelNumCheck(const char *);
#endif
extern int GetMenuStateDepth(void),GetMenuStateVal(int),GetMenuStateVal2(int);
extern void CallPopup(int kind, int first, int second);
extern void SetMenuStateVal(int,int), ClosePopup(void), CallPopupFirst(int,int,int), SetNSendItem(void);
extern void KeyMagicGive(int),SetpSelectedItem(void *),LoadSelectedItemIcon(void *,int),KeyMainMenuEquip(int),UpdateCharacterData(void);
extern int GetTouchArea(int,int);
#ifndef C2R_PORT
extern void *memcpy(void *,const void *,unsigned);
#endif
/* TouchMagicGive (0x6edac). */
void TouchMagicGive(int area) {
    switch (GetMenuStateDepth()) {
    case 1:
        if (area < 5) {
            SetMenuStateVal(area + GetMenuStateVal2(1), 1);
            {
                int slot = GetMenuStateVal(1), start = GetMenuStateVal2(1);
                SetpSelectedItem(&Xion.record.items[TargetItemNumber[slot - start]]);
                LoadSelectedItemIcon(pSelectedItem.items, 6);
            }
            KeyMagicGive(-5);
        } else if (area <= 7) {
            {
                int slot = GetMenuStateVal(1), start = GetMenuStateVal2(1);
                SetpSelectedItem(&Xion.record.items[TargetItemNumber[slot - start]]);
                LoadSelectedItemIcon(pSelectedItem.items, 6);
            }
            KeyMagicGive(-5);
            /* Confirmation changes the depth; handle the same area again. */
            TouchMagicGive(area);
        }
        break;
    case 2:
        if (area < 5) {
            KeyMagicGive(-16);
            SetMenuStateVal(area + GetMenuStateVal2(1), 1);
            {
                int slot = GetMenuStateVal(1), start = GetMenuStateVal2(1);
                SetpSelectedItem(&Xion.record.items[TargetItemNumber[slot - start]]);
                LoadSelectedItemIcon(pSelectedItem.items, 6);
            }
            KeyMagicGive(-5);
        } else if ((unsigned)(area - 5) <= 2) {
            SetMenuStateVal(area - 5, 2);
            KeyMagicGive(-5);
        }
        break;
    case 3:
        if ((unsigned)(area - 8) <= 3) {
            SetMenuStateVal(area - 8, 3);
            KeyMagicGive(-5);
        }
        break;
    case 4:
        if ((unsigned)(area - 8) <= 1) {
            SetMenuStateVal(area - 8, 4);
            KeyMagicGive(-5);
        }
        break;
    case 5:
        if (area == 8) {
            KeyMagicGive(-5);
        }
        break;
    }
}

