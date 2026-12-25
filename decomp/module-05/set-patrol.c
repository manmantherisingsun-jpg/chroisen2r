#include "../include/map.h"
#include "../include/world-state.h"
#include "../include/world-globals.h"
extern short gEntity[];


extern int WINE_RAND(int);
extern int DistanceCheck(int x1, int y1, int x2, int y2);
extern void getTraceRoute(int,unsigned short,unsigned short);
extern void LoadEntity(int,int,int,int);
extern void SetEnemyStat(int,int,int);
extern void getGenableRaandomPos(Map *,int,int,int,int,int);

int CallWarp(void) {
    int x,y;
    if(gWarpCount!=0) return 0;
    LoadEntity(gEntityCount,255,74,0);
    SetEnemyStat(gEntityCount,gEntity[0x7fe],0);
    x=(short)(gEntity[0x7f6]/20)-5;
    y=(short)(gEntity[0x7f7]/20)-5;
    getGenableRaandomPos(&cumap,gEntityCount,x,y,10,10);
    gEntityCount++;
    gWarpCount++;
    return 1;
}

void SetPatrol(int idx) {
    short *e=gEntity+(unsigned)idx*0x882;
    int d1=DistanceCheck(e[0x7f6],e[0x7f7],e[0x7f8],e[0x7f9]);
    int d2=DistanceCheck(e[0x7f6],e[0x7f7],e[0x7fa],e[0x7fb]);
    int x,y,yoff;
    if(d1<d2) {
        x=e[0x7fa]+WINE_RAND(10)-5;
        yoff=0xff6;
    } else {
        x=e[0x7f8]+WINE_RAND(10)-5;
        yoff=0xff2;
    }
    y=*(short *)((unsigned char *)e+yoff)+WINE_RAND(10)-5;
    getTraceRoute(idx,(unsigned short)x,(unsigned short)y);
}
