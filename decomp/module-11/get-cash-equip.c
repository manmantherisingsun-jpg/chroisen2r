#include "../include/player.h"
/* GetCashEquip (0x53ba4), called by cash equipment redemption. */

extern int GetCashEquipKindNumber(int,int), GetCashEquipDetailNumber(int,int,int);
extern int getItemKind(int kind,unsigned number,int count);
/* GetCashEquip 0x53ba4, 152 bytes */
void GetCashEquip(int kind, unsigned flags) {
    int index;
    if (flags & 1) {
        for (index = 0; index < 3; index++) {
            if (GetCashEquipKindNumber(Xion.record.job, index) > 0) {
                int group = GetCashEquipKindNumber(Xion.record.job, index);
                int item = GetCashEquipDetailNumber(Xion.record.job, index, kind);
                getItemKind(group, item, 1);
            }
        }
    }
    if (flags & 2) {
        for (index = 3; index < 9; index++) {
            if (GetCashEquipKindNumber(Xion.record.job, index) > 0) {
                int group = GetCashEquipKindNumber(Xion.record.job, index);
                int item = GetCashEquipDetailNumber(Xion.record.job, index, kind);
                getItemKind(group, item, 1);
            }
        }
    }
}
