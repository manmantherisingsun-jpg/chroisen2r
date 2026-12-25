#include "../include/buff.h"

void SetItemCoolTime(int slot, int ticks) {
    if (slot) {
        int index = slot - 1;
        if (ticks <= 200) {
            ItemCoolTime.records[index].cooldown = ticks * 12;
        } else {
            ItemCoolTime.records[index].cooldown = ticks - 200;
        }
        ItemCoolTime.records[index].totalCooldown = ItemCoolTime.records[index].cooldown;
    }
}
