#ifdef C2R_PORT
#include <stdlib.h>
#include <string.h>
#endif

/*
 * KeyPopup 0x27b08, 4632 bytes: key input for the open popup.
 *
 * Popups with their own key handler get the key passed on. Otherwise the
 * left/right keys toggle the yes/no answer, up/down scroll, the back key
 * closes, and the OK key (-5) carries out the popup's action; most actions
 * close the popup afterwards. A back key on a few confirm popups answers
 * them through the OK path (retail compiles the call as a jump back to the
 * top: tail recursion).
 */

#include "../include/effects.h"
#include "../include/entity.h"
#include "../include/event-state.h"
#include "../include/geometry.h"
#include "../include/graphics-state.h"
#include "../include/item-banks.h"
#include "../include/menu-globals.h"
#include "../include/menu-state.h"
#include "../include/options.h"
#include "../include/player.h"
#include "../include/popup.h"
#include "../include/selected-items.h"
#include "../include/text.h"

#include "../include/dungeon.h"

/* Local view of gNetData (include/network-data.h names only the transfer fields). */
struct NetworkData {
    unsigned char unk_0[20];
    int unk_14;
    int unk_18;
    int unk_1c;
    unsigned char unk_20[20];
    int unk_34[10];
    int prices[10];
    int times[10];
    int unk_ac;
    int unk_b0;
    unsigned char unk_b4[18];
    unsigned char unk_c6;
    unsigned char unk_c7;
    unsigned char unk_c8[2];
    char recipient[12];
    char unk_d6[22];
};
_Static_assert(sizeof(struct NetworkData) == 236, "network data extent");
_Static_assert(__builtin_offsetof(struct NetworkData, unk_34) == 0x34, "network mart prices");
_Static_assert(__builtin_offsetof(struct NetworkData, prices) == 0x5c, "network auction prices");
_Static_assert(__builtin_offsetof(struct NetworkData, unk_ac) == 0xac, "network cash item");
_Static_assert(__builtin_offsetof(struct NetworkData, recipient) == 0xca, "network recipient");

extern struct NetworkData gNetData;
extern unsigned char GameData[];
extern unsigned char NetData[];

extern int GetPopup(void);
extern void ClosePopup(void);
extern void CallPopup(int kind, int first, int second);
extern void CallPopupFirst(int, int, int);
extern int GetMenuStateVal(int);
extern int GetMenuStateVal2(int);
extern void SetMenuStateVal(int, int);
extern int GetGold(void);
extern void UseGold(int);
extern void AddGold(int);
extern int GetCellPrice(int);
extern int GetDungeonGold(int, int);
extern int GetMagicGiveGold(Item *, int);
extern int GetItemCount(int, int);
extern int GetIdleSlotCount(void);
extern int IsCountableItem(unsigned kind);
extern int getItemKind(int kind,unsigned number,int count);
extern int getItemKindFusoinup(int, int);
extern int GetItemLevel(int, int, int);
extern void TrashItem(Item *, int);
extern void TrashItemKind(unsigned kind, unsigned index, int count);
extern void UseItem(Item *, int);
extern void ItemAlign(void);
extern void GetTempSavedItem(void);
extern void SetItemToCoreItem(Item *, struct NetworkData *);
extern void SetfusionEnd(void);
extern void SetCompareXion(int);
extern void LoadItemIcon(Item *, int, int);
extern void LoadEquipIcon(void);
extern void LoadSkillIcon(int);
extern void DeleteData(int);
extern void LoadData(int);
extern int SaveData(int slot);
extern void SaveOption(void);
extern int GetMaxSaveDataSlot(void);
extern int GetIdelSaveData(unsigned char *, int);
extern void SetTag(unsigned char *, int, unsigned);
extern void SetNextState(int, int, int, int);
extern void UnSetDungeon(void);
extern void FreeMainUI(void);
extern void FreeTitleNameStr(void);
extern void LoadOptionImage(void);
extern void LoadTitle(void);
extern void InitEnemyTown(void);
extern void XionNotIn(void);
extern void MapMoveDugeon(int kind, int index);
extern void SetMapMovewithFade(int map, int a, int b, int c, int fade);
extern int SetAIState(int, int);
extern int CallEffectSet(int, int, int, int, int);
extern void SetAniDigit(int number, int x, int y, int kind, int flag);
extern void CheckTitleName(unsigned kind, unsigned variant, int amount);
extern void UpgradeJob(void);
extern void SubQuestDrop(int);
extern void CheckQuest(void);
extern int NetOK(int);
extern void NetRequest(int, int, int);
extern int getCashItemCode(int, char *, int);
extern void sendIBuyRequest(char *, int, int, int);
extern void UnityAds2View(void);
#ifndef C2R_PORT
extern int atoi(const char *);
extern void *memset(void *, int, unsigned int);
#endif

extern void KeyMainQuestPop(int);
extern void KeySubQuestPop(int);
extern void KeySubQuestCoplete(int);
extern void KeyPopupSelectCount(int);
extern void KeyNewSubQuestPopup(int);
extern void KeyFusion(int);
extern void KeyFusion2(int);
extern void KeyGraperSet(int);
extern void KeyShortCut(int);
extern void KeyUseBag(int);
extern void KeyQuestPrizeItem(int);
extern void KeyQuestPrizeSelectItem(int);
extern void KeyQuestPrizeAllItem(int);
extern void KeyQuestPrizeStatPotint(int);
extern void KeyQuestPrizeSkillPotint(int);
extern void KeyREBIRTH(int);
extern void KeyTitleNameDetail(int);
extern void KeyDungeonInPopup(int);
extern void KeyEnemyTownClear(int);
extern void KeySMSInput(int);
extern void KeySMSRequestion(int);
extern void KeySendItem(int);
extern void KeySendGold(int);
extern void KeySelectChangeJob(int);
extern void KeySelectChangeJobTemp(int);
extern void KeyChroItemBuy(int);
extern void KeyChroItemGet(int);
extern void KeyDungeonRecord(int);
extern void KeyDungeonInfo(int);
extern void KeyBossAlert(int);
extern void KeyMoveDungeon(int);
extern void KeyUpgradeItem(int);
extern void KeyUpgradeItem2(int);
extern void KeyPreFixReset(int);
extern void KeyCellAuctionSetGold(int);
extern void KeyExtreamModeCall1(int);
extern void KeyExtreamModeCall2(int);
extern void KeyExtreamSkillSelect1(int);
extern void KeyExtreamSkillSelect2(int);
extern void KeyAlzzaPopup(int);

void KeyPopup(int key)
{
    int count;
    int kind;
    int state;
    int effect;

    if (PopupReadyFrame[0] > PopupFrame.value)
        return;
#ifdef C2R_PORT
    extern int port_game_sell_key(int,int);
    if (port_game_sell_key(key,1)) return;
#endif

    switch (GetPopup()) {
    case 120:
        KeyMainQuestPop(key);
        return;
    case 121:
        KeySubQuestPop(key);
        return;
    case 122:
        KeySubQuestCoplete(key);
        return;
    case 130:
    case 131:
    case 132:
        KeyPopupSelectCount(key);
        return;
    case 133:
        KeyNewSubQuestPopup(key);
        return;
    case 124:
        KeyFusion(key);
        return;
    case 125:
        KeyFusion2(key);
        return;
    case 134:
        KeyGraperSet(key);
        return;
    case 123:
        KeyShortCut(key);
        return;
    case 155:
        KeyUseBag(key);
        return;
    case 159:
        KeyQuestPrizeItem(key);
        return;
    case 160:
    case 161:
        KeyQuestPrizeSelectItem(key);
        return;
    case 162:
    case 163:
        KeyQuestPrizeAllItem(key);
        return;
    case 164:
        KeyQuestPrizeStatPotint(key);
        return;
    case 165:
        KeyQuestPrizeSkillPotint(key);
        return;
    case 168:
        KeyREBIRTH(key);
        return;
    case 180:
        KeyTitleNameDetail(key);
        return;
    case 201:
        KeyDungeonInPopup(key);
        return;
    case 210:
        KeyEnemyTownClear(key);
        return;
    case 170:
        KeySMSInput(key);
        return;
    case 171:
        KeySMSRequestion(key);
        return;
    case 172:
        KeySendItem(key);
        return;
    case 173:
        KeySendGold(key);
        return;
    case 166:
        KeySelectChangeJob(key);
        return;
    case 169:
        KeySelectChangeJobTemp(key);
        return;
    case 220:
        KeyChroItemBuy(key);
        return;
    case 221:
        KeyChroItemGet(key);
        return;
    case 222:
        return;
    case 203:
        KeyDungeonRecord(key);
        return;
    case 204:
        KeyDungeonInfo(key);
        return;
    case 140:
        KeyBossAlert(key);
        return;
    case 141:
        KeyMoveDungeon(key);
        return;
    case 142:
        KeyUpgradeItem(key);
        return;
    case 143:
        KeyUpgradeItem2(key);
        return;
    case 144:
        KeyPreFixReset(key);
        return;
    case 145:
        KeyCellAuctionSetGold(key);
        return;
    case 230:
        KeyExtreamModeCall1(key);
        return;
    case 231:
        KeyExtreamModeCall2(key);
        return;
    case 232:
        KeyExtreamSkillSelect1(key);
        return;
    case 233:
        KeyExtreamSkillSelect2(key);
        return;
    case 241:
        KeyAlzzaPopup(key);
        return;
    }

    switch (key) {
    case -2:
        PopupScroll++;
        break;
    case -1:
        PopupScroll--;
        break;
    case -4:
    case -3:
        if (GetPopup() == 30 || GetPopup() == 29 || GetPopup() == 95 || GetPopup() == 240)
            return;
        PopupState.values[0] ^= 1;
        break;
    case -16:
        if (GetPopup() != 47 && GetPopup() != 48 && GetPopup() != 53 && GetPopup() != 41 && GetPopup() != 69
            && GetPopup() != 70) {
            ClosePopup();
            return;
        }
        /* Retail tests 69 and then 70, so only popup 41 reaches the answer. */
        if (GetPopup() == 41 || (GetPopup() == 69 && GetPopup() == 70)) {
            if (PopupState.values[0] == 0) {
                PopupState.values[0] = 1;
                return;
            }
            KeyPopup(-5);
        }
        break;
    case -5:
        switch (GetPopup()) {
        case 1:
            if (PopupState.values[0] == 0)
                DeleteData(GetMenuStateVal2(1));
            break;
        case 2:
            if (PopupState.values[0] == 0)
                SetMenuStateVal(3, 0);
            break;
        case 4:
            if (PopupState.values[0] == 0)
                SetCompareXion(1);
            else
                SetCompareXion(0);
            SetMenuStateVal(PopupState.values[1], 1);
            if (PopupState.values[1] == 1)
                LoadItemIcon(Xion.record.items, Xion.record.bagCapacity[GetMenuStateVal(2)], 0);
            else if (PopupState.values[1] == 2)
                LoadEquipIcon();
            else if (PopupState.values[1] == 3)
                LoadSkillIcon(0);
            break;
        case 6:
            if (PopupState.values[0] == 0) {
                count = PopupState.values[1];
                if (getItemKind(pSelectedItem.items[0]->kind, pSelectedItem.items[0]->number, count) == -1) {
                    ClosePopup();
                    CallPopup(10, 0, 0);
                    return;
                }
                if (IsCountableItem(pSelectedItem.items[0]->kind) == 1)
                    UseGold(pSelectedItem.items[0]->signedPrice * PopupState.values[1]);
                else
                    UseGold(pSelectedItem.items[0]->signedPrice);
                ClosePopup();
                CallPopup(9, 0, count);
                return;
            }
            break;
        case 11:
            if (PopupState.values[0] == 0) {
                count = PopupState.values[1];
                if (IsCountableItem(pSelectedItem.items[0]->kind) == 1)
                    AddGold(GetCellPrice(pSelectedItem.items[0]->signedPrice * PopupState.values[1]));
                else
                    AddGold(GetCellPrice(pSelectedItem.items[0]->signedPrice));
                ClosePopup();
                TrashItem(pSelectedItem.items[0], count);
                CallPopup(12, 0, count);
                return;
            }
            break;
        case 17:
            if (PopupState.values[0] == 0) {
                ClosePopup();
                if (GetIdleSlotCount() == 0) {
                    CallPopup(10, 0, 0);
                    return;
                }
                gNetData.unk_ac = 300;
                gNetData.unk_b0 = 500;
                getCashItemCode(gNetData.unk_ac, TEMPchar.text, 8);
                sendIBuyRequest(TEMPchar.text, gNetData.unk_ac, gNetData.unk_b0, 8);
                nEventVal = 42;
                nEventVal_D = 0;
                nEventFlag = 1;
                return;
            }
            nEventVal = 42;
            nEventVal_D = 1;
            nEventFlag = 1;
            break;
        case 18:
            if (PopupState.values[0] == 0) {
                nViewVal = 1;
                nViewFlag = 1;
                UnSetDungeon();
                FreeMainUI();
                FreeTitleNameStr();
                LoadOptionImage();
                LoadTitle();
                InitEnemyTown();
                SetNextState(6, 0, 5, 1);
                nAdViewVal_Common = 1;
            }
            break;
        case 31:
            if (PopupState.values[0] == 0) {
                ItemAlign();
                ClosePopup();
                CallPopup(32, 0, 0);
                GetTempSavedItem();
                return;
            }
            break;
        case 36:
            if (PopupState.values[0] == 0) {
                if (PrevStateTag == 9) {
                    if (GetMagicGiveGold(pSelectedItem.items[0], GetMenuStateVal(3)) > GetGold()) {
                        ClosePopup();
                        CallPopup(7, 0, 0);
                        return;
                    }
                    if (GetItemCount(33, pSelectedItem.items[4]->number) <= 0) {
                        ClosePopup();
                        CallPopup(21, 0, 0);
                        return;
                    }
                    SetMenuStateVal(3, 3);
                    SetMenuStateVal(0, 4);
                    break;
                }
                SetMenuStateVal(0, 3);
                break;
            }
            SetMenuStateVal(-1, 2);
            break;
        case 75:
            if (PopupState.values[0] == 0)
                UseItem(pSelectedItem.items[0], pSelectedItem.items[0]->icon);
            if (PopupState.values[1] == 0)
                SetMenuStateVal(-1, 3);
            break;
        case 41:
            if (PopupState.values[0] == 0) {
                if (GetGold() < GetDungeonGold(0, MyDungeon.index)) {
                    ClosePopup();
                    ClosePopup();
                    XionNotIn();
                    UnSetDungeon();
                    CallPopup(7, 0, 0);
                    return;
                }
                UseGold(GetDungeonGold(0, MyDungeon.index));
                ClosePopup();
                XionNotIn();
                MyDungeon.active = 0;
                SaveData(SelectedSaveSlot);
                MyDungeon.active = 1;
                MapMoveDugeon(255, 0);
                nViewVal = 3;
                nViewFlag = 1;
                nEventVal = 60;
                nEventVal_D = 1;
                nEventFlag = 1;
            } else {
                ClosePopup();
                XionNotIn();
                UnSetDungeon();
            }
            break;
        case 69:
            if (PopupState.values[0] != 0) {
                ClosePopup();
                XionNotIn();
                UnSetDungeon();
                break;
            }
            if (MyOption.record.userInfoCreated == 0) {
                ClosePopup();
                ClosePopup();
                XionNotIn();
                UnSetDungeon();
                CallPopup(97, 0, 0);
                return;
            }
            if (GetGold() < GetDungeonGold(1, MyDungeon.index)) {
                ClosePopup();
                ClosePopup();
                XionNotIn();
                UnSetDungeon();
                CallPopup(7, 0, 0);
                return;
            }
            MyDungeon.gold = GetDungeonGold(1, MyDungeon.index);
            gNetData.unk_1c = MyDungeon.gold;
            gNetData.unk_14 = MyDungeon.index;
            gNetData.unk_18 = 1;
            NetRequest(14, gNetData.unk_14, gNetData.unk_18);
            nViewVal = 3;
            nViewFlag = 1;
            nEventVal = 60;
            nEventVal_D = 2;
            nEventFlag = 1;
            return;
        case 70:
            if (PopupState.values[0] == 0) {
                if (Xion.record.rebirth == 0) {
                    ClosePopup();
                    CallPopup(71, 0, 0);
                    return;
                }
                if (MyOption.record.userInfoCreated == 0) {
                    ClosePopup();
                    ClosePopup();
                    XionNotIn();
                    UnSetDungeon();
                    CallPopup(97, 0, 0);
                    return;
                }
                if (GetGold() < GetDungeonGold(1, MyDungeon.index)) {
                    ClosePopup();
                    ClosePopup();
                    XionNotIn();
                    UnSetDungeon();
                    CallPopup(7, 0, 0);
                    return;
                }
                gNetData.unk_1c = MyDungeon.gold;
                MyDungeon.gold = GetDungeonGold(2, MyDungeon.index);
                gNetData.unk_14 = MyDungeon.index;
                gNetData.unk_18 = 2;
                NetRequest(14, gNetData.unk_14, gNetData.unk_18);
                nViewVal = 3;
                nViewFlag = 1;
                nEventVal = 60;
                nEventVal_D = 3;
                nEventFlag = 1;
                return;
            } else {
                ClosePopup();
                XionNotIn();
                UnSetDungeon();
            }
            break;
        case 43:
            if (PopupState.values[0] == 0) {
                if (GetIdleSlotCount() == 0) {
                    ClosePopup();
                    CallPopup(10, 0, 0);
                    return;
                }
                count = 1;
                if (pSelectedItem.items[0]->signedPrice > 8999)
                    count = pSelectedItem.items[0]->signedPrice / 9000;
                TrashItemKind(33, 179, count);
                getItemKind(MartItem.records[GetMenuStateVal(3) - GetMenuStateVal2(3) * 5].kind,
                            MartItem.records[GetMenuStateVal(3) - GetMenuStateVal2(3) * 5].number, 1);
                ClosePopup();
                CallPopup(9, 0, 0);
                return;
            }
            break;
        case 48:
            if (PopupState.values[0] == 0) {
                if (NetOK(1) != 1)
                    return;
                NetRequest(1, 0, 0);
            } else {
                ClosePopup();
                SetMenuStateVal(6, 0);
                return;
            }
            break;
        case 49:
            if (PopupState.values[0] == 0) {
                if (NetOK(2) != 1)
                    return;
                ClosePopup();
                NetRequest(2, 0, 0);
            } else {
                ClosePopup();
                CallPopup(171, 0, 0);
            }
            return;
        case 53:
            ClosePopup();
            PopupState.values[0] = 0;
            memset(gNetData.recipient, 0, 12);
            return;
        case 54:
            ClosePopup();
            PopupState.values[0] = 1;
            memset(gNetData.recipient, 0, 12);
            return;
        case 62:
            if (PopupState.values[0] == 0) {
                count = PopupState.values[1];
                ClosePopup();
                CallPopup(45, 0, 0);
                TrashItem(pSelectedItem.items[0], count);
                return;
            }
            break;
        case 65:
            if (PopupState.values[0] == 0) {
                SubQuestDrop(PopupState.values[1]);
                ClosePopup();
                CallPopup(66, 0, 0);
                CheckQuest();
                return;
            }
            break;
        case 76:
            if (PopupState.values[0] == 0) {
                ClosePopup();
                SetAIState(0, 0);
                SetMenuStateVal(2, 0);
                gEntity.entities[0].health = gEntity.entities[0].maximumHealth;
                Xion.record.mana = Xion.record.maxMana;
                CallEffectSet(81, gEntity.entities[0].x, gEntity.entities[0].y, 0, 1);
                SetAniDigit(gEntity.entities[0].health, gEntity.entities[0].x,
                            gEntity.entities[0].y - gEntity.entities[0].height, 0, 3);
                gEntity.entities[0].hitCooldown = 100;
                CheckTitleName(11, -1, 1);
                TrashItemKind(33, 191, 1);
                nEventVal = 21;
                nEventVal_D = 0;
                nEventFlag = 1;
            } else {
                ClosePopup();
            }
            break;
        case 77:
            if (PopupState.values[0] != 0) {
                ClosePopup();
                break;
            }
            ClosePopup();
            UnSetDungeon();
            LoadData(SelectedSaveSlot);
            SetNextState(2, 0, 5, 1);
            nEventVal = 22;
            nEventVal_D = 0;
            nEventFlag = 1;
            break;
        case 78:
            if (PopupState.values[0] == 0) {
                ClosePopup();
                LoadOptionImage();
                LoadTitle();
                SetNextState(6, 0, 5, 1);
                nEventVal = 23;
                nEventVal_D = 0;
                nEventFlag = 1;
            } else {
                ClosePopup();
            }
            break;
        case 79:
            if (PopupState.values[0] == 0) {
                if (m_Carrier >= 30 && m_Carrier <= 32 && GetIdleSlotCount() == 0) {
                    ClosePopup();
                    CallPopup(10, 0, 0);
                    return;
                }
                gNetData.unk_ac = 200;
                gNetData.unk_b0 = 501;
                getCashItemCode(gNetData.unk_ac, TEMPchar.text, 0);
                sendIBuyRequest(TEMPchar.text, gNetData.unk_ac, gNetData.unk_b0, 0);
            } else {
                nEventVal = 20;
                nEventVal_D = 1;
                nEventFlag = 1;
            }
            break;
        case 81:
            if (PopupState.values[0] != 0)
                break;
            if (MartItem.records[GetMenuStateVal(3)].kind == 50
                && MartItem.records[GetMenuStateVal(3)].signedPrice + GetGold() > 1999999999) {
                ClosePopup();
                CallPopup(95, 27, 0);
                return;
            }
            NetRequest(8, gNetData.unk_34[GetMenuStateVal(3)], 0);
            break;
        case 83:
            if (PopupState.values[0] != 0)
                break;
            if (GetGold() < atoi(gNetData.unk_d6) / 100) {
                ClosePopup();
                CallPopup(7, 0, 0);
                return;
            }
            SetItemToCoreItem(pSelectedItem.items[0], &gNetData);
            gNetData.prices[0] = atoi(gNetData.unk_d6);
            NetRequest(11, 0, 0);
            break;
        case 86:
            if (PopupState.values[0] != 0)
                break;
            ClosePopup();
            gNetData.unk_c7 = 0;
            NetRequest(23, GetMenuStateVal2(1), GetIdelSaveData(NetData, 4));
            break;
        case 88:
            if (PopupState.values[0] == 0) {
                ClosePopup();
                gNetData.unk_c6 = GetMenuStateVal2(1) + 1 - GetMaxSaveDataSlot();
                NetRequest(26, 0, GetIdelSaveData(GameData, GetMaxSaveDataSlot()));
            }
            break;
        case 89:
            if (PopupState.values[0] == 0) {
                ClosePopup();
                gNetData.unk_c6 = GetMenuStateVal2(1) + 1 - GetMaxSaveDataSlot();
                NetRequest(27, GetMenuStateVal2(1) - GetMaxSaveDataSlot(), 0);
            }
            break;
        case 90:
            if (PopupState.values[0] == 0) {
                ClosePopup();
                NetRequest(12, GetMenuStateVal(3), 0);
            }
            break;
        case 93:
            if (PopupState.values[0] != 0)
                break;
            ClosePopup();
            if (gNetData.prices[GetMenuStateVal(4)] > GetGold()) {
                CallPopup(7, 0, 0);
                return;
            }
            NetRequest(13, GetMenuStateVal(4), 0);
            break;
        case 96:
            if (PopupState.values[0] == 0) {
                NetRequest(4, 0, 0);
            }
            break;
        case 98:
            if (PopupState.values[0] == 0) {
                nAdColony2Flag = 1;
                nAdColony2RtVal = 0;
                UnityAds2View();
            }
            break;
        case 97:
            if (PopupState.values[0] == 0)
                NetRequest(4, 0, 0);
            /* fall through */
        case 137:
            if (PopupState.values[0] == 1) {
                SetMapMovewithFade(MyDungeon.returnMap, (MyDungeon.facing + 2) & 3, MyDungeon.returnX,
                                   MyDungeon.returnY, 5);
                UnSetDungeon();
            } else {
                MyDungeon.clearTimer = 99;
            }
            break;
        case 200:
            if (PopupState.values[0] == 0) {
                SetMapMovewithFade(MyDungeon.returnMap, (MyDungeon.facing + 2) & 3, MyDungeon.returnX,
                                   MyDungeon.returnY, 5);
                UnSetDungeon();
                nEventVal = 62;
                nEventVal_D = 0;
                nEventFlag = 1;
            } else {
                state = PopupState.values[1];
                ClosePopup();
                if (state == 0)
                    XionNotIn();
            }
            break;
        case 167:
            ClosePopup();
            effect = CallEffectSet(292, ScreenSize_Scoped.values[0] / 2, ScreenSize_Scoped.values[1] / 2 - 60, 1, 1);
            if (effect >= 0)
                EffSet.records[effect].frame = 0;
            UpgradeJob();
            break;
        case 135:
            state = PopupState.values[0];
            if (state == 0) {
                kind = getItemKindFusoinup(pSelectedItem.items[0]->grade, pSelectedItem.items[1]->grade);
                if (GetItemCount(33, kind) == 0) {
                    CallPopupFirst(136, 1, 0);
                    nEventVal = 30;
                    nEventVal_D = 1;
                    nEventFlag = 1;
                    return;
                }
                TrashItem(pSelectedItem.items[0], 1);
                TrashItem(pSelectedItem.items[1], 1);
                pSelectedItem.items[0] = &Xion.record.items[GetItemLevel(SelectItem.records[0].kind,
                                                                         SelectItem.records[0].level,
                                                                         SelectItem.records[0].grade)];
                SetfusionEnd();
                TrashItemKind(33, kind, 1);
                ClosePopup();
                PopupFrame.value = 19;
                nEventVal = 30;
                nEventVal_D = 0;
                nEventFlag = 1;
            } else {
                TrashItem(pSelectedItem.items[0], 1);
                TrashItem(pSelectedItem.items[1], 1);
                pSelectedItem.items[0] = &Xion.record.items[GetItemLevel(SelectItem.records[0].kind,
                                                                         SelectItem.records[0].level,
                                                                         SelectItem.records[0].grade - 1)];
                SetfusionEnd();
                ClosePopup();
                PopupFrame.value = 19;
                nEventVal = 31;
                nEventVal_D = 0;
                nEventFlag = 1;
            }
            return;
        case 136:
            if (PopupState.values[0] == 0) {
                if (GetItemCount(33, 223) > 0) {
                    TrashItem(pSelectedItem.items[0], 1);
                    TrashItem(pSelectedItem.items[1], 1);
                    TrashItemKind(33, 223, 1);
                    pSelectedItem.items[0] = &Xion.record.items[GetItemLevel(SelectItem.records[0].kind,
                                                                             SelectItem.records[0].level,
                                                                             SelectItem.records[0].grade)];
                    SetfusionEnd();
                    ClosePopup();
                    ClosePopup();
                    PopupFrame.value = 19;
                    return;
                }
                gNetData.unk_ac = 200;
                gNetData.unk_b0 = 502;
                getCashItemCode(gNetData.unk_ac, TEMPchar.text, 1);
                sendIBuyRequest(TEMPchar.text, gNetData.unk_ac, gNetData.unk_b0, 1);
                nEventVal = 32;
                nEventVal_D = 0;
                nEventFlag = 1;
            } else {
                nEventVal = 32;
                nEventVal_D = 1;
                nEventFlag = 1;
            }
            break;
        case 240:
            return;
        case 250:
            if (PopupState.values[1] == 1) {
                SetTag(&MyOption.record.grabberNoticeSeen, 0, 1);
                SaveOption();
            }
            break;
        case 47:
            ClosePopup();
            return;
        }
        ClosePopup();
        break;
    }
}
