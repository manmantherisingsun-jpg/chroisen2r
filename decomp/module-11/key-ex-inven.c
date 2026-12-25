#include "../include/item-banks.h"
#include "../include/options.h"
#include "../include/player.h"
#include "../include/item.h"






extern int GetMenuStateDepth(void), GetMenuStateVal(int depth);
extern void CallPopup(int kind, int first, int second);
extern void LoadItemIcon(struct Item *items, int count, int frame);
extern void SetMenuStateVal(int value, int depth);
extern void KeyMyInven(int key), KeyExInven2(int key);

_Static_assert(sizeof(struct Item) == 276, "item stride");
_Static_assert(sizeof(struct Player) == 34884, "player allocation");
_Static_assert(sizeof(OptionsRecord) == 150, "option allocation");

/* KeyExInven 0x56848, 176 bytes */
void KeyExInven(int key)
{
    int depth = GetMenuStateDepth();
    switch (depth) {
    case 2:
        switch (key) {
        case -16:
            SetMenuStateVal(-1, 1);
            break;
        case -5:
            if (MyOption.record.extraBags == 0) {
                CallPopup(95, 54, 0);
            } else {
                if (GetMenuStateVal(2) == 0) {
                    LoadItemIcon(Xion.record.items, Xion.record.bagCapacity[0], 0);
                } else {
                    LoadItemIcon(ExinvenData.records, 25, 0);
                }
                SetMenuStateVal(0, 3);
            }
            break;
        case -4:
        case -3:
            SetMenuStateVal(GetMenuStateVal(2) ^ 1, 2);
            break;
        }
        break;
    case 3:
    case 4:
        if (GetMenuStateVal(2) == 0) {
            KeyMyInven(key);
        } else {
            KeyExInven2(key);
        }
    }
}
