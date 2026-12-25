#ifdef C2R_PORT
#include <stdlib.h>
#include <string.h>
#endif

/*  - case 13's and case 29's follow-up requests are written `kind - 4` / `kind - 1` (open
 *    question: at tree level the value is not a constant, so it is not propagated into the
 *    shared sendNetRequest phi);
 *  - case 15 checks the rank id through the typed record (dungeon.entries[i].id) and spells
 *    its time offset after the 12-byte id (`idOff + 12`);
 *  - the rank loops' id offsets are `unsigned`.
 *  Together these put case 15's id offset in retail's spill slot (sp+12).
 * The last test is always true where it is reached; it gives the result-0 edge no call/early-return prediction,
 * so it is predicted above 50% and ce3 hoists `movs r0,#52` above the test as retail does.
 * VRP/DOM fold the test before RTL (provably redundant test).
 * The two shared-tail labels (popup_52_100, sendNetRequest) remain.
 */
#include "../include/item.h"
#include "../include/item-banks.h"
#include "../include/item-globals.h"
#include "../include/selected-items.h"
#include "../include/menu-state.h"
#include "../include/options.h"
#include "../include/popup.h"
#include "../include/player.h"
#include "../include/network-globals.h"

/* NetForword phases: 0 request sent, 1 reply received, 2 connection failed. */
#define NET_SENT 0
#define NET_REPLY 1
#define NET_FAILED 2

#define MART_ITEMS 10
#define RANKS 10
#define RANK_TIME_BASE 719999   /* times are stored as 719999 - seconds */
#define AUCTION_LIFETIME 604800 /* one week in seconds */

/* Reply layouts (offsets from the start of the received packet). Invented names. */
/* Field names from NetHeaderCheck (exact): "KP", size, game id, kind, status. */
typedef struct NetHeader {
    char magic[2];
    unsigned char size[2]; /* little-endian packet size */
    unsigned char gameId;
    unsigned char unk_5;
    unsigned char kind;
    unsigned char status;
    int result;
} NetHeader;

typedef struct NetOffer { /* 24 bytes */
    int price;
    unsigned char core[20];
} NetOffer;

typedef struct NetAuctionOffer { /* 32 bytes */
    int price;
    unsigned char core[20];
    int unk_18;
    int time;
} NetAuctionOffer;

typedef struct NetRankEntry { /* 16 bytes */
    unsigned char id[12];
    int time;
} NetRankEntry;

typedef union NetPacket {
    NetHeader header;
    struct {
        NetHeader header;
        unsigned char id[12];
    } login;
    struct {
        NetHeader header;
        int value;
        unsigned char notice[4];
    } chro;
    struct {
        NetHeader header;
        int page;
        NetOffer offers[MART_ITEMS];
    } mart;
    struct {
        NetHeader header;
        int count;
        NetAuctionOffer offers[MART_ITEMS];
    } auction;
    struct {
        NetHeader header;
        int value;
        int unk_10;
        int time;
        NetRankEntry entries[RANKS];
    } dungeon;
    struct {
        NetHeader header;
        NetRankEntry entries[RANKS];
    } ranking;
} NetPacket;

typedef struct NetBuffer {
    NetPacket *packet;
    void *allocation;
    int size;
} NetBuffer;

typedef struct UploadFile {
    unsigned char *data;
    void *allocation;
    int size;
} UploadFile;

/* gNetData (236 bytes); NetRequest's RequestData models 184..200. */
typedef struct NetState {
    unsigned char unk_0[52];
    int prices[MART_ITEMS];
    int unk_5c[MART_ITEMS];
    int unk_84[MART_ITEMS];
    int unk_ac;
    int kind;
    int amount;
    UploadFile file;
    unsigned short count;
    unsigned char selection;
    unsigned char loaded;
    unsigned char pages;
    unsigned char unk_c9[13];
    char text[17];
    unsigned char unk_e7;
    unsigned char unk_e8;
    unsigned char unk_e9;
    unsigned char unk_ea[2];
} NetState;

#ifndef C2R_PORT
_Static_assert(sizeof(NetState) == 236, "gNetData allocation");
#endif

typedef struct DungeonRankingData {
    int times[RANKS];
    int time;
    unsigned char names[RANKS][13];
    unsigned char unk_b2[2];
    int value;
} DungeonRankingData;

#include "../include/dungeon.h"
#include "../include/menu-globals.h"

extern NetBuffer receivepacket, sendpacket;
extern NetState gNetData;
extern DungeonRankingData DungeonRanking;
extern unsigned char NetProcessing;
extern unsigned char NetData[64];
extern unsigned NetRequestParam[2];
extern int RsvPacketSize;
extern int RankingKind;
extern int m_Carrier;
extern unsigned char CantDoubleKey;

#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned);
extern void *memset(void *, int, unsigned);
extern int atoi(const char *);
#endif
extern long long MC_knlCurrentTime(void);
extern void Free(void *);
extern void closeSocket(void);
extern void CallPopup(int kind, int first, int second);
extern void CallPopupFirst(int, int, int);
extern void ClosePopup(void);
extern void SaveOption(void);
extern int SaveData(int slot);
extern int GetMenuStateVal(int);
extern int GetMenuStateDepth(void);
extern void SetMenuStateVal(int, int);
extern void NetRequest(int, int, int);
extern int CheckNetID(const unsigned char *);
extern int CheckDungeonTime(int, int);
extern int SetValENCODE(int *, int);
extern int GetValDECODE(int, int);
extern int getItemKind(int kind,unsigned number,int count);
extern void KeyProc(int, int, int);
extern void GetNetNotice(void *, int);
extern int GetIdleSlotCount(void);
extern int GetIdleSlotNum(void);
extern void TrashItem(Item *, int);
extern int GetItemLevel(int, int, int);
extern void XionAlive(void);
extern void XionNotIn(void);
extern void SetfusionEnd(void);
extern void AdViewFreeFlag(int, int);
extern void UseGold(int);
extern void SetpSelectedItem(Item *);
extern int NetCoreItemCheck(const unsigned char *);
extern void SetCoreItemToItem(const unsigned char *, Item *);
extern void SetItemDataP(Item *, int);
extern void LoadItemIcon(Item *, int, int);
extern void GetItem(Item *);
extern void SetItCount(Item *, int);
extern int GetDungeonGold(int, int);
extern void UnSetDungeon(void);
extern void MapMoveDugeon(int kind, int index);
extern void MakeSaveData(int, int);
extern void setNetData(int, const unsigned char *);
extern int setSaveDataindex(int);

/* Byte-offset reads of the reply buffer. */
#define PKT ((unsigned char *)receivepacket.packet)
#define PKT_INT(off) (*(int *)(PKT + (off)))

/* NetForword 0x6b268, 4940 bytes: handle one network request's reply (or failure) by request kind. */
void NetForword(int kind, int phase, int error)
{
    int i;
    int count;
    int now;
    int value;

    if (phase == NET_REPLY || phase == NET_FAILED)
        NetProcessing = 0;

    switch (kind) {
    case 1:
        if (phase == NET_SENT)
            return;
        if (phase == NET_REPLY) {
            switch (receivepacket.packet->header.result) {
            case 0:
                CallPopup(46, 0, 0);
                break;
            case 1:
            case 9:
                memcpy(MyOption.record.userId, chUserID, 12);
                CallPopup(47, 0, 0);
                MyOption.record.termsAccepted = 1;
                SaveOption();
                break;
            case 2:
                tOverrapedID = 1;
                break;
            case 3:
                tBanedDI = 1;
                break;
            }
        } else if (phase == NET_FAILED) {
            CallPopup(46, 0, error);
            MyOption.record.termsAccepted = 2;
        }
        break;
    case 2:
        if (phase == NET_SENT)
            return;
        if (phase == NET_REPLY) {
            CallPopup(50, 0, 0);
            MyOption.record.smsEventAnswered = 1;
            SaveOption();
        } else if (phase == NET_FAILED) {
            CallPopup(51, 0, error);
            MyOption.record.smsEventAnswered = 2;
        }
        break;
    case 3:
        if (phase == NET_SENT)
            return;
        if (phase == NET_REPLY) {
            if (gNetData.kind == 500) {
                getItemKind(33, 188, 4);
                CallPopup(95, 28, 0);
            } else if (gNetData.kind == 501) {
                getItemKind(33, 191, 4);
                XionAlive();
            } else if (gNetData.kind == 502) {
                TrashItem(pSelectedItem.items[0], 1);
                TrashItem(pSelectedItem.items[1], 1);
                value = GetItemLevel(SelectItem.records[0].kind, SelectItem.records[0].level, SelectItem.records[0].grade);
                getItemKind(33, 223, 4);
                pSelectedItem.items[0] = &Xion.record.items[value];
                SetfusionEnd();
                ClosePopup();
                PopupFrame.value = 19;
            } else if (gNetData.kind == 11) {
                nAdViewKind = 0;
                MyOption.record.adViewEnabled = 0;
                SaveOption();
                AdViewFreeFlag(0, 0);
            } else {
                CallPopup(221, 0, 0);
            }
        } else if (phase == NET_FAILED) {
            CallPopupFirst(52, 0, error);
        }
        break;
    case 4:
        if (phase == NET_SENT)
            return;
        if (phase == NET_REPLY) {
            if (receivepacket.packet->header.result == 1) {
                MyCHROKey = SetValENCODE(&MyCHRO, receivepacket.packet->chro.value);
                if ((unsigned)receivepacket.packet->chro.value > 99999 && GetMenuStateVal(0) == 20) {
                    CantDoubleKey = 0;
                    KeyProc(2, -16, 0);
                    CantDoubleKey = 0;
                    KeyProc(2, -16, 0);
                    CallPopupFirst(52, 0, 17);
                    break;
                }
                if (GetMenuStateVal(0) == 20) {
                    MyCHROKey = SetValENCODE(&MyCHRO, receivepacket.packet->chro.value);
                } else if (GetMenuStateVal(0) == 9) {
                    SetMenuStateVal(6, 1);
                    MyCHROKey = SetValENCODE(&MyCHRO, receivepacket.packet->chro.value);
                    GetNetNotice(receivepacket.packet->chro.notice, RsvPacketSize - 16);
                } else {
                    CallPopup(95, 29, 0);
                }
                if (MyOption.record.firstConnectionGiftDone == 0 && GetIdleSlotCount() > 0 && GetValDECODE(MyCHRO, MyCHROKey) == 0
                    && m_Carrier == 31) {
                    getItemKind(33, 191, 3);
                    MyOption.record.firstConnectionGiftDone = 1;
                    SaveOption();
                    CallPopup(95, 44, 0);
                    return;
                }
                if (MyOption.record.userInfoCreated == 0) {
                    MyOption.record.userInfoCreated = 1;
                    SaveOption();
                }
            } else {
                if (GetMenuStateVal(0) == 20) {
                    CantDoubleKey = 0;
                    KeyProc(2, -16, 0);
                    CantDoubleKey = 0;
                    KeyProc(2, -16, 0);
                } else if (GetMenuStateVal(0) == 9) {
                    SetMenuStateVal(2, 2);
                }
                if (receivepacket.packet->header.result == 0)
                    CallPopupFirst(52, 0, 100);
                else
                    CallPopupFirst(52, 0, 16);
            }
        } else if (phase == NET_FAILED) {
            if (GetMenuStateVal(0) == 20) {
                CantDoubleKey = 0;
                KeyProc(2, -16, 0);
                CantDoubleKey = 0;
                KeyProc(2, -16, 0);
                CallPopupFirst(52, 0, error);
            } else if (GetMenuStateVal(0) == 9) {
                SetMenuStateVal(2, 2);
                CallPopupFirst(52, 0, error);
            }
        }
        break;
    case 5:
        if (phase == NET_SENT)
            return;
        if (phase == NET_REPLY) {
            switch (receivepacket.packet->header.result) {
            case 1:
                TrashItem(pSelectedItem.items[0], 1);
                SetpSelectedItem(&Xion.record.items[GetMenuStateVal(2) * 25 + GetMenuStateVal(3)]);
                ClosePopup();
                CallPopup(53, 0, 0);
                SaveData(SelectedSaveSlot);
                break;
            case 2:
                ClosePopup();
                CallPopupFirst(95, 22, 0);
                break;
            case 0:
                ClosePopup();
                CallPopupFirst(52, 0, 0);
                break;
            default:
                ClosePopup();
                CallPopupFirst(52, 0, 18);
                break;
            }
        } else if (phase == NET_FAILED) {
            ClosePopup();
            CallPopupFirst(52, 0, error);
        }
        break;
    case 6:
        if (phase == NET_SENT)
            return;
        if (phase == NET_REPLY) {
            switch (receivepacket.packet->header.result) {
            case 1:
                ClosePopup();
                UseGold(atoi(gNetData.text));
                SaveData(SelectedSaveSlot);
                CallPopup(54, 0, 0);
                break;
            case 2:
                ClosePopup();
                CallPopupFirst(95, 22, 0);
                break;
            case 0:
                ClosePopup();
                CallPopupFirst(52, 0, 0);
                break;
            default:
                ClosePopup();
                CallPopupFirst(52, 0, 18);
                break;
            }
        } else if (phase == NET_FAILED) {
            CallPopupFirst(52, 0, error);
        }
        break;
    case 7:
        if (phase == NET_SENT)
            return;
        if (phase == NET_REPLY) {
            count = receivepacket.packet->header.result - gNetData.unk_e7 * 10;
            if (count > MART_ITEMS)
                count = MART_ITEMS;
            LoadItemCount = count;
            if (count == 0) {
                CallPopup(82, 0, 0);
                break;
            }
            if (receivepacket.packet->header.size[0] + (receivepacket.packet->header.size[1] << 8)
                != count * (int)sizeof(NetOffer) + 16) {
                CallPopupFirst(52, 0, 19);
                break;
            }
            for (i = 0; i < LoadItemCount; i++) {
                if (!NetCoreItemCheck((unsigned char *)receivepacket.packet + (i * (int)sizeof(NetOffer) + 20))) {
                    CallPopupFirst(52, 0, 21);
                    goto finishRequest;
                }
            }
            SetMenuStateVal(0, 3);
            gNetData.unk_e8 = receivepacket.packet->mart.page;
            memset(&MartItem, 0, sizeof(MartItem));
            for (i = 0; i < LoadItemCount; i++) {
                gNetData.prices[i] = receivepacket.packet->mart.offers[i].price;
                SetCoreItemToItem((unsigned char *)receivepacket.packet + (i * (int)sizeof(NetOffer) + 20), &MartItem.records[i]);
            }
            SetItemDataP(MartItem.records, LoadItemCount);
            LoadItemIcon(MartItem.records, LoadItemCount, 0);
            pSelectedItem.items[0] = MartItem.records;
        } else if (phase == NET_FAILED) {
            CallPopupFirst(52, 0, error);
        }
        break;
    case 8:
        if (phase == NET_SENT)
            return;
        if (phase == NET_REPLY) {
            count = receivepacket.packet->header.result;
            if (count > MART_ITEMS)
                count = MART_ITEMS;
            LoadItemCount = count;
            if (receivepacket.packet->header.size[0] + (receivepacket.packet->header.size[1] << 8)
                != count * (int)sizeof(NetOffer) + 16) {
                CallPopupFirst(52, 0, 19);
                SetMenuStateVal(2, 2);
                break;
            }
            CallPopup(95, 8, 0);
            GetItem(pSelectedItem.items[0]);
            SaveData(SelectedSaveSlot);
            if (LoadItemCount == 0 || (LoadItemCount == 1 && receivepacket.packet->mart.offers[0].core[0] == 0)) {
                SetMenuStateVal(2, 2);
                break;
            }
            gNetData.unk_e7 = 0;
            gNetData.unk_e8 = receivepacket.packet->mart.page;
            memset(&MartItem, 0, sizeof(MartItem));
            for (i = 0; i < LoadItemCount; i++) {
                gNetData.prices[i] = receivepacket.packet->mart.offers[i].price;
                SetCoreItemToItem((unsigned char *)receivepacket.packet + (i * (int)sizeof(NetOffer) + 20), &MartItem.records[i]);
            }
            SetItemDataP(MartItem.records, LoadItemCount);
            LoadItemIcon(MartItem.records, LoadItemCount, 0);
            pSelectedItem.items[0] = MartItem.records;
            SetMenuStateVal(0, 3);
        } else if (phase == NET_FAILED) {
            CallPopupFirst(52, 0, error);
        }
        break;
    case 9:
        if (phase == NET_SENT)
            return;
        if (phase == NET_REPLY) {
            SetMenuStateVal(0, 4);
            count = receivepacket.packet->auction.count;
            LoadItemCount = count;
            if (count == 0) {
                SetMenuStateVal(-1, 2);
                CallPopup(82, 0, 0);
                return;
            }
            if (receivepacket.packet->header.size[0] + (receivepacket.packet->header.size[1] << 8)
                != count * (int)sizeof(NetAuctionOffer) + 16) {
                SetMenuStateVal(-1, 2);
                CallPopup(52, 0, 19);
                return;
            }
            now = MC_knlCurrentTime() / 1000;
            for (i = 0; i < LoadItemCount; i++) {
                if (!NetCoreItemCheck((unsigned char *)receivepacket.packet + (i * (int)sizeof(NetAuctionOffer) + 20))) {
                    SetMenuStateVal(-1, 3);
                    CallPopup(52, 0, 21);
                    return;
                }
                if ((unsigned)(now - receivepacket.packet->auction.offers[i].time) > AUCTION_LIFETIME) {
                    SetMenuStateVal(-1, 3);
                    CallPopup(52, 0, 22);
                    return;
                }
            }
            gNetData.unk_e8 = (receivepacket.packet->header.result + 9) / 10;
            {
                int off = 16;

                for (i = 0; i < LoadItemCount; i++) {
                    unsigned char *packet = (unsigned char *)receivepacket.packet;

                    gNetData.prices[i] = *(int *)(packet + off);
                    SetCoreItemToItem(packet + off + 4, &MartItem.records[i]);
                    packet = (unsigned char *)receivepacket.packet;
                    gNetData.unk_5c[i] = *(int *)(packet + off + 24);
                    gNetData.unk_84[i] = *(int *)(packet + off + 28);
                    off += 32;
                }
            }
            SetItemDataP(MartItem.records, LoadItemCount);
            LoadItemIcon(MartItem.records, LoadItemCount, 0);
            pSelectedItem.items[0] = MartItem.records;
        } else if (phase == NET_FAILED) {
            CallPopupFirst(52, 0, error);
        }
        break;
    case 10:
        if (phase == NET_SENT)
            return;
        if (phase == NET_REPLY) {
            if (receivepacket.packet->header.result == 0) {
                CallPopup(95, 43, 0);
                return;
            }
            count = receivepacket.packet->auction.count;
            LoadItemCount = count;
            gNetData.unk_e8 = (receivepacket.packet->header.result + 9) / 10;
            if (count == 0) {
                CallPopup(82, 0, 0);
                return;
            }
            if (receivepacket.packet->header.size[0] + (receivepacket.packet->header.size[1] << 8)
                != count * (int)sizeof(NetAuctionOffer) + 16) {
                CallPopup(52, 0, 19);
                return;
            }
            MC_knlCurrentTime();
            for (i = 0; i < LoadItemCount; i++) {
                if (!NetCoreItemCheck((unsigned char *)receivepacket.packet + (i * (int)sizeof(NetAuctionOffer) + 20))) {
                    CallPopupFirst(52, 0, 21);
                    goto finishRequest;
                }
            }
            {
                int off = 16;

                for (i = 0; i < LoadItemCount; i++) {
                    unsigned char *packet = (unsigned char *)receivepacket.packet;

                    gNetData.prices[i] = *(int *)(packet + off);
                    SetCoreItemToItem(packet + off + 4, &MartItem.records[i]);
                    packet = (unsigned char *)receivepacket.packet;
                    gNetData.unk_5c[i] = *(int *)(packet + off + 24);
                    gNetData.unk_84[i] = *(int *)(packet + off + 28);
                    off += 32;
                }
            }
            SetItemDataP(MartItem.records, LoadItemCount);
            LoadItemIcon(MartItem.records, LoadItemCount, 0);
            pSelectedItem.items[0] = MartItem.records;
            SetMenuStateVal(0, 3);
            if (NetRequestParam[0] == 1)
                CallPopup(95, 26, 0);
        } else if (phase == NET_FAILED) {
            CallPopupFirst(52, 0, error);
        }
        break;
    case 11:
        if (phase == NET_SENT)
            return;
        if (phase == NET_REPLY) {
            if (receivepacket.packet->header.result == 1) {
                UseGold(gNetData.unk_5c[0] / 100);
                TrashItem(pSelectedItem.items[0], 1);
                SaveData(SelectedSaveSlot);
                CallPopup(84, 0, 0);
            } else if (receivepacket.packet->header.result == 0) {
                CallPopup(52, 0, 100);
            } else {
                CallPopup(52, 0, 16);
            }
        } else if (phase == NET_FAILED) {
            CallPopupFirst(52, 0, error);
        }
        break;
    case 12:
        if (phase == NET_SENT)
            return;
        if (phase == NET_REPLY) {
            if (receivepacket.packet->header.result == 1) {
                if (MartItem.records[GetMenuStateVal(3)].kind < 32)
                    memcpy(&Xion.record.items[GetIdleSlotNum()], &MartItem.records[GetMenuStateVal(3)], sizeof(Item));
                else
                    getItemKind(MartItem.records[GetMenuStateVal(3)].kind, MartItem.records[GetMenuStateVal(3)].number, 1);
                SaveData(SelectedSaveSlot);
                if (LoadItemCount == 1) {
                    CallPopup(95, 26, 0);
                    SetMenuStateVal(-1, GetMenuStateDepth() - 1);
                    break;
                }
                NetRequest(10, 1, 0);
                return;
            }
            if (receivepacket.packet->header.result == 0)
                CallPopup(52, 0, 100);
            else
                CallPopup(52, 0, 16);
            SetMenuStateVal(-1, GetMenuStateDepth() - 1);
            return;
        } else if (phase == NET_FAILED) {
            CallPopupFirst(52, 0, error);
        }
        break;
    case 13:
        if (phase == NET_SENT)
            return;
        if (phase == NET_REPLY) {
            if (receivepacket.packet->header.result == 2) {
                CallPopup(95, 2, 0);
                return;
            }
            if (receivepacket.packet->header.result == 0) {
                CallPopup(95, 3, 0);
                return;
            }
            if (receivepacket.packet->header.result != 1) {
                CallPopupFirst(52, 0, 16);
                return;
            }
            value = GetIdleSlotNum();
            memcpy(&Xion.record.items[value], &MartItem.records[GetMenuStateVal(4)], sizeof(Item));
            SetItCount(&Xion.record.items[value], 1);
            SaveData(SelectedSaveSlot);
            UseGold(gNetData.unk_5c[GetMenuStateVal(4)]);
            SaveData(SelectedSaveSlot);
            CallPopup(95, 23, 0);
            if (LoadItemCount == 1) {
                if (gNetData.unk_e7 != 0)
                    gNetData.unk_e7--;
                else
                    SetMenuStateVal(-1, GetMenuStateDepth() - 1);
            }
            value = kind - 4;
        sendNetRequest:
            NetRequest(value, 0, 0);
            return;
        } else if (phase == NET_FAILED) {
            CallPopupFirst(52, 0, error);
        }
        break;
    case 14:
        if (phase == NET_SENT)
            return;
        if (phase == NET_REPLY) {
            if (receivepacket.packet->header.result == 1) {
                ClosePopup();
                ClosePopup();
                if (!CheckDungeonTime(receivepacket.packet->dungeon.time, 0)) {
                    CallPopupFirst(52, 0, 24);
                    XionNotIn();
                    UnSetDungeon();
                    break;
                }
                UseGold(GetDungeonGold(NetRequestParam[1], MyDungeon.index));
                XionNotIn();
                MyDungeon.active = 0;
                SaveData(SelectedSaveSlot);
                MyDungeon.active = 1;
                MapMoveDugeon(255, NetRequestParam[1]);
                MyDungeon.value = receivepacket.packet->dungeon.value;
                MyDungeon.unk_48 = receivepacket.packet->dungeon.unk_10;
                MyDungeon.time = RANK_TIME_BASE - receivepacket.packet->dungeon.time;
            } else {
                ClosePopup();
                ClosePopup();
                if (receivepacket.packet->header.result == 0)
                    CallPopupFirst(52, 0, 100);
                else
                    CallPopupFirst(52, 0, 16);
                XionNotIn();
                UnSetDungeon();
            }
        } else if (phase == NET_FAILED) {
            ClosePopup();
            ClosePopup();
            CallPopupFirst(52, 0, error);
            XionNotIn();
            UnSetDungeon();
        }
        break;
    popup_52_100:
        CallPopupFirst(52, 0, 100);
        return;
    case 15:
        if (phase == NET_SENT)
            return;
        if (phase == NET_REPLY) {
            if (receivepacket.packet->header.result == 1) {
                if (!CheckDungeonTime(receivepacket.packet->dungeon.time, 0)) {
                    CallPopupFirst(137, 0, 23);
                    break;
                }
                MyDungeon.value = receivepacket.packet->dungeon.value;
                DungeonRanking.value = receivepacket.packet->dungeon.unk_10;
                DungeonRanking.time = RANK_TIME_BASE - receivepacket.packet->dungeon.time;
                for (i = 0; i < RANKS; i++) {
                    unsigned idOff = i * 16 + 24;
                    unsigned short timeOff = idOff + 12;

                    if (!CheckNetID(receivepacket.packet->dungeon.entries[i].id)) {
                        CallPopupFirst(137, 0, 23);
                        break;
                    }
                    if (!CheckDungeonTime(PKT_INT(timeOff), 0)) {
                        CallPopupFirst(137, 0, 24);
                        break;
                    }
                    memset(DungeonRanking.names[i], 0, 13);
                    memcpy(DungeonRanking.names[i], PKT + idOff, 12);
                    DungeonRanking.times[i] = RANK_TIME_BASE - PKT_INT(timeOff);
                }
                CallPopup(203, 0, 0);
                return;
            }
            if (receivepacket.packet->header.result == 0)
                CallPopupFirst(137, 0, 100);
            else
                CallPopupFirst(137, 0, 16);
            return;
        } else if (phase == NET_FAILED) {
            CallPopupFirst(137, 0, error);
        }
        break;
    case 16:
        if (phase == NET_SENT)
            return;
        if (phase == NET_REPLY) {
            if (receivepacket.packet->header.result == 1) {
                if (!CheckDungeonTime(receivepacket.packet->dungeon.time, 0)) {
                    if (NetRequestParam[0] == 1)
                        CallPopupFirst(137, 0, 23);
                    else
                        CallPopupFirst(52, 0, 23);
                    break;
                }
                MyDungeon.value = receivepacket.packet->dungeon.value;
                DungeonRanking.value = receivepacket.packet->dungeon.unk_10;
                DungeonRanking.time = RANK_TIME_BASE - receivepacket.packet->dungeon.time;
                for (i = 0; i < RANKS; i++) {
                    unsigned idOff = i * 16 + 24;
                    unsigned short timeOff = i * 16 + 32 + 4;

                    if (!CheckNetID(PKT + idOff)) {
                        CallPopupFirst(52, 0, 23);
                        break;
                    }
                    if (!CheckDungeonTime(PKT_INT(timeOff), 0)) {
                        CallPopupFirst(52, 0, 24);
                        break;
                    }
                    memset(DungeonRanking.names[i], 0, 13);
                    memcpy(DungeonRanking.names[i], PKT + idOff, 12);
                    DungeonRanking.times[i] = RANK_TIME_BASE - PKT_INT(timeOff);
                }
                if (NetRequestParam[0] == 1) {
                    CallPopup(203, 0, 0);
                } else {
                    RankingKind = 0;
                    SetMenuStateVal(0, 4);
                }
            } else if (NetRequestParam[0] == 1) {
                if (receivepacket.packet->header.result == 0)
                    CallPopupFirst(137, 0, 100);
                else
                    CallPopupFirst(137, 0, 16);
            } else {
                if (receivepacket.packet->header.result == 0)
                    CallPopupFirst(52, 0, 100);
                else
                    CallPopupFirst(52, 0, 16);
            }
        } else if (phase == NET_FAILED) {
            if (NetRequestParam[0] == 1)
                CallPopupFirst(137, 0, error);
            else
                CallPopupFirst(52, 0, error);
        }
        break;
    case 23:
        if (phase == NET_SENT)
            return;
        if (phase == NET_REPLY) {
            if (gNetData.pages - 1 > gNetData.loaded) {
                unsigned char *page = gNetData.file.data;

                gNetData.loaded++;
                gNetData.file.data = page + 600;
                NetRequest(23, 0, 0);
                return;
            }
            NetRequest(24, 0, 0);
            return;
        } else if (phase == NET_FAILED) {
            Free(&gNetData.file);
            CallPopupFirst(52, 0, error);
        }
        break;
    case 24:
        if (phase == NET_SENT)
            return;
        if (phase == NET_REPLY) {
            Free(&gNetData.file);
            NetRequest(25, 0, 0);
            return;
        } else if (phase == NET_FAILED) {
            Free(&gNetData.file);
            CallPopupFirst(52, 0, error);
        }
        break;
    case 25:
        if (phase == NET_SENT)
            return;
        if (phase == NET_REPLY) {
            SetMenuStateVal(10, 1);
            memset(NetData, 0, sizeof(NetData));
            for (i = 0; i < (RsvPacketSize - 12) / 106; i++) {
                unsigned char *packet = (unsigned char *)receivepacket.packet;
                int off = i * 106;

                setNetData(*(int *)(packet + off + 12) - 1, packet + off + 16);
            }
            setSaveDataindex(1);
        } else if (phase == NET_FAILED) {
            CallPopupFirst(52, 0, error);
            SetMenuStateVal(6, 1);
        }
        break;
    case 26:
        if (phase == NET_SENT)
            return;
        if (phase == NET_REPLY) {
            if (NetRequestParam[0] <= 5) {
                MakeSaveData(NetRequestParam[1], NetRequestParam[0]);
                NetRequestParam[0]++;
                NetRequest(26, NetRequestParam[0], 0);
                return;
            }
            NetRequest(25, 0, 0);
            return;
        } else if (phase == NET_FAILED) {
            CallPopupFirst(52, 0, error);
        }
        break;
    case 27:
        if (phase == NET_SENT)
            return;
        if (phase == NET_REPLY) {
            NetRequest(25, 0, 0);
            return;
        } else if (phase == NET_FAILED) {
            CallPopupFirst(52, 0, error);
        }
        break;
    case 28:
        if (phase == NET_SENT)
            return;
        if (phase == NET_REPLY) {
            if (gNetData.kind == 504) {
                CallPopup(95, 6, 0);
                break;
            }
            if (gNetData.unk_e9 == 0) {
                MyCHROKey = SetValENCODE(&MyCHRO, GetValDECODE(MyCHRO, MyCHROKey) + gNetData.amount);
                NetRequest(3, 0, 0);
                return;
            }
            if (gNetData.unk_e9 == 2) {
                MyCHROKey = SetValENCODE(&MyCHRO, GetValDECODE(MyCHRO, MyCHROKey) + gNetData.amount);
                CallPopup(95, 66, 0);
                return;
            }
            if (gNetData.unk_e9 == 3) {
                nAdColonyFlag = 0;
                MyCHROKey = SetValENCODE(&MyCHRO, GetValDECODE(MyCHRO, MyCHROKey) + gNetData.amount);
                return;
            }
            MyCHROKey = SetValENCODE(&MyCHRO, GetValDECODE(MyCHRO, MyCHROKey) - gNetData.amount);
            CallPopup(95, 7, 0);
        } else if (phase == NET_FAILED) {
            CallPopupFirst(52, 0, error);
        }
        break;
    case 29:
        if (phase == NET_SENT)
            return;
        if (phase == NET_REPLY) {
            if (receivepacket.packet->header.result == 1) {
                if (gNetData.kind > 9 && gNetData.kind != 505)
                    getItemKind(34, gNetData.kind / 100, gNetData.kind % 100);
                SaveData(SelectedSaveSlot);
                value = kind - 1;
                goto sendNetRequest;
            } else if (receivepacket.packet->header.result != 0) {
                CallPopupFirst(52, 0, 16);
                return;
            } else if (receivepacket.packet->header.result == 0) {
                goto popup_52_100;
            }
        } else if (phase == NET_FAILED) {
            CallPopupFirst(52, 0, error);
        }
        break;
    case 30:
        if (phase == NET_SENT)
            return;
        if (phase == NET_REPLY) {
            if (receivepacket.packet->header.result == 1) {
                for (i = 0; i < RANKS; i++) {
                    unsigned idOff = i * 16 + 12;
                    unsigned short timeOff = i * 16 + 24;

                    if (!CheckNetID(PKT + idOff)) {
                        CallPopupFirst(52, 0, 23);
                        break;
                    }
                    if (!CheckDungeonTime(PKT_INT(timeOff), 0)) {
                        CallPopupFirst(52, 0, 24);
                        break;
                    }
                    memset(DungeonRanking.names[i], 0, 13);
                    memcpy(DungeonRanking.names[i], PKT + idOff, 12);
                    DungeonRanking.times[i] = RANK_TIME_BASE - PKT_INT(timeOff);
                }
                SetMenuStateVal(0, 4);
                RankingKind = 1;
            } else if (receivepacket.packet->header.result == 0) {
                CallPopupFirst(95, 58, 0);
            } else {
                CallPopupFirst(52, 0, 16);
            }
        } else if (phase == NET_FAILED) {
            CallPopupFirst(52, 0, error);
        }
        break;
    case 32:
        if (phase == NET_SENT)
            return;
        if (phase == NET_REPLY) {
            if (receivepacket.packet->header.result == 0) {
                nAdViewKind = 0;
                MyOption.record.adViewEnabled = 0;
            } else if (receivepacket.packet->header.result == 1) {
                nAdViewKind = 1;
                MyOption.record.adViewEnabled = 1;
            } else if (receivepacket.packet->header.result == 2) {
                nAdViewKind = 2;
                MyOption.record.adViewEnabled = 1;
            }
            SaveOption();
            nAdViewFlag = 1;
            if (nAdViewKind == 0)
                AdViewFreeFlag(0, 0);
            else
                AdViewFreeFlag(1, nAdViewKind - 1);
            SetMenuStateVal(6, 0);
        } else if (phase == NET_FAILED) {
            nAdViewFlag = 1;
            nAdViewKind = 0;
            AdViewFreeFlag(0, 0);
            SetMenuStateVal(6, 0);
        }
        break;
    case 31:
        if (phase == NET_SENT)
            return;
        if (phase == NET_REPLY) {
            if (receivepacket.packet->header.result == 1) {
                if (CheckNetID(receivepacket.packet->login.id)) {
                    memcpy(chUserID, receivepacket.packet->login.id, 12);
                    memcpy(MyOption.record.userId, receivepacket.packet->login.id, 12);
                    MyOption.record.termsAccepted = 1;
                    CallPopup(95, 46, 0);
                    SaveOption();
                    return;
                }
                tCheckID = 1;
            } else {
                tCheckID = 1;
            }
        } else if (phase == NET_FAILED) {
            tCheckID = 1;
        }
        break;
    default:
        CallPopupFirst(52, 0, 0);
        break;
    }
finishRequest:
    if (phase == NET_REPLY) {
        Free(&receivepacket);
        Free(&sendpacket);
    } else if (phase == NET_FAILED) {
        closeSocket();
    }
}
