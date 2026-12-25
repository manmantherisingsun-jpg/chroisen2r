#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/item-banks.h"
#include "../include/menu-state.h"
#include "../include/options.h"
#include "../include/player.h"
#include "../include/item.h"
#define ITEM_STACK_LIMIT 99
#define ITEM_SLOTS_PER_BAG 25







extern int GetItCount(const struct Item *item);
extern int findExInven(int kind, int number);
extern void SetItCount(struct Item *item, int count), SaveExInvenData(void);
extern int SaveData(int slot);
extern void QuestValCheck_GetItemTotal(void), NPChasCompletingQuest(void);
#ifndef C2R_PORT
extern void *memcpy(void *destination, const void *source, unsigned size);
extern void *memset(void *destination, int value, unsigned size);
#endif
/* InToExInven 0x560ac, 308 bytes */
/* merge stacks, then move any remainder into an empty slot. */
int InToExInven(int slot) {
    int moved = 0;
    int slotIndex;
    if (Xion.record.items[slot].kind > 31) {
        while (GetItCount(&Xion.record.items[slot]) > 0) {
            int index = findExInven(Xion.record.items[slot].kind, Xion.record.items[slot].number);
            if (index != -1) {
                int count = GetItCount(&ExinvenData.records[index]);
                int merged = ITEM_STACK_LIMIT;
                if (GetItCount(&Xion.record.items[slot]) + count <= ITEM_STACK_LIMIT) {
                    merged = GetItCount(&Xion.record.items[slot]) + count;
                }
                SetItCount(&ExinvenData.records[index], merged);
                SetItCount(&Xion.record.items[slot],
                            GetItCount(&Xion.record.items[slot]) +
                                (count - GetItCount(&ExinvenData.records[index])));
                moved = 1;
            } else {
                break;
            }
        }
        if (GetItCount(&Xion.record.items[slot]) <= 0) {
            SaveExInvenData();
            QuestValCheck_GetItemTotal();
            NPChasCompletingQuest();
            SaveData(SelectedSaveSlot);
            return 1;
        }
    }
    for (slotIndex = 0; slotIndex < MyOption.record.extraBags * ITEM_SLOTS_PER_BAG; slotIndex++) {
        if (!ExinvenData.records[slotIndex].kind) {
            memcpy(&ExinvenData.records[slotIndex], &Xion.record.items[slot], sizeof(struct Item));
            memset(&Xion.record.items[slot], 0, sizeof(struct Item));
            SaveExInvenData();
            QuestValCheck_GetItemTotal();
            NPChasCompletingQuest();
            SaveData(SelectedSaveSlot);
            return 1;
        }
    }
    return -moved;
}
