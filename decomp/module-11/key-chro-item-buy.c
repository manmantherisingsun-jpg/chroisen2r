#include "../include/menu-state.h"
#include "../include/event-state.h"
#include "../include/primitive.h"
#include "../include/text.h"
#include "../include/popup.h"

/* One 268-byte chro shop row; offset 0 is the CHRO price checked below. */
typedef struct ChroShopItem {
    int price;
    unsigned short unk_4;
    unsigned short unk_6;
    unsigned char unk_8[260];
} ChroShopItem;
_Static_assert(sizeof(ChroShopItem) == 268, "chro shop row stride");

struct NetworkData {
    unsigned char unk_0[172];
    int unk_ac;
    int unk_b0;
    int unk_b4;
    unsigned char unk_b8[49];
    unsigned char unk_e9;
};
extern struct NetworkData gNetData;
extern ChroShopItem *pChroItem;
extern void CallPopup(int kind, int first, int second);
extern void ClosePopup(void), NetRequest(int,int,int);
extern void sendIBuyRequest(char *,int,int,int);
extern int GetMenuStateVal(int), GetIdleSlotCount(void), GetChroItemNeedSlot(int,int);
extern int GetValDECODE(unsigned,unsigned), getCashItemCode(int,char *,int);

/* KeyChroItemBuy 0x51120, 508 bytes */
void KeyChroItemBuy(int key) {
#ifdef C2R_PORT
    extern void port_game_buy(int,int,int);
#endif
    switch (key) {
    case -4:
    case -3:
        PopupState.values[0] ^= 1;
        return;
    case -5:
        if (PopupState.values[0] == 0) {
            ClosePopup();
            gNetData.unk_ac = pChroItem[GetMenuStateVal(2)].price;
            gNetData.unk_b0 = GetMenuStateVal(1) * 100 + GetMenuStateVal(2);
            if (GetMenuStateVal(1) == 0) {
                gNetData.unk_e9 = 0;
                if (gNetData.unk_b0 == 11)
                    gNetData.unk_b4 = 0;
                else
                    gNetData.unk_b4 = pChroItem[GetMenuStateVal(2)].unk_4 + pChroItem[GetMenuStateVal(2)].unk_6;
#ifdef C2R_PORT
                if (gNetData.unk_b0 >= 0 && gNetData.unk_b0 < 6) {
                    port_game_buy(gNetData.unk_b0,gNetData.unk_b4,0);
                    return;
                }
#endif
                {
                    int code;
                    if (gNetData.unk_b0 == 11) {
                        code = getCashItemCode(gNetData.unk_ac, TEMPchar.text, 9);
                        sendIBuyRequest(TEMPchar.text, gNetData.unk_ac, gNetData.unk_b0, code);
                    } else {
                        code = getCashItemCode(gNetData.unk_ac, TEMPchar.text, -1);
                        sendIBuyRequest(TEMPchar.text, gNetData.unk_ac, gNetData.unk_b0, code);
                    }
                }
                return;
            }
            if (GetIdleSlotCount() >= GetChroItemNeedSlot(GetMenuStateVal(1), GetMenuStateVal(2))) {
                if (pChroItem[GetMenuStateVal(2)].price <= GetValDECODE(MyCHRO, MyCHROKey)) {
                    gNetData.unk_b4 = pChroItem[GetMenuStateVal(2)].price;
                    gNetData.unk_e9 = 1;
#ifdef C2R_PORT
                    {
                        unsigned char *row = pChroItem[GetMenuStateVal(2)].unk_8;
                        port_game_buy(gNetData.unk_b0,gNetData.unk_b4,row[6] + 256 * row[7]);
                    }
#else
                    NetRequest(29, 0, 0);
#endif
                    nEventVal = 2;
                    nEventVal_D = 0;
                    nEventFlag = 1;
                    return;
                }
                CallPopup(95, 0, 0);
            } else {
                CallPopup(10, 0, 0);
            }
            nEventVal = 2;
            nEventVal_D = 1;
            nEventFlag = 1;
            return;
        }
        /* Same back-out as case -16, written out here instead of falling through. GCC shares the two
           copies' arms but keeps two tests until crossjumping, so the arms' GOT loads are not hoisted. */
        if (GetMenuStateVal(1) == 0) {
            nEventVal = 1;
            nEventVal_D = 1;
            nEventFlag = 1;
            ClosePopup();
        } else {
            nEventVal = 2;
            nEventVal_D = 1;
            nEventFlag = 1;
            ClosePopup();
        }
        return;
    case -16:
        if (GetMenuStateVal(1) == 0) {
            nEventVal = 1;
            nEventVal_D = 1;
            nEventFlag = 1;
            ClosePopup();
        } else {
            nEventVal = 2;
            nEventVal_D = 1;
            nEventFlag = 1;
            ClosePopup();
        }
        return;
    }
}
