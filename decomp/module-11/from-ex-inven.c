#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/item-banks.h"
#include "../include/player.h"
#include "../include/menu-state.h"

extern int GetIdleSlotNum(void);
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned);
extern void *memset(void *, int, unsigned);
#endif
extern void SaveExInvenData(void);
extern void QuestValCheck_GetItemTotal(void);
extern void NPChasCompletingQuest(void);
extern int SaveData(int slot);

/* FromExInven: move one extra-inventory item into an available carried slot. */
int FromExInven(int index) {
    int slot = GetIdleSlotNum();
    memcpy(&Xion.record.items[slot], &ExinvenData.records[index], sizeof(Item));
    memset(&ExinvenData.records[index], 0, sizeof(Item));
    SaveExInvenData();
    QuestValCheck_GetItemTotal();
    NPChasCompletingQuest();
    SaveData(SelectedSaveSlot);
    return 1;
}
