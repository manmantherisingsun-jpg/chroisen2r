#include "../include/entity.h"
#include "../include/event.h"
#include "../include/graphics-globals.h"
#include "../include/item-banks.h"
#include "../include/item-globals.h"
#include "../include/menu.h"
#include "../include/menu-state.h"
#include "../include/player.h"

extern int GetMenuStateDepth(void), GetMenuStateVal(int);
extern void SetMenuStateVal(int, int), SetpSelectedItem(Item *), LoadItemIcon(Item *, int, int);
extern int getSelectedNpcMenu(int, int), getNPCMenuCount(int), LoadMartItem(int, int, int, int, int);
extern int LoadMakeRebirthSet(int, int), NetOK(int), GetItemCount(int, int), GetItemCountInExInven(int, int);
extern int getItemKind(int kind,unsigned number,int count);
extern int GetIdleSlotCount(void), GetHScreenSizeX(void), GetHScreenSizeY(void);
extern void CallPopup(int kind, int first, int second);
extern void EndNpcMenu(void), LoadNPCQuestList(int), LoadExInvenData(void);
extern void LoadHairStyle(void), RunInn(void), LoadEnemyTown(void);
extern void setDescript(int kind, unsigned char index, int x, int y, int width, int height,
                        int lineHeight, int a8, int a9, int a10, int *position);
extern void KeyQuest(int), KeyMart(int), KeyMagicGive(int), KeyETCMart(int), KeySell(int);
extern void KeyExInven(int), KeyAuction(int), KeyTeleport(int), KeyHairStyle(int), KeyHarbor(int);
extern void KeyEnemyTownItem(int), KeyDungeonDescript(int), KeyEnemyTownTeleport(int);
extern void KeyArenaMenu(int), KeyDungeonTelePort(int), KeyMakeRebirthSet(int, int);

/* KeyNpcMenu 0x7816c, 1240 bytes */
/* the NPC's service list (depth 1) and dispatch to the open service's key handler. */
void KeyNpcMenu(int key) {
    int selected, next, count;
    if (GetMenuStateDepth() <= 1) {
        switch (key) {
        case -5:
            if (GetMenuStateVal(1) == 6) {
                EndNpcMenu();
                return;
            }
            switch (getSelectedNpcMenu(gEntity.entities[Xion.record.npc].dialogue, GetMenuStateVal(1))) {
            case 1:
                LoadNPCQuestList(Xion.record.npc);
                if (gEntity.entities[Xion.record.npc].subQuestCount != 0)
                    SetMenuStateVal(0, 2);
                else
                    CallPopup(5, 0, 0);
                return;
            case 2:
                SetMenuStateVal(22, 0);
                return;
            case 3:
                selected = getSelectedNpcMenu(gEntity.entities[Xion.record.npc].dialogue, GetMenuStateVal(1));
                LoadItemCount = LoadMartItem(selected, 0, 0, gEntity.entities[Xion.record.npc].level,
                                             gEntity.entities[Xion.record.npc].level + 20);
                LoadItemIcon(MartItem.records, 25, 0);
                SetMenuStateVal(0, 2);
                return;
            case 23:
                if (GetItemCount(33, 224) > 0) {
                    CallPopup(95, 59, 0);
                    EndNpcMenu();
                    return;
                }
                break;
            case 24:
                EndNpcMenu();
                return;
            case 4:
                SetMenuStateVal(21, 0);
                return;
            case 5:
                LoadItemCount = LoadMartItem(getSelectedNpcMenu(gEntity.entities[Xion.record.npc].dialogue, GetMenuStateVal(1)), 0, 0, 0, 200);
                LoadItemIcon(MartItem.records, 25, 0);
                SetMenuStateVal(0, 2);
                SetpSelectedItem(MartItem.records);
                return;
            case 6:
                LoadItemIcon(Xion.record.items, 25, 0);
                SetMenuStateVal(0, 2);
                return;
            case 7:
                LoadExInvenData();
#ifdef C2R_PORT
                extern int port_game_storage_error(void);
                if (port_game_storage_error()) return;
#endif
                SetMenuStateVal(0, 2);
                return;
            case 8:
                if (NetOK(4)) {
                    SetMenuStateVal(0, 2);
                    nViewVal = 6;
                    nViewFlag = 1;
                }
                return;
            case 9:
            case 16:
                CallPopup(99, 0, 0);
                return;
            case 10:
                LoadHairStyle();
                SetMenuStateVal(0, 2);
                return;
            case 11:
            case 13:
            case 18:
            case 19:
            case 20:
                SetMenuStateVal(0, 2);
                return;
            case 12:
                RunInn();
                return;
            case 14:
                EndNpcMenu();
                LoadEnemyTown();
                return;
            case 15:
                LoadItemCount = LoadMartItem(getSelectedNpcMenu(gEntity.entities[Xion.record.npc].dialogue, GetMenuStateVal(1)), 0, 0, 0, 200);
                LoadItemIcon(MartItem.records, 25, 0);
                SetMenuStateVal(0, 2);
                return;
            case 17:
                SetMenuStateVal(0, 2);
                setDescript(1, 0, GetHScreenSizeX() + m_scale * -115, GetHScreenSizeY() + m_scale * -73,
                            m_scale * 220, m_scale * 144, m_scale * 15, 1, 9, 0, &MenuState.records[2].selection);
                return;
            case 21:
                LoadItemCount = LoadMakeRebirthSet(0, 0);
                LoadItemIcon(MartItem.records, 25, 0);
                SetMenuStateVal(0, 2);
                SetpSelectedItem(MartItem.records);
                return;
            case 22:
                LoadItemCount = LoadMakeRebirthSet(1, 0);
                LoadItemIcon(MartItem.records, 25, 0);
                SetMenuStateVal(0, 2);
                SetpSelectedItem(MartItem.records);
                return;
            default:
                return;
            }
            /* case 23 without a ticket in the bag: the ticket service continues here */
            if (GetItemCountInExInven(33, 224) > 0) {
                CallPopup(95, 60, 0);
            } else if (GetIdleSlotCount() == 0) {
                CallPopup(10, 0, 0);
            } else {
                getItemKind(33, 224, 1);
                CallPopup(95, 61, 0);
                Xion.record.graper[0] = 1;
                Xion.record.graper[1] = 1;
                Xion.record.graper[2] = 1;
            }
            EndNpcMenu();
            return;
        case -16:
            if (GetMenuStateVal(0) == 7) {
                DESet.record.npcMenu = 0;
                return;
            }
            EndNpcMenu();
            return;
        case -4:
        case -3:
            next = GetMenuStateVal(1) ^ 1;
            if (next >= getNPCMenuCount(gEntity.entities[Xion.record.npc].dialogue)) next--;
            SetMenuStateVal(next, 1);
            return;
        case -2:
            next = GetMenuStateVal(1) + 2;
            count = getNPCMenuCount(gEntity.entities[Xion.record.npc].dialogue);
            if ((next + ((next & 1) ^ 1)) / 2 >= (count + ((next & 1) ^ 1)) / 2) next &= 1;
            if (GetMenuStateVal(1) >= count)
                next = 1;
            else if (next > count)
                next = count;
            SetMenuStateVal(next, 1);
            return;
        case -1:
            selected = GetMenuStateVal(1);
            count = getNPCMenuCount(gEntity.entities[Xion.record.npc].dialogue);
            if (GetMenuStateVal(1) >= count) {
                next = 1;
            } else {
                next = selected - 2;
                if (next < 0) {
                    next += 10;
                    while (next >= count) next -= 2;
                }
            }
            SetMenuStateVal(next, 1);
            return;
        }
    } else {
        switch (getSelectedNpcMenu(gEntity.entities[Xion.record.npc].dialogue, GetMenuStateVal(1))) {
        case 1:
            KeyQuest(key);
            return;
        case 3:
            KeyMart(key);
            return;
        case 4:
            KeyMagicGive(key);
            return;
        case 5:
            KeyETCMart(key);
            return;
        case 6:
            KeySell(key);
            return;
        case 7:
            KeyExInven(key);
            return;
        case 8:
            KeyAuction(key);
            return;
        case 11:
            KeyTeleport(key);
            return;
        case 10:
            KeyHairStyle(key);
            return;
        case 13:
            KeyHarbor(key);
            return;
        case 15:
            KeyEnemyTownItem(key);
            return;
        case 17:
            KeyDungeonDescript(key);
            return;
        case 18:
            KeyEnemyTownTeleport(key);
            return;
        case 20:
            KeyArenaMenu(key);
            return;
        case 19:
            KeyDungeonTelePort(key);
            return;
        case 21:
            KeyMakeRebirthSet(key, 0);
            return;
        case 22:
            KeyMakeRebirthSet(key, 1);
            return;
        }
    }
}
