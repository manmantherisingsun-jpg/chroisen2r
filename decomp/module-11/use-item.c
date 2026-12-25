#include "../include/buff.h"
#include "../include/item-tables.h"
#include "../include/skill-counts.h"
#include "../include/selected-items.h"
#include "../include/item-state.h"
#include "../include/menu-state.h"
#include "../include/text.h"
#include "../include/entity.h"
#include "../include/player.h"
#include "../include/item-globals.h"
#include "../include/graphics-globals.h"
#include "../include/popup.h"

/* .dynsym: alicebufftime is a 4-byte word. */
extern int alicebufftime;

extern int GetMenuStateVal(int depth);
extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern void CallPopup(int kind, int first, int second);
extern void FormalMessage2(const char *text, int unused, int color);
extern int CanSave(void), GetIdleSlotCount(void);
extern int CallEffectSet(int kind, int x, int y, int a3, int a4);
extern void SetAniDigit(int number, int x, int y, int kind, int flag);
extern void CheckTitleName(unsigned kind, unsigned variant, int amount);
extern int getTitleNameLevel(unsigned title);
extern void ResetStat(void), ResetSkill(void), FreeSkill(int group);
extern void SetCompareXion(int mode), UpdateCharacterData(void);
extern int WINE_RAND(int range), WINE_ROOT_I(int value);
extern int getItemKind(int kind,unsigned number,int count);
extern int GetMyRandomEquip(int kind, int grade, int level);
extern void GetItemLevel(int kind, int grade, int level);
extern void GetCashEquip(int kind, int count), GetCashEquipOne(int kind);
extern int CallWarp(void);
extern int GetItemSlotNum(int kind, int number);
extern void SetBuff(int kind1, int value1, int kind2, int value2, int kind3, int value3,
                    int duration, int icon);
extern int IsBuffRun(int kind);
extern int LoadUpgradableItem(int grade, int page);
extern void LoadTargetItemIcon(Item *items, int count);
extern void LoadItemIcon(Item *items, int count, int first);
extern void LoadFuctionDial(int kind);
extern int HasUpgradeJobQuest(void);
extern void setDescript(int kind, unsigned char index, int x, int y, int width, int height,
                        int lineHeight, int a8, int a9, int a10, int *position);
extern void SetItemCoolTime(int slot, int time);
extern void QuestValCheck_UseItem(int kind, int number);
extern void TrashItem(Item *item, int count);
extern int SaveData(int slot);

/* UseItem -- : apply a consumable (kind 32) item's effect, then start its cool
   time, count the quest progress and consume it. */
void UseItem(Item *item, int icon)

{
  int title;
  unsigned char base;
  int x;
  int y;

  if (item->kind != 32) return;
  if (item->stats.values[ITEM_STAT_BONUS_KIND] != 0 &&
      ItemCoolTime.records[item->stats.values[ITEM_STAT_BONUS_KIND] - 1].cooldown != 0) {
    FormalMessage2(ppStr.rows[667],0,3);
    return;
  }
  if (item->flags & 0x10) {
    switch (CanSave()) {
    case 1:
      FormalMessage2(ppStr.rows[365],0,2);
      return;
    case 2:
      FormalMessage2(ppStr.rows[366],0,2);
      return;
    case 3:
      FormalMessage2(ppStr.rows[367],0,2);
      return;
    }
  }
  switch (item->stats.values[ITEM_STAT_PRIMARY]) {
  case 1:
    gEntity.entities[0].health += item->stats.values[ITEM_STAT_SECONDARY];
    if (gEntity.entities[0].health > gEntity.entities[0].maximumHealth)
      gEntity.entities[0].health = gEntity.entities[0].maximumHealth;
    CallEffectSet(81,gEntity.entities[0].x,gEntity.entities[0].y,0,1);
    SetAniDigit(item->stats.values[ITEM_STAT_SECONDARY],gEntity.entities[0].x,
                gEntity.entities[0].y - gEntity.entities[0].height,0,3);
    CheckTitleName(12,-1,1);
    break;
  case 2:
    Xion.record.manaResource.current += item->stats.values[ITEM_STAT_SECONDARY];
    if (Xion.record.manaResource.current > Xion.record.manaResource.maximum)
      Xion.record.manaResource.current = Xion.record.manaResource.maximum;
    CallEffectSet(25,gEntity.entities[0].x,gEntity.entities[0].y,0,1);
    SetAniDigit(item->stats.values[ITEM_STAT_SECONDARY],gEntity.entities[0].x,
                gEntity.entities[0].y - gEntity.entities[0].height,0,4);
    CheckTitleName(13,-1,1);
    break;
  case 3:
    gEntity.entities[0].health += item->stats.values[ITEM_STAT_SECONDARY];
    if (gEntity.entities[0].health > gEntity.entities[0].maximumHealth)
      gEntity.entities[0].health = gEntity.entities[0].maximumHealth;
    Xion.record.manaResource.current += item->stats.values[ITEM_STAT_SECONDARY];
    if (Xion.record.manaResource.current > Xion.record.manaResource.maximum)
      Xion.record.manaResource.current = Xion.record.manaResource.maximum;
    CallEffectSet(26,gEntity.entities[0].x,gEntity.entities[0].y,0,1);
    SetAniDigit(item->stats.values[ITEM_STAT_SECONDARY],gEntity.entities[0].x,
                gEntity.entities[0].y - gEntity.entities[0].height,0,3);
    SetAniDigit(item->stats.values[ITEM_STAT_SECONDARY],gEntity.entities[0].x,
                gEntity.entities[0].y - gEntity.entities[0].height - 15,0,4);
    CheckTitleName(12,-1,1);
    CheckTitleName(13,-1,1);
    break;
  case 4:
    if (item->stats.values[ITEM_STAT_SECONDARY] * gEntity.entities[0].maximumHealth / 100 +
        gEntity.entities[0].health <= gEntity.entities[0].maximumHealth)
      gEntity.entities[0].health += item->stats.values[ITEM_STAT_SECONDARY] * gEntity.entities[0].maximumHealth / 100;
    else
      gEntity.entities[0].health = gEntity.entities[0].maximumHealth;
    CallEffectSet(81,gEntity.entities[0].x,gEntity.entities[0].y,0,1);
    SetAniDigit(item->stats.values[ITEM_STAT_SECONDARY] * gEntity.entities[0].maximumHealth / 100,
                gEntity.entities[0].x,gEntity.entities[0].y - gEntity.entities[0].height,0,3);
    CheckTitleName(12,-1,1);
    break;
  case 5:
    if (item->stats.values[ITEM_STAT_SECONDARY] * Xion.record.manaResource.maximum / 100 +
        Xion.record.manaResource.current <= Xion.record.manaResource.maximum)
      Xion.record.manaResource.current += item->stats.values[ITEM_STAT_SECONDARY] * Xion.record.manaResource.maximum / 100;
    else
      Xion.record.manaResource.current = Xion.record.manaResource.maximum;
    CallEffectSet(81,gEntity.entities[0].x,gEntity.entities[0].y,0,1);
    SetAniDigit(Xion.record.manaResource.maximum * item->stats.values[ITEM_STAT_SECONDARY] / 100,
                gEntity.entities[0].x,gEntity.entities[0].y - gEntity.entities[0].height,0,4);
    CheckTitleName(13,-1,1);
    break;
  case 6:
    if (item->stats.values[ITEM_STAT_SECONDARY] * gEntity.entities[0].maximumHealth / 100 +
        gEntity.entities[0].health <= gEntity.entities[0].maximumHealth)
      gEntity.entities[0].health += item->stats.values[ITEM_STAT_SECONDARY] * gEntity.entities[0].maximumHealth / 100;
    else
      gEntity.entities[0].health = gEntity.entities[0].maximumHealth;
    if (item->stats.values[ITEM_STAT_SECONDARY] * Xion.record.manaResource.maximum / 100 +
        Xion.record.manaResource.current <= Xion.record.manaResource.maximum)
      Xion.record.manaResource.current += item->stats.values[ITEM_STAT_SECONDARY] * Xion.record.manaResource.maximum / 100;
    else
      Xion.record.manaResource.current = Xion.record.manaResource.maximum;
    CallEffectSet(26,gEntity.entities[0].x,gEntity.entities[0].y,0,1);
    SetAniDigit(item->stats.values[ITEM_STAT_SECONDARY] * gEntity.entities[0].maximumHealth / 100,
                gEntity.entities[0].x,gEntity.entities[0].y - gEntity.entities[0].height,0,3);
    SetAniDigit(Xion.record.manaResource.maximum * item->stats.values[ITEM_STAT_SECONDARY] / 100,
                gEntity.entities[0].x,gEntity.entities[0].y - gEntity.entities[0].height - 15,
                0,4);
    CheckTitleName(12,-1,1);
    CheckTitleName(13,-1,1);
    break;
  case 7:
    ResetStat();
    CallPopup(151,0,0);
    break;
  case 8:
    ResetSkill();
    CallPopup(150,0,0);
    break;
  case 9:
    ResetSkill();
    ResetStat();
    CallPopup(152,0,0);
    break;
  case 10:
    if (Xion.record.itemAttributePointsGranted < 30) {
      Xion.record.itemAttributePointsGranted += 3;
      Xion.record.attributePoints += 3;
      SetCompareXion(0);
      break;
    }
    FormalMessage2(ppStr.rows[368],0,3);
    return;
  case 11:
    if (Xion.record.itemSkillPointsGranted < 10) {
      Xion.record.itemSkillPointsGranted += 1;
      Xion.record.skillPoints += 1;
      break;
    }
    FormalMessage2(ppStr.rows[368],0,3);
    return;
  case 12:
    if (GetIdleSlotCount() != 0 &&
        getItemKind(33,WINE_RAND(1) * 4 + 183,
                    item->stats.values[ITEM_STAT_SECONDARY] + WINE_RAND(item->stats.values[ITEM_STAT_DURATION])) == -1) {
      FormalMessage2(ppStr.rows[369],0,3);
      return;
    }
    if (GetMenuStateVal(0) == 9)
      LoadItemIcon(Xion.record.items,Xion.record.bagCapacity[GetMenuStateVal(2)],
                   GetMenuStateVal(2) * 25);
    break;
  case 13:
    if (GetIdleSlotCount() == 0) {
      FormalMessage2(ppStr.rows[369],0,3);
      return;
    }
    if (GetMyRandomEquip(item->stats.values[ITEM_STAT_SECONDARY],item->stats.values[ITEM_STAT_DURATION],
                         gEntity.entities[0].level) == -1) {
      CallPopup(95,24,0);
      return;
    }
    CallPopup(95,25,0);
    if (GetMenuStateVal(0) == 9)
      LoadItemIcon(Xion.record.items,Xion.record.bagCapacity[GetMenuStateVal(2)],
                   GetMenuStateVal(2) * 25);
    break;
  case 14:
    if (GetIdleSlotCount() <= 6) {
      FormalMessage2(ppStr.rows[369],0,3);
      return;
    }
    GetCashEquip(item->stats.values[ITEM_STAT_SECONDARY] - 1,3);
    CallPopup(95,25,0);
    if (GetMenuStateVal(0) == 9)
      LoadItemIcon(Xion.record.items,Xion.record.bagCapacity[GetMenuStateVal(2)],
                   GetMenuStateVal(2) * 25);
    break;
  case 15:
    if (GetIdleSlotCount() == 0) {
      FormalMessage2(ppStr.rows[369],0,3);
      return;
    }
    GetItemLevel(WINE_RAND(11) + 1,WINE_RAND(90) + 5,WINE_ROOT_I(WINE_RAND(24) + 1) / 100);
    CallPopup(95,25,0);
    if (GetMenuStateVal(0) == 9)
      LoadItemIcon(Xion.record.items,Xion.record.bagCapacity[GetMenuStateVal(2)],
                   GetMenuStateVal(2) * 25);
    break;
  case 16:
    CallPopup(141,0,0);
    return;
  case 17:
    if (CallWarp() == 0) return;
    break;
  case 18:
    if (GetIdleSlotCount() == 0) {
      FormalMessage2(ppStr.rows[369],0,3);
      return;
    }
    GetItemLevel(WINE_RAND(18) + 13,WINE_RAND(90) + 5,WINE_ROOT_I(WINE_RAND(24) + 1) / 100);
    CallPopup(95,25,0);
    if (GetMenuStateVal(0) == 9)
      LoadItemIcon(Xion.record.items,Xion.record.bagCapacity[GetMenuStateVal(2)],
                   GetMenuStateVal(2) * 25);
    break;
  case 19:
    if (getTitleNameLevel(26) && getTitleNameLevel(27) && getTitleNameLevel(28) &&
        getTitleNameLevel(29)) {
      FormalMessage2(ppStr.rows[367],0,3);
      return;
    }
    do {
      title = WINE_RAND(3);
    } while (getTitleNameLevel(title + 26) != 0);
    CheckTitleName(title + 17,-1,1);
    break;
  case 20:
  case 21:
    break;
  case 22:
    CallPopup(155,0,GetItemSlotNum(item->kind,item->number));
    return;
  case 23:
    SetBuff(194,item->stats.values[ITEM_STAT_SECONDARY] * 12,0,0,0,0,item->stats.values[ITEM_STAT_SECONDARY] * 12,
            icon);
    break;
  case 24:
    if (IsBuffRun(item->stats.values[ITEM_STAT_SECONDARY]) == 1 &&
        (item->stats.values[ITEM_STAT_SECONDARY] == 72 || item->stats.values[ITEM_STAT_SECONDARY] == 74)) {
      FormalMessage2(ppStr.rows[370],0,3);
      return;
    }
    SetBuff(item->stats.values[ITEM_STAT_SECONDARY],item->stats.values[ITEM_STAT_DURATION],0,0,0,0,item->costume * 12,
            icon);
    break;
  case 25:
    LoadItemCount = LoadUpgradableItem(item->stats.values[ITEM_STAT_SECONDARY],0);
    if (LoadItemCount == 0) {
      CallPopup(95,13,0);
      return;
    }
    tempuseitem = item->stats.values[ITEM_STAT_SECONDARY];
    LoadTargetItemIcon(Xion.record.items,LoadItemCount > 10 ? 10 : LoadItemCount);
    pSelectedItem.items[0] = &Xion.record.items[TargetItemNumber[0]];
    CallPopup(142,0,0);
    return;
  case 26:
    if (alicebufftime == 0) {
      FormalMessage2(ppStr.rows[371],0,3);
      return;
    }
    if (alicebuffboost != 0) {
      FormalMessage2(ppStr.rows[370],0,3);
      return;
    }
    alicebuffboost = 1;
    UpdateCharacterData();
    break;
  case 27:
    if (IsBuffRun(72) == 1 && IsBuffRun(74) == 1) {
      FormalMessage2(ppStr.rows[370],0,3);
      return;
    }
    SetBuff(72,item->stats.values[ITEM_STAT_SECONDARY],0,0,0,0,item->stats.values[ITEM_STAT_DURATION] * 12,icon);
    SetBuff(74,item->stats.values[ITEM_STAT_SECONDARY],0,0,0,0,item->stats.values[ITEM_STAT_DURATION] * 12,icon);
    break;
  case 28:
    break;
  case 29:
    LoadFuctionDial(item->stats.values[ITEM_STAT_SECONDARY]);
    break;
  case 30:
    if (gSkillCount[2] != 0) {
      CallPopup(95,30,0);
      return;
    }
    ResetSkill();
    if (Xion.record.jobAdvancement > 1) break;
    if (Xion.record.jobAdvancement == 1) {
      FreeSkill(1);
      Xion.record.jobAdvancement = 0;
    }
    CallPopup(166,0,0);
    base = Xion.record.job / 3 * 3;
    x = GetHScreenSizeX() + m_scale * -95;
    y = GetHScreenSizeY() + m_scale * -40;
    setDescript(4,base,x,y,m_scale * 187,m_scale * 140,m_scale * 15,1,10,0,&PopupState.values[1]);
    break;
  case 31:
    if (gSkillCount[1] == 0) {
      CallPopup(95,31,0);
      return;
    }
    if (gSkillCount[2] != 0) {
      CallPopup(95,30,0);
      return;
    }
    if (HasUpgradeJobQuest()) {
      CallPopup(95,32,0);
      return;
    }
    CallPopup(167,0,0);
    break;
  case 32:
    if (GetIdleSlotCount() <= 5) {
      FormalMessage2(ppStr.rows[369],0,3);
      return;
    }
    getItemKind(33,183,5);
    getItemKind(33,187,5);
    getItemKind(33,188,5);
    GetMyRandomEquip(5,5,WINE_RAND(90) + 5);
    GetMyRandomEquip(5,5,WINE_RAND(90) + 5);
    getItemKind(Xion.record.weaponKind + 1,81,1);
    CallPopup(95,25,0);
    if (GetMenuStateVal(0) == 9)
      LoadItemIcon(Xion.record.items,Xion.record.bagCapacity[GetMenuStateVal(2)],
                   GetMenuStateVal(2) * 25);
    break;
  case 33:
    if (GetIdleSlotCount() <= 5) {
      FormalMessage2(ppStr.rows[369],0,3);
      return;
    }
    getItemKind(33,183,5);
    getItemKind(33,187,5);
    getItemKind(33,188,5);
    GetMyRandomEquip(5,5,WINE_RAND(90) + 5);
    GetMyRandomEquip(5,5,WINE_RAND(90) + 5);
    getItemKind(Xion.record.weaponKind + 1,81,1);
    CallPopup(95,25,0);
    if (GetMenuStateVal(0) == 9)
      LoadItemIcon(Xion.record.items,Xion.record.bagCapacity[GetMenuStateVal(2)],
                   GetMenuStateVal(2) * 25);
    break;
  case 34:
    if (GetIdleSlotCount() <= 5) {
      FormalMessage2(ppStr.rows[369],0,3);
      return;
    }
    GetCashEquip(5,2);
    if (GetMenuStateVal(0) == 9)
      LoadItemIcon(Xion.record.items,Xion.record.bagCapacity[GetMenuStateVal(2)],
                   GetMenuStateVal(2) * 25);
    break;
  case 35:
    if (GetIdleSlotCount() <= 2) {
      FormalMessage2(ppStr.rows[369],0,3);
      return;
    }
    GetCashEquip(5,1);
    if (GetMenuStateVal(0) == 9)
      LoadItemIcon(Xion.record.items,Xion.record.bagCapacity[GetMenuStateVal(2)],
                   GetMenuStateVal(2) * 25);
    break;
  case 36:
    if (GetIdleSlotCount() <= 0) {
      FormalMessage2(ppStr.rows[369],0,3);
      return;
    }
    GetCashEquipOne(5);
    if (GetMenuStateVal(0) == 9)
      LoadItemIcon(Xion.record.items,Xion.record.bagCapacity[GetMenuStateVal(2)],
                   GetMenuStateVal(2) * 25);
    break;
  case 37:
    if (Xion.record.jobAdvancement == 0) {
      CallPopup(95,31,0);
      return;
    }
    ResetSkill();
    if (Xion.record.jobAdvancement == 1) {
      FreeSkill(1);
      Xion.record.jobAdvancement = 0;
      CallPopup(166,0,0);
      base = Xion.record.job / 3 * 3;
      x = GetHScreenSizeX() + m_scale * -95;
      y = GetHScreenSizeY() + m_scale * -40;
      setDescript(4,base,x,y,m_scale * 187,m_scale * 140,m_scale * 15,1,10,0,
                  &PopupState.values[1]);
    }
    if (Xion.record.jobAdvancement == 2) {
      FreeSkill(1);
      FreeSkill(2);
      Xion.record.jobAdvancement = 0;
      CallPopup(169,0,0);
      base = Xion.record.job / 3 * 3;
      x = GetHScreenSizeX() + m_scale * -95;
      y = GetHScreenSizeY() + m_scale * -40;
      setDescript(4,base,x,y,m_scale * 187,m_scale * 140,m_scale * 15,1,10,0,
                  &PopupState.values[1]);
    }
    break;
  }
  SetItemCoolTime(item->stats.values[ITEM_STAT_BONUS_KIND],item->stats.values[ITEM_STAT_BONUS_VALUE]);
  QuestValCheck_UseItem(item->kind,item->number);
  if (!(item->flags & 1)) TrashItem(item,1);
  if (item->flags & 2) SaveData(SelectedSaveSlot);
}
