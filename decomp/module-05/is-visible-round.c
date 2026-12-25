#ifdef C2R_PORT
#include <stdlib.h>
#endif

#include "../include/map.h"

#ifdef C2R_PORT
extern int IsMovable(Map *,int,int);
#else
extern int IsMovable(Map *,int,int),abs(int);
#endif
int IsVisibleRound(unsigned short x,unsigned short y,unsigned short tx,unsigned short ty,int radius) {
    int dx=abs(x-tx),dy=abs(y-ty);
    if(dx<10 && dy<10)return 1;
    if(dx>dy && dx>=10) {
        int slope=(ty-y)*100/(tx-x);
        unsigned short initial=x;
        if(tx<x)initial=tx;
        int start=initial;
        start=start/10*10;
        int intercept=y*100-slope*x;
        int pos=start;
        do {
            int other=(slope*pos+intercept)/100;
            if(!IsMovable(&cumap,pos,other))return 0;
            if(!IsMovable(&cumap,pos+radius,other))return 0;
            if(!IsMovable(&cumap,pos-radius,other))return 0;
            if(!IsMovable(&cumap,pos,other+radius))return 0;
            if(!IsMovable(&cumap,pos,other-radius))return 0;
            pos+=10;
        }while(pos-start<=dx);
    }else{
        int slope=(tx-x)*100/(ty-y);
        unsigned short initial=y;
        if(ty<y)initial=ty;
        int start=initial;
        start=start/10*10;
        int intercept=x*100-slope*y;
        int pos=start;
        do {
            int other=(slope*pos+intercept)/100;
            if(!IsMovable(&cumap,other,pos))return 0;
            if(!IsMovable(&cumap,other+radius,pos))return 0;
            if(!IsMovable(&cumap,other-radius,pos))return 0;
            if(!IsMovable(&cumap,other,pos+radius))return 0;
            if(!IsMovable(&cumap,other,pos-radius))return 0;
            pos+=10;
        }while(pos-start<=dy);
    }
    return 1;
}
