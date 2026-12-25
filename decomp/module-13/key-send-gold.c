#ifdef C2R_PORT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#endif

#include "../include/popup.h"

struct NetworkData {
    unsigned char unk_0[202];
    char recipient[12];
    char goldInput[16];
};
extern struct NetworkData gNetData __attribute__((aligned(4)));
extern char MyHeader[];
#ifndef C2R_PORT
extern unsigned strlen(const char *);
#endif
#ifdef C2R_PORT
extern int TelNumCheck(const char *), GetSendMaxGold(void);
#else
extern int strcmp(const char *,const char *),atoi(const char *) __attribute__((pure)),TelNumCheck(const char *),GetSendMaxGold(void),sprintf(char *,const char *,...);
#endif
#ifndef C2R_PORT
extern void *memset(void *,int,unsigned);
#endif
extern void CallPopup(int kind, int first, int second);
extern void ClosePopup(void), CallPopupFirst(int,int,int), NetRequest(int,int,int);
/* KeySendGold 0x64118, 444 bytes */
void KeySendGold(int key) {
    int mode=PopupState.values[0];
    if(mode>1) {
        switch(key) {
        case -4:case -3:case 54:case 52: if(mode==2)PopupState.values[0]=3;else PopupState.values[0]=2;break;
        case -5:case 53:
            if(mode==2) {
                if(strcmp(gNetData.recipient,MyHeader)==0) {ClosePopup();CallPopup(91,0,0);}
                else if(TelNumCheck(gNetData.recipient)==1)NetRequest(6,0,0);
                else CallPopupFirst(54,0,0);
            } else ClosePopup();
            break;
        case -16:PopupState.values[0]=0;break;
        }
    } else {
        switch(key) {
        case '0': case '1': case '2': case '3': case '4':
        case '5': case '6': case '7': case '8': case '9':
            if(mode==1) {
                gNetData.recipient[strlen(gNetData.recipient)]=key;
                if(strlen(gNetData.recipient)>10) {
                    if(TelNumCheck(gNetData.recipient)==0) {memset(gNetData.recipient,0,12);CallPopupFirst(95,10,0);}
                    else PopupState.values[0]=2;
                }
            } else {
                unsigned len=strlen(gNetData.goldInput);
                if(len>9) {PopupState.values[0]=1;break;}
                if(!gNetData.goldInput[0] && key==48)break;
                gNetData.goldInput[len]=key;
                if(strlen(gNetData.goldInput)>9)PopupState.values[0]=1;
                unsigned gold=atoi(gNetData.goldInput);
                if(gold>(unsigned)GetSendMaxGold()) {
                    sprintf(gNetData.goldInput,"%d",GetSendMaxGold());
                    PopupState.values[0]=1;
                }
            }
            break;
        case -5:
            if(mode==0) {if(atoi(gNetData.goldInput)>0)PopupState.values[0]=1;}
            else if(TelNumCheck(gNetData.recipient)==1)PopupState.values[0]=2;
            break;
        case -16:
            if(mode==0) {
                if(gNetData.goldInput[0])gNetData.goldInput[strlen(gNetData.goldInput)-1]=0;
                else ClosePopup();
            } else {
                if(gNetData.recipient[0])gNetData.recipient[strlen(gNetData.recipient)-1]=0;
                else PopupState.values[0]=0;
            }
            break;
        }
    }
}
