#include "../include/options.h"
#include "../include/world-globals.h"
extern int FrameDelay;
extern unsigned char  NetProcessing;

extern long long MC_knlCurrentTime(void);
extern void Main(void), WINE_SetTimer(int, long long, int);
extern int GetMenuStateVal(int), WINE_DIV_I(int, int);

/*
================
TimerCB
================
*/
void TimerCB(int timer) {
    SpeedDec[1] = MC_knlCurrentTime() - SpeedDec[0];
    SpeedDec[0] = MC_knlCurrentTime();
    Main();
    SpeedDec[1] = MC_knlCurrentTime();
    if (NetProcessing) {
        WINE_SetTimer(timer, 100 - MyOption.bytes[0x5a] * 15 + 20 * WINE_DIV_I(NetProcessing, NetProcessing) + FrameDelay, 0);
    }
    /* WINE_DIV_I(n, n) is 1 while a network request is pending (as shipped). */
    if (GetMenuStateVal(0) == 2 || GetMenuStateVal(0) == 3 ||
        GetMenuStateVal(0) == 7 || GetMenuStateVal(0) == 16) {
        WINE_SetTimer(timer, 100 - MyOption.bytes[0x5a] * 15 + FrameDelay, 0);
    } else if (GetMenuStateVal(0) == 0) {
        WINE_SetTimer(timer, 80, 0);
    } else {
        WINE_SetTimer(timer, 10 + 30 * WINE_DIV_I(NetProcessing, NetProcessing), 0);
    }
}
