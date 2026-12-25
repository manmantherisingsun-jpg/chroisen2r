#include "../include/item-state.h"
#include "../include/selected-items.h"
#include "../include/player.h"
extern int GetMenuStateDepth(void),GetMenuStateVal(int);
extern void SetMenuStateVal(int,int),SetpSelectedItem(Item *);
extern void CallPopup(int kind, int first, int second);
extern void LoadItemIcon(Item *,int,int);
extern int IsEquipedItem(int),IsExistItem(Item *);

/* KeySendPresnet -- select a bag/item and validate eligibility to send it. */
void KeySendPresnet(int key)

{
  int selected;
  int next;

  switch (GetMenuStateDepth()) {
  case 2:
    switch (key) {
    case -0x10:
      SetMenuStateVal(6,1);
      SetMenuStateVal(1,2);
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
    case 35:
      Xion.record.showDescription ^= 1;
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
      if (!pSelectedItem.items[0] || !IsExistItem(pSelectedItem.items[0])) return;
      if (Xion.record.items[GetMenuStateVal(2) * 25 + GetMenuStateVal(3)].level >= 251) {
        CallPopup(0x5f,0x25,0);
        return;
      }
      if (IsEquipedItem(GetMenuStateVal(2) * 25 + GetMenuStateVal(3)) == 1) {
        CallPopup(0x5c,0,0);
        return;
      }
      if ((Xion.record.items[GetMenuStateVal(2) * 25 + GetMenuStateVal(3)].flags & 0x20) &&
          Xion.record.items[GetMenuStateVal(2) * 25 + GetMenuStateVal(3)].kind >= 32) {
        CallPopup(0x5f,11,0);
        return;
      }
      if (Xion.record.items[GetMenuStateVal(2) * 25 + GetMenuStateVal(3)].kind < 32 &&
          Xion.record.items[GetMenuStateVal(2) * 25 + GetMenuStateVal(3)].grade > 5) {
        CallPopup(0x5f,11,0);
        return;
      }
      tPresentItemInputID = 1;
      return;
    }
    return;
  }
}
