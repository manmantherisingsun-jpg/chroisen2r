#include "../include/balance.h"
#include "../include/entity.h"
#include "../include/player.h"
#include "../include/item.h"
/* getDefense (0x91ff0), called by character stat recomputation. */






extern int StrengthenDef(int, int);

/* getDefense 0x91ff0, 372 bytes */
int getDefense(int stat, unsigned char *equip, int *options) {
    int level = gEntity.entities[0].level;
    int value = (level * BAL_T.values[6] + 5 + BAL_T.values[7] * stat + BAL_T.values[8]) / 10;
    if (equip[1] != 255) {
        int power = (Xion.record.items[equip[1]].stats.values[ITEM_STAT_PRIMARY] * (100 + options[78]) + 99) / 100;
        value += StrengthenDef(power, Xion.record.items[equip[1]].strengthen);
    }
    if (equip[4] != 255) {
        int power = (Xion.record.items[equip[4]].stats.values[ITEM_STAT_PRIMARY] * (100 + options[78]) + 99) / 100;
        value += StrengthenDef(power, Xion.record.items[equip[4]].strengthen);
    }
    if (equip[6] != 255) {
        int power = (Xion.record.items[equip[6]].stats.values[ITEM_STAT_PRIMARY] * (100 + options[78]) + 99) / 100;
        value += StrengthenDef(power, Xion.record.items[equip[6]].strengthen);
    }
    if (equip[7] != 255) {
        int power = (Xion.record.items[equip[7]].stats.values[ITEM_STAT_PRIMARY] * (100 + options[78]) + 99) / 100;
        value += StrengthenDef(power, Xion.record.items[equip[7]].strengthen);
    }
    if (equip[5] != 255) {
        int power = (Xion.record.items[equip[5]].stats.values[ITEM_STAT_PRIMARY] * (100 + options[78]) + 99) / 100;
        value += StrengthenDef(power, Xion.record.items[equip[5]].strengthen);
    }
    return ((options[62] + 100) * value + 99) / 100;
}
