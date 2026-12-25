#include "../include/buff.h"
#include "../include/item-tables.h"
#include "../include/selected-items.h"
#include "../include/player.h"
/* Item helpers: , 0x4b5e0..0x4b602, 0x5018c,
   0x50300, 0x51eac, 0x71604, 0x92538. */

extern int GetCharValDECODE(signed char value, int key);
extern void SetCharValENCODE(signed char *out, int value, int key);
void SetpSelectedItem(void *item) { pSelectedItem.items[0] = item; }
int GetStrenthenStonCount(void) { return 1; }
int GetProtectBookCount(void) { return 1; }
int GetArenaGold(void) { return 100000; }
int IsCountableItem(unsigned kind) { return kind - 32 <= 2; }
int getItemEquipKind2(unsigned kind) { return kind - 1 < 12 ? 9 : -1; }
int GetStrenthenGold(const unsigned char *item) {
    int level = item[0x105];
    return level * level * *(const unsigned short *)(item + 0x12) * (item[0x107] + 1) * 10;
}
int GetItCount(const signed char *item) { return GetCharValDECODE(item[0x110], 0x7f223a9b); }
void SetItCount(signed char *item, int value) { SetCharValENCODE(item + 0x110, value, 0x7f223a9b); }

/* SetItemCoolTime; SetTitleName;
   SetShortCut. The cooldown reload observes truncation to 16 bits. */
extern unsigned short  ShortCutIconNum[];

extern void LoadShortCutImage(int slot);
void SetItemCoolTime(int slot, int ticks) {
    if (slot) {
        int index = slot - 1;
        ItemCooldown *cooldowns = ItemCoolTime.records;
        if (ticks <= 200) {
            cooldowns[index].cooldown = ticks * 12;
        } else {
            cooldowns[index].cooldown = ticks - 200;
        }
        cooldowns[index].totalCooldown = cooldowns[index].cooldown;
    }
}
void SetTitleName(unsigned char title) { Xion.bytes[0x882c] = title; }
void SetShortCut(int slot, unsigned char kind, unsigned char number, unsigned short icon) {
    ShortCutInfoKind[slot] = kind;
    ShortCutInfoNumber[slot] = number;
    ShortCutIconNum[slot] = icon;
    LoadShortCutImage(slot);
}
