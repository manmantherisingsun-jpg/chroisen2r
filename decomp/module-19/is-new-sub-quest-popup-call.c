#include "../include/player.h"
/* Original bitsets, 0x7e758, 0x7e9c8, 0x7efcc,
   0x7eff4. The clear helper intentionally clears the entire byte. */



/* IsNewSubQuestPopupCall 0x7e730, 40 bytes */
int IsNewSubQuestPopupCall(int id) { return (Xion.record.popupQuests[id >> 3] >> (id & 7)) & 1; }
/* SetNewSubQuestPopupCall 0x7e758, 40 bytes */
void SetNewSubQuestPopupCall(int id) { Xion.record.popupQuests[id >> 3] |= 1 << (id & 7); }
/* IsCompleteSubQuest 0x7e9c8, 40 bytes */
int IsCompleteSubQuest(int id) { return (Xion.record.completedQuests[id >> 3] >> (id & 7)) & 1; }
/* SetCompleteSubQuest 0x7efcc, 40 bytes */
void SetCompleteSubQuest(int id) { Xion.record.completedQuests[id >> 3] |= 1 << (id & 7); }
/* UnSetCompleteSubQuest 0x7eff4, 28 bytes */
void UnSetCompleteSubQuest(int id) { Xion.record.completedQuests[id >> 3] = 0; }
