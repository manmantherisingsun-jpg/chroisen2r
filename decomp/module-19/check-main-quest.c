#include "../include/quest.h"
#include "../include/primitive.h"
#include "../include/file.h"
#include "../include/player.h"
#include <stddef.h>
/* Field names describe observed quest parsing and checks; unk_ fields remain unidentified. */
/* bool is C99 _Bool, as in the exact IsCorrectFilePointer (decomp/module-01/sqr.c). FileOpen returns
   IsCorrectFilePointer's _Bool; its definition is exact as
   `_Bool FileOpen(const char *, int)`, the prototype used here. Keeping FileOpen's
   result and the final comparison byte-wide is what lets retail tie the count == 22 store-flag to r0.
   The two explicit returns at the end are retail's shape: the exit-map mismatch returns false and the
   match check returns count == 22, so the success arm ends in its own block. Retail has no return after
   the FileOpen test (verified: adding `return result;` there changes 482 bytes), so when FileOpen fails
   the function falls out of the if with FileOpen's zero result still in r0 and jumps to the epilogue. */
typedef _Bool bool;
extern _Bool FileOpen(const char *path, int mode);
extern void FileClose(void);
#define true 1
#define false 0
_Static_assert(sizeof(QuestRecord) == 528, "quest stride");
_Static_assert(offsetof(QuestRecord, exitMap) == 18, "quest version");

static unsigned short ReadQuestShort(const unsigned char *data)
{
    return data[0] + data[1] * 256;
}

/* CheckMainQuest -- parse the main quest's serialized row into a local QuestRecord and compare its
 * 23 fields with the persisted Quest.records[0]. */
bool CheckMainQuest(void)
{
  QuestRecord quest;
  bool result;
  Byte *file;
  Byte *record;
  short questIndex;
  int comparisonCount;

  questIndex = Xion.record.mainQuest;
  result = FileOpen("data/quest.dat",1);
  if (result != 0) {
    file = FilePoint.data;
    record = file + ((UInt)file[questIndex * 4 + 2] * 256 + file[Xion.record.mainQuest * 4 + 1]);
    quest.mainQuest = *record;
    quest.primaryType = record[1];
    quest.primaryMap = ReadQuestShort(record + 2);
    quest.primaryA = record[4];
    quest.primaryB = record[5];
    quest.primaryC = record[6];
    quest.primaryD = record[7];
    quest.primaryE = record[8];
    if (record[9] != '\0') {
      quest.alternateType = record[9];
      quest.alternateMap = ReadQuestShort(record + 10);
      quest.alternateA = record[0xc];
      quest.alternateB = record[0xd];
      quest.alternateC = record[0xe];
    } else {
      quest.alternateType = quest.primaryType;
      quest.alternateMap = quest.primaryMap;
      quest.alternateA = quest.primaryA;
      quest.alternateB = quest.primaryB;
      quest.alternateC = quest.primaryC;
    }
    quest.packedA = record[15] + (record[16] << 8) + (record[17] << 16) + (record[18] << 24);
    quest.packedB = record[19] + (record[20] << 8) + (record[21] << 16) + (record[22] << 24);
    quest.rewardKind = record[0x17];
    quest.rewardIndex = record[0x18];
    quest.rewardCount = record[0x19];
    quest.npc = record[0x1a];
    quest.job = record[0x1b];
    quest.alternateNpc = record[0x1c];
    quest.alternateJob = record[0x1d];
    quest.exitMap = ReadQuestShort(record + 30);
    FileClose();
    comparisonCount = 0;
    if (Quest.records[0].mainQuest == quest.mainQuest) comparisonCount++;
    if (Quest.records[0].primaryType == quest.primaryType) comparisonCount++;
    if (Quest.records[0].primaryMap == quest.primaryMap) comparisonCount++;
    if (Quest.records[0].primaryA == quest.primaryA) comparisonCount++;
    if (Quest.records[0].primaryB == quest.primaryB) comparisonCount++;
    if (Quest.records[0].primaryC == quest.primaryC) comparisonCount++;
    if (Quest.records[0].primaryD == quest.primaryD) comparisonCount++;
    if (Quest.records[0].primaryE == quest.primaryE) comparisonCount++;
    if (Quest.records[0].alternateType == quest.alternateType) comparisonCount++;
    if (Quest.records[0].alternateMap == quest.alternateMap) comparisonCount++;
    if (Quest.records[0].alternateA == quest.alternateA) comparisonCount++;
    if (Quest.records[0].alternateB == quest.alternateB) comparisonCount++;
    if (Quest.records[0].alternateC == quest.alternateC) comparisonCount++;
    if (quest.packedA == Quest.records[0].packedA) comparisonCount++;
    if (quest.packedB == Quest.records[0].packedB) comparisonCount++;
    if (Quest.records[0].rewardKind == quest.rewardKind) comparisonCount++;
    if (Quest.records[0].rewardIndex == quest.rewardIndex) comparisonCount++;
    if (Quest.records[0].rewardCount == quest.rewardCount) comparisonCount++;
    if (Quest.records[0].npc == quest.npc) comparisonCount++;
    if (Quest.records[0].job == quest.job) comparisonCount++;
    if (Quest.records[0].alternateNpc == quest.alternateNpc) comparisonCount++;
    if (Quest.records[0].alternateJob == quest.alternateJob) comparisonCount++;
    if (Quest.records[0].exitMap != quest.exitMap)
      return false;
    return comparisonCount == 22;
  }
}
