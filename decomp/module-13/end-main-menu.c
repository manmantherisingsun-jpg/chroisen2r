#include "../include/event.h"
#include "../include/menu.h"
extern int GetMenuStateVal(int slot);
extern void SetMenuStateVal(int value, int slot);
extern void FreeMainUI(void);
extern void FreeTitleNameStr(void);



/* EndMainMenu 0x5f204, 88 bytes */
void EndMainMenu(void) {
    if (GetMenuStateVal(0) == 9) {
        SetMenuStateVal(2, 0);
        MenuState.records[0].frame = 10;
    }
    FreeMainUI();
    FreeTitleNameStr();
    DESet.bytes[0x4aa] = 0;
    DESet.bytes[0x4ab] = 0;
    DESet.bytes[0x4ac] = 0;
    DESet.bytes[0x4ad] = 0;
}
