#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/popup.h"
#include "../include/network-data.h"
/* KeySendItem -- edit the recipient and confirm sending an item. */

extern char MyHeader[];
#ifndef C2R_PORT
extern unsigned strlen(const char *);
#endif
#ifdef C2R_PORT
extern int TelNumCheck(const char *);
#else
extern int strcmp(const char *, const char *), TelNumCheck(const char *);
#endif
extern void CallPopup(int kind, int first, int second);
extern void ClosePopup(void), CallPopupFirst(int, int, int);
extern void SetNSendItem(void);

/* KeySendItem */
void KeySendItem(int key) {
    if (PopupState.values[0] != 0) {
        switch (key) {
        case -4:
        case -3:
        case 52:
        case 54:
            if (PopupState.values[0] == 1) {
                PopupState.values[0] = 2;
            } else {
                PopupState.values[0] = 1;
            }
            break;
        case -5:
        case 53:
            if (PopupState.values[0] == 1) {
                if (strcmp(gNetData.recipient, MyHeader) == 0) {
                    ClosePopup();
                    CallPopup(91, 0, 0);
                } else if (TelNumCheck(gNetData.recipient) == 1) {
                    SetNSendItem();
                } else {
                    CallPopupFirst(53, 1, 0);
                }
            } else {
                ClosePopup();
            }
            break;
        case -16:
            PopupState.values[0] = 0;
            break;
        }
    } else {
        switch (key) {
        case 48: case 49: case 50: case 51: case 52:
        case 53: case 54: case 55: case 56: case 57:
            if (strlen(gNetData.recipient) > 10) {
                PopupState.values[0] = 1;
            } else {
                gNetData.recipient[strlen(gNetData.recipient)] = key;
                if (strlen(gNetData.recipient) > 10) {
                    PopupState.values[0] = 1;
                }
            }
            break;
        case -5:
            PopupState.values[0] = 1;
            break;
        case -16:
            if (gNetData.recipient[0] == 0) {
                ClosePopup();
            } else {
                gNetData.recipient[strlen(gNetData.recipient) - 1] = 0;
            }
            break;
        }
    }
}
