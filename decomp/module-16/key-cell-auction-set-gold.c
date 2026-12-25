#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/network-data.h"

#ifndef C2R_PORT
extern unsigned strlen(const char *);
extern char *strcpy(char *, const char *);
#endif
extern void ClosePopup(void);
extern void CallPopup(int kind, int first, int second);

/* KeyCellAuctionSetGold 0x6fa1c, 160 bytes */
void KeyCellAuctionSetGold(int key) {
    switch (key) {
    case 48: case 49: case 50: case 51: case 52:
    case 53: case 54: case 55: case 56: case 57: {
        char *text = (char *)gNetData.unk_d6;
        if (!text[0] && key == 48) {
            return;
        }
        /* Entry clears eleven bytes; append relies on the following zero. */
        gNetData.unk_d6[strlen(text)] = key;
        if (strlen(text) < 10) {
            return;
        }
        strcpy(text, "1000000000");
        /* Reaching ten digits also takes the confirmation path. */
    }
    case -5:
        if (gNetData.unk_d6[0]) {
            ClosePopup();
            CallPopup(83, 0, 0);
        }
        return;
    case -16: {
        char *text = (char *)gNetData.unk_d6;
        if (text[0]) {
            gNetData.unk_d6[strlen(text) - 1] = 0;
            return;
        }
        ClosePopup();
        return;
    }
    default:
        return;
    }
}
