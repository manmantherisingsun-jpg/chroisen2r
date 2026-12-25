/* Touch leaves: , 0x612a8, 0x6a4a8,
   0x6d270, 0x77f6c, 0x77f82, 0x7f4c4, 0x7fa38, 0x809c0. */
extern void ClosePopup(void), KeyNetNotice(int key),
    KeyQuest(int key), KeyHarbor(int key), KeyMainQuestPop(int key),
    KeySubQuestPop(int key), KeySubQuestCoplete(int key), SetMenuStateVal(int value, int slot);
extern int GetTouchArea(int x, int y);
/* TouchChroItemGet 0x4f95e, 12 bytes */
void TouchChroItemGet(unsigned touch) { if (!touch) ClosePopup(); }
/* KeyTitleNameDetail 0x612a8, 18 bytes */
void KeyTitleNameDetail(int key) { if (key == -16 || key == 35) ClosePopup(); }
/* TouchNetNotice 0x6a4a8, 20 bytes */
void TouchNetNotice(int x, int y) { if (!GetTouchArea(x, y)) KeyNetNotice(-5); }
/* TouchQuest 0x6d270, 22 bytes */
void TouchQuest(unsigned touch) { if (touch <= 14) { SetMenuStateVal(touch, 2); KeyQuest(-5); } }
/* TouchHarbor 0x77f6c, 22 bytes */
void TouchHarbor(unsigned touch) { if (touch <= 2) { SetMenuStateVal(touch, 2); KeyHarbor(-5); } }
/* TouchArenaMenu 0x77f82, 22 bytes */
void TouchArenaMenu(unsigned touch) { if (touch <= 2) { SetMenuStateVal(touch, 2); KeyHarbor(-5); } }
/* TouchMainQuestPop 0x7f4c4, 16 bytes */
void TouchMainQuestPop(unsigned touch) { if (!touch) KeyMainQuestPop(-5); }
/* TouchSubQuestPop 0x7fa38, 16 bytes */
void TouchSubQuestPop(unsigned touch) { if (!touch) KeySubQuestPop(-5); }
/* TouchSubQuestCoplete 0x809c0, 16 bytes */
void TouchSubQuestCoplete(unsigned touch) { if (!touch) KeySubQuestCoplete(-5); }
