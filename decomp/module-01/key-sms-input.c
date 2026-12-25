#include "../include/popup.h"
#include "../include/sms-info.h"

extern void ClosePopup(void);
extern void NetRequest(int request, int first, int second);

/* KeySMSInput 0x15a8c, 440 bytes */
void KeySMSInput(int key)
{
    unsigned selection = PopupState.unsignedValues[0], range = selection - 2;
    if (range < 8 && (unsigned)key - 48 < 10) {
        int digit = key - 48;
        switch (selection) {
        case 2:
            smsinfo.year = smsinfo.year % 1000 + digit * 1000;
            break;
        case 3:
            smsinfo.year = (smsinfo.year / 1000) * 1000 + smsinfo.year % 100 + digit * 100;
            break;
        case 4:
            smsinfo.year = (smsinfo.year / 100) * 100 + smsinfo.year % 10 + digit * 10;
            break;
        case 5:
            smsinfo.year = (smsinfo.year / 10) * 10 + digit;
            break;
        case 6:
            if (digit > 1) {
                smsinfo.month = digit;
                PopupState.unsignedValues[0] = 7;
            } else {
                smsinfo.month = smsinfo.month % 10 + digit * 10;
            }
            break;
        case 7:
            smsinfo.month = (smsinfo.month / 10) * 10 + digit;
            if (smsinfo.month > 12) smsinfo.month = 12;
            break;
        case 8:
            if (digit > 3) digit = 3;
            smsinfo.day = smsinfo.day % 10 + digit * 10;
            break;
        case 9:
            smsinfo.day = (smsinfo.day / 10) * 10 + digit;
            if (smsinfo.day > 31) smsinfo.day = 31;
            break;
        }
        PopupState.unsignedValues[0]++;
        return;
    }
    switch (key) {
    case -3:
        if ((int)selection < 2) {
            PopupState.unsignedValues[0] = selection ^ 1;
        } else if (range < 8) {
            unsigned next = 2;
            if ((int)selection > 2) next = selection - 1;
            PopupState.unsignedValues[0] = next;
        }
        break;
    case -4:
        if ((int)selection < 2) {
            PopupState.unsignedValues[0] = selection ^ 1;
        } else if (range < 8) {
            unsigned next = 9;
            if ((int)selection < 8) next = selection + 1;
            PopupState.unsignedValues[0] = next;
        }
        break;
    case -2:
        if ((int)selection < 2) PopupState.unsignedValues[0] = 2;
        else if (range < 8) PopupState.unsignedValues[0] = 10;
        break;
    case -1:
        if (range < 8) PopupState.unsignedValues[0] = 0;
        if (PopupState.unsignedValues[0] == 10) PopupState.unsignedValues[0] = 2;
        break;
    case -5:
        if ((int)selection < 2) smsinfo.sex = selection;
        else if (selection == 2) PopupState.unsignedValues[0] = 3;
        else if (range < 8) PopupState.unsignedValues[0] = 10;
        else if (selection == 10) {
            ClosePopup();
            NetRequest(2, 0, 0);
        }
        break;
    case -16:
        if (range < 8) PopupState.unsignedValues[0] = 2;
        break;
    }
}
