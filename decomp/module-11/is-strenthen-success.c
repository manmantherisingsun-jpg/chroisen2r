#include "../include/network-state.h"
#include "../include/options.h"
/* Named globals only. Field offsets follow the Thumb bodies. */


extern int WINE_RAND(int n);
extern int Prob4StrengthenCritical(int level, int stone);
extern int Prob4Strengthen(int level, int stone);
extern int NetRequest(int kind, int a, int b);

/* IsStrenthenSuccess 0x4b758, 60 bytes */
int IsStrenthenSuccess(unsigned char *item, int stone) {
    unsigned char *row;
    int roll = WINE_RAND(99);
    int result;
    row = item + 255;
    if (roll < Prob4StrengthenCritical(row[8], stone)) result = 2;
    else if (roll < Prob4Strengthen(row[8], stone)) result = 1;
    else if (row[8] > 11) result = 3;
    else result = 0;
    return result;
}

/* NetOK 0x68ab4, 64 bytes */
int NetOK(void) {
    if (nAgreeState.value <= 2 && MyOption.record.termsAccepted == 0) return 1;
    if (MyOption.record.userId[0] != 0) return 5;
    NetRequest(31, 0, 0);
    return 0;
}
