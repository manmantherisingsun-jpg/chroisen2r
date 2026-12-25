#include "../include/player.h"



/* SetPassiveStat 0x91920, 144 bytes */
void SetPassiveStat(void) {
    unsigned char group = (unsigned)Xion.record.job / 3;
    /* The original dispatch table routes all four jobs to the same stores. */
    switch (group) {
    case 0:
        Xion.record.healthRegen = 3;
        Xion.record.manaRegen = 1;
        Xion.record.guardRatePermille = 0;
        Xion.record.healthLeechPermille = 0;
        Xion.record.manaLeechPermille = 0;
        Xion.record.healthOnKillPermille = 0;
        Xion.record.manaOnKillPermille = 0;
        Xion.record.enemyAttackReductionPermille = 0;
        Xion.record.enemyDefenseReductionPermille = 0;
        break;
    case 1:
        Xion.record.healthRegen = 3;
        Xion.record.manaRegen = 1;
        Xion.record.guardRatePermille = 0;
        Xion.record.healthLeechPermille = 0;
        Xion.record.manaLeechPermille = 0;
        Xion.record.healthOnKillPermille = 0;
        Xion.record.manaOnKillPermille = 0;
        Xion.record.enemyAttackReductionPermille = 0;
        Xion.record.enemyDefenseReductionPermille = 0;
        break;
    case 2:
        Xion.record.healthRegen = 3;
        Xion.record.manaRegen = 1;
        Xion.record.guardRatePermille = 0;
        Xion.record.healthLeechPermille = 0;
        Xion.record.manaLeechPermille = 0;
        Xion.record.healthOnKillPermille = 0;
        Xion.record.manaOnKillPermille = 0;
        Xion.record.enemyAttackReductionPermille = 0;
        Xion.record.enemyDefenseReductionPermille = 0;
        break;
    case 3:
        Xion.record.healthRegen = 3;
        Xion.record.manaRegen = 1;
        Xion.record.guardRatePermille = 0;
        Xion.record.healthLeechPermille = 0;
        Xion.record.manaLeechPermille = 0;
        Xion.record.healthOnKillPermille = 0;
        Xion.record.manaOnKillPermille = 0;
        Xion.record.enemyAttackReductionPermille = 0;
        Xion.record.enemyDefenseReductionPermille = 0;
        break;
    }
    Xion.record.damageReductionPermille = 0;
    Xion.record.simulationIntervalTenths = 10;
}

