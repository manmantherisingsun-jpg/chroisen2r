#include "../include/entity.h"
#include "../include/player.h"

extern int GetEntityKind(int, int);
extern void SetEnemyStat(int, int, int);

/* SetRecallStat (0x9175c): rescales both recalled summons (entity kind 200).
 * LoadRecall stores getSkillVal(188) in unk_10e8 and getSkillVal(187) in unk_10e9;
 * the stored skill-187 value is read into an int, as LoadRecall's own
 * `getSkillVal(187) / 2` is an int halving (retail asrs, not lsrs). */
void SetRecallStat(void) {
    int slot;
    for (slot = 0; slot < 2; slot++) {
        int index = GetEntityKind(200, slot);
        if (index >= 0) {
            int scale;
            int skill187;
            SetEnemyStat(index, gEntity.entities[index].level, 1);
            scale = Xion.record.unk_8816[0] + 100;
            gEntity.entities[index].signedUnk28 =
                gEntity.entities[index].recallAttackPercent * gEntity.entities[index].signedUnk28 * scale / 10000;
            gEntity.entities[index].signedUnk24 =
                gEntity.entities[index].recallAttackPercent * gEntity.entities[index].signedUnk24 * scale / 10000;
            skill187 = gEntity.entities[index].recallSpeedBonus;
            gEntity.entities[index].speed = (gEntity.entities[index].baseSpeed + skill187 / 2) * scale / 100;
        }
    }
}
