#include "../include/selected-items.h"
#include "../include/item-tables.h"
#include "../include/item-globals.h"
#include "../include/popup.h"
#include "../include/text.h"
#include "../include/player.h"

/* .dynsym: SelectedItemFunc is a 4-byte word of item-menu function bits (header has a byte view). */
extern int SelectedItemFunc;

extern int GetMenuStateDepth(void), GetMenuStateVal(int);
extern void SetMenuStateVal(int value, int depth);
extern void SetpSelectedItem(Item *item);
extern void LoadItemIcon(Item *items, int count, int first);
extern void LoadTargetItemIcon(Item *items, int count);
extern void LoadSelectedItemIcon(SelectedItemBank *bank, int count);
extern void CallPopup(int kind, int first, int second);
extern void FormalMessage2(const char *text, int unused, int color);
extern int IsExistItem(Item *item), IsEquipedpItem(Item *item), IsEquipedItem(unsigned index);
extern void SetEquip(Item *item), UnsetEquip(Item *item);
extern void UseItem(Item *item, int icon);
extern int CanSave(void), GetIdleSlotCount(void);
extern int LoadFusionItem(int page), LoadPreFixResetItem(int kind);
extern void LoadOptionImage(void);
extern int getFunctionCount(int functions), getFunction(int functions, int index);

/* KeyMainMenuInven -- : key handling of the main-menu inventory page:
   choose a bag (depth 2), an item (depth 3), then one of the item's functions (depth 4). */
void KeyMainMenuInven(int key)

{
  int selected;
  int next;
  int count;

  switch (GetMenuStateDepth()) {
  case 2:
    switch (key) {
    case -0x10:
      SetMenuStateVal(-1,1);
      LoadItemIcon(Xion.record.items,Xion.record.bagCapacity[0],0);
      return;
    case -2:
      selected = GetMenuStateVal(2) + 1;
      if (selected > 4) selected = 0;
      while (!Xion.record.bagCapacity[selected]) {
        selected++;
        if (selected > 4) selected = 0;
      }
      SetMenuStateVal(selected,2);
      LoadItemIcon(Xion.record.items,Xion.record.bagCapacity[selected],selected * 25);
      return;
    case -1:
      selected = GetMenuStateVal(2) - 1;
      if (selected < 0) selected = 4;
      while (!Xion.record.bagCapacity[selected]) {
        selected--;
        if (selected < 0) selected = 0;
      }
      SetMenuStateVal(selected,2);
      LoadItemIcon(Xion.record.items,Xion.record.bagCapacity[selected],selected * 25);
      return;
    case -5:
    case -4:
      SetMenuStateVal(0,3);
      SetpSelectedItem(&Xion.record.items[GetMenuStateVal(2) * 25]);
      return;
    case 35:
      CallPopup(0x1f,0,0);
      return;
    }
    return;
  case 3:
    switch (key) {
    case -0x10:
      SetMenuStateVal(-1,2);
      return;
    case -2:
      selected = GetMenuStateVal(3);
      next = selected + 5;
      if (Xion.record.bagCapacity[GetMenuStateVal(2)] <= next) next = (selected + 30) % 5;
      SetMenuStateVal(next,3);
      SetpSelectedItem(&Xion.record.items[GetMenuStateVal(2) * 25 + GetMenuStateVal(3)]);
      return;
    case -1:
      selected = GetMenuStateVal(3);
      next = selected - 5;
      if (next < 0) {
        next = selected + 20;
        while (next >= Xion.record.bagCapacity[GetMenuStateVal(2)]) next -= 5;
      }
      SetMenuStateVal(next,3);
      SetpSelectedItem(&Xion.record.items[GetMenuStateVal(2) * 25 + GetMenuStateVal(3)]);
      return;
    case -4:
      next = GetMenuStateVal(3) + 1;
      if (Xion.record.bagCapacity[GetMenuStateVal(2)] <= next) next = 0;
      SetMenuStateVal(next,3);
      SetpSelectedItem(&Xion.record.items[GetMenuStateVal(2) * 25 + GetMenuStateVal(3)]);
      return;
    case -3:
      next = GetMenuStateVal(3) - 1;
      if (next < 0) next = Xion.record.bagCapacity[GetMenuStateVal(2)] - 1;
      SetMenuStateVal(next,3);
      SetpSelectedItem(&Xion.record.items[GetMenuStateVal(2) * 25 + GetMenuStateVal(3)]);
      return;
    case -5:
      if (!IsExistItem(pSelectedItem.items[0])) return;
      SetMenuStateVal(0,4);
      if (pSelectedItem.items[0]->kind < 32) {
        if (pSelectedItem.items[0]->grade > 5) SelectedItemFunc = 0x301;
        else SelectedItemFunc = 0x305;
      }
      else if (pSelectedItem.items[0]->kind == 32) {
        if (pSelectedItem.items[0]->flags & 0x20) SelectedItemFunc = 0x30a;
        else if (pSelectedItem.items[0]->grade > 7) SelectedItemFunc = 0x30a;
        else SelectedItemFunc = 0x30e;
        if (pSelectedItem.items[0]->flags & 4) SelectedItemFunc ^= 8;
      }
      else if (pSelectedItem.items[0]->kind == 33) {
        if (pSelectedItem.items[0]->flags & 0x20) SelectedItemFunc = 0x300;
        else if (pSelectedItem.items[0]->grade > 7) SelectedItemFunc = 0x300;
        else SelectedItemFunc = 0x304;
        if (pSelectedItem.items[0]->flags & 1) SelectedItemFunc |= 0x20;
        if (pSelectedItem.items[0]->flags & 2) SelectedItemFunc |= 0x10;
        if (pSelectedItem.items[0]->flags & 4) SelectedItemFunc |= 0x40;
        if (pSelectedItem.items[0]->flags & 0x40) SelectedItemFunc |= 0x80;
      }
      return;
    case 35:
      Xion.record.showDescription ^= 1;
      return;
    }
    return;
  case 4:
    count = getFunctionCount(SelectedItemFunc);
    switch (key) {
    case -2:
      next = GetMenuStateVal(4) + 2;
      if (next >= count) return;
      SetMenuStateVal(next,4);
      return;
    case -1:
      next = GetMenuStateVal(4) - 2;
      if (next < 0) return;
      SetMenuStateVal(next,4);
      return;
    case -4:
    case -3:
      SetMenuStateVal(GetMenuStateVal(4) ^ 1,4);
      return;
    case -5:
      getFunction(SelectedItemFunc,GetMenuStateVal(4));
      switch (getFunction(SelectedItemFunc,GetMenuStateVal(4))) {
      case 1:
        if (IsEquipedpItem(pSelectedItem.items[0]) == 1) UnsetEquip(pSelectedItem.items[0]);
        else SetEquip(pSelectedItem.items[0]);
        break;
      case 2:
        if (pSelectedItem.items[0]->costume == 1) {
          CallPopup(0x4b,0,0);
          return;
        }
        UseItem(pSelectedItem.items[0],pSelectedItem.items[0]->icon);
        break;
      case 3:
        if (CanSave()) {
          CallPopup(0x47,0,CanSave());
          return;
        }
        if (GetIdleSlotCount() == 0) {
          CallPopup(10,0,CanSave());
          return;
        }
        if (IsEquipedItem(GetMenuStateVal(2) * 25 + GetMenuStateVal(3))) {
          CallPopup(0x3c,0,0);
          return;
        }
        LoadItemCount = LoadFusionItem(0);
        if (LoadItemCount == 0) {
          CallPopup(0x3b,0,0);
          return;
        }
        CallPopup(0x7c,0,0);
        LoadTargetItemIcon(Xion.record.items,LoadItemCount > 15 ? 15 : LoadItemCount);
        LoadSelectedItemIcon(&pSelectedItem,1);
        pSelectedItem.items[1] = &Xion.record.items[TargetItemNumber[0]];
        break;
      case 4:
        CallPopup(0x7b,0,0);
        PopupState.values[1] = pSelectedItem.items[0]->number;
        break;
      case 5:
        switch (CanSave()) {
        case 1:
          FormalMessage2(ppStr.rows[491],0,2);
          return;
        case 2:
          FormalMessage2(ppStr.rows[492],0,2);
          return;
        case 3:
          FormalMessage2(ppStr.rows[493],0,2);
          return;
        }
        SetMenuStateVal(0x15,0);
        return;
      case 6:
        switch (CanSave()) {
        case 1:
          FormalMessage2(ppStr.rows[494],0,2);
          return;
        case 2:
          FormalMessage2(ppStr.rows[495],0,2);
          return;
        case 3:
          FormalMessage2(ppStr.rows[496],0,2);
          return;
        }
        SetMenuStateVal(0x16,0);
        return;
      case 7:
        switch (CanSave()) {
        case 1:
          FormalMessage2(ppStr.rows[494],0,2);
          return;
        case 2:
          FormalMessage2(ppStr.rows[495],0,2);
          return;
        case 3:
          FormalMessage2(ppStr.rows[496],0,2);
          return;
        }
        LoadItemCount = LoadPreFixResetItem(0);
        if (LoadItemCount == 0) {
          CallPopup(0x50,0,0);
          return;
        }
        LoadTargetItemIcon(Xion.record.items,LoadItemCount > 15 ? 15 : LoadItemCount);
        CallPopup(0x90,0,0);
        pSelectedItem.items[0] = &Xion.record.items[TargetItemNumber[0]];
        return;
      case 8:
        CallPopup(0x86,0,0);
        LoadOptionImage();
        return;
      case 9:
        if (pSelectedItem.items[0]->kind == 32 || pSelectedItem.items[0]->kind == 33)
          CallPopup(0x84,1,0);
        else if (IsEquipedpItem(pSelectedItem.items[0]))
          CallPopup(0x3f,0,0);
        else
          CallPopup(0x3e,0,0);
        break;
      case 10:
        break;
      default:
        return;
      }
      /* fall through */
    case -0x10:
      SetMenuStateVal(-1,3);
      return;
    }
    return;
  }
}
