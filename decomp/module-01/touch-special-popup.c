#ifdef C2R_PORT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#endif

#include "../include/menu-state.h"
#include "../include/options.h"
extern char chTargetUserID[],chSendGold[];
#ifdef C2R_PORT
extern int GetTouchArea(int,int), IscorrectID(const char *), GetGold(void);
#else
extern int GetTouchArea(int,int),strcmp(const char *,const char *),IscorrectID(const char *),GetGold(void);
#endif
#ifndef C2R_PORT
extern int atoi(const char *) __attribute__((pure));
#endif
#ifdef C2R_PORT
extern unsigned GetSendMaxGold(void);
#else
extern unsigned GetSendMaxGold(void),strlen(const char *);
#endif
#ifndef C2R_PORT
extern int sprintf(char *,const char *,...);
extern void *memset(void *,int,unsigned);
#endif
extern void CallPopup(int kind, int first, int second);
extern void SetNSendItem(void), ClosePopup(void), setIDInput(unsigned), NetRequest(int,int,int), CallPopupFirst(int,int,int), SetNCheckNSendGold(void);
/* TouchSpecialPopup -- recipient and gold-entry network dialogs.
   The gold validation sits after the kind 0 arm and jumps back to the
   balance-failure, send and clamp blocks in the kind 3 arm, which is the block
   order retail has. */
void TouchSpecialPopup(int x,int y)
{
    int area = GetTouchArea(x,y);
    int kind;
    int length,i;
    unsigned gold;
    int balance;
    if (x == 999 && y == 999) {
        nSecialPopupKind = 999;
        return;
    }
    kind = nSecialPopupKind;
    if (kind == 6) {
        nSecialPopupKind = 1;
        memset(chTargetUserID,0,15);
        return;
    }
    if ((unsigned)(kind - 7) < 2) {
        nSecialPopupKind = 3;
        return;
    }
    if (kind == 4) {
        if (area == 0) {
            nSecialPopupKind = 1;
            memset(chTargetUserID,0,15);
        }
        return;
    }
    if (kind == 5) {
        if (area == 0) {
            nSecialPopupKind = 1;
            memset(chTargetUserID,0,15);
        }
        return;
    }
    if (kind == 3) {
        if (area == 0) {
            nSecialPopupKind = 999;
            return;
        }
        if (area == 1) {
            length = strlen(chSendGold);
            if (!strcmp(chTargetUserID,(char *)MyOption.record.userId)) {
                ClosePopup();
                CallPopup(91,0,0);
                return;
            }
            if (IscorrectID(chTargetUserID) != 1) {
                CallPopupFirst(53,1,0);
                return;
            }
            goto checkGold;
notEnoughGold:
            ClosePopup();
            CallPopup(7,0,0);
            return;
sendGold:
            nSecialPopupKind = 999;
            SetNCheckNSendGold();
            return;
clampGold:
            sprintf(chSendGold,"%d",GetSendMaxGold());
            return;
        } else if (area == 2) {
            nInputKind = 0;
            setIDInput(0);
        } else if (area == 3) {
            nInputKind = 1;
            setIDInput(1);
        }
        return;
    }
    if (kind == 2) {
        if (area == 0) {
            nSecialPopupKind = 999;
            return;
        }
        if (area == 1) {
            if (!strcmp(chTargetUserID,(char *)MyOption.record.userId)) {
                ClosePopup();
                CallPopup(91,0,0);
            } else if (IscorrectID(chTargetUserID) == 1) {
                nSecialPopupKind = 999;
                SetNSendItem();
            } else
                CallPopupFirst(53,1,0);
        }
        if (area == 2) setIDInput(0);
        return;
    }
    if (kind == 1) {
        if (area == 0) {
            if (IscorrectID((char *)MyOption.record.userId) == 1) {
                nSecialPopupKind = 999;
                NetRequest(1,0,0);
            } else {
                tIncorrectDI = 1;
            }
        } else if (area == 1) {
            setIDInput(0);
        }
    } else if (kind == 0) {
        if (area == 0) {
            if (IscorrectID((char *)MyOption.record.userId) == 1) {
                nSecialPopupKind = 999;
                NetRequest(1,0,0);
            } else {
                tIncorrectDI = 1;
            }
        } else if (area == 1) {
            setIDInput(0);
        }
    }
    return;
checkGold:
    if ((unsigned)(length - 1) < 6) {
        for (i = 0; i != length; i++)
            if ((unsigned)((unsigned char)chSendGold[i] - '0') > 9)
                goto invalid;
        gold = atoi(chSendGold);
        if (gold != 0)
            goto checkLimit;
    }
invalid:
    tIncorrectGold = 1;
    memset(chSendGold,0,15);
    return;
checkLimit:
    if (gold > GetSendMaxGold())
        goto clampGold;
    balance = GetGold();
    if (balance < atoi(chSendGold) / 100)
        goto notEnoughGold;
    goto sendGold;
}
