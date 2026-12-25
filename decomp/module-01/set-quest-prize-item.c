#include "../include/allocation-pointer-api.h"

/* SetQuestPrizeItem 0x1b4ec, 4 bytes */
int SetQuestPrizeItem(void) { return 1; }

/* DrawQuestPrizeItem 0x1b4f0, 2 bytes */
void DrawQuestPrizeItem(void) {}

/* KeyQuestPrizeItem 0x1b4f2, 2 bytes */
void KeyQuestPrizeItem(void) {}

/* TouchQuestPrizeItem 0x1b4f4, 2 bytes */
void TouchQuestPrizeItem(void) {}

/* DrawDungeonClear 0x2a710, 2 bytes */
void DrawDungeonClear(void) {}

/* GetHasDirect 0x2b578, 2 bytes: returns the room link it is given (callers test its door bits). */
int GetHasDirect(int link) { return link; }

/* getDPtr 0x44f78, 2 bytes */
void *getDPtr(void *allocation) {
    return allocation;
}

/* FreeChroShop 0x4e15c, 2 bytes */
void FreeChroShop(void) {}

/* GetChroItemTabCount 0x4fa82, 4 bytes */
int GetChroItemTabCount(void) { return 12; }

/* FreeTitleNameVal 0x5f15c, 2 bytes */
void FreeTitleNameVal(void) {}

/* TouchTitleNameDetail 0x612ba, 2 bytes */
void TouchTitleNameDetail(void) {}

/* getBPServerGameID 0x6a668, 4 bytes */
int getBPServerGameID(void) { return 201; }

/* CheckNetID 0x6b25c, 4 bytes */
int CheckNetID(void) { return 1; }

/* CheckDungeonTime 0x6b260, 4 bytes */
int CheckDungeonTime(void) { return 1; }

/* png_do_read_transformations 0x7d4fc, 2 bytes */
void png_do_read_transformations(void) {}

/* SetQuestCheck_Location 0x80700, 2 bytes */
void SetQuestCheck_Location(void) {}

/* SaveDataCheck 0x81028, 4 bytes */
int SaveDataCheck(void) { return 1; }

/* DrawGuide 0x84f7c, 2 bytes */
void DrawGuide(void) {}

/* SetBalance 0x93a48, 2 bytes */
void SetBalance(void) {}
