#include "../include/entity.h"

extern int GetAIState(int), GetEntityDirectKind(int), WINE_RAND(int), __aeabi_idiv(int,int);
extern void DecideCrossDirect(int,int,int), DecideDirect(int,int,int), GetDirecVal(int,int,int *,int *), ChangeToVector(int *,int *,int);
/* ImpactEntity 0x38e74, 300 bytes */
void ImpactEntity(int source,int target,int force,int flag) {
    Entity *a=&gEntity.entities[source],*b=&gEntity.entities[target];
    int x=0,y=0;
    if(GetAIState(target)==4 && flag==0) b->verticalVelocity=0;
    if(GetEntityDirectKind(source)==GetEntityDirectKind(target)) b->facing=(a->facing+2)&3;
    else if(GetEntityDirectKind(source)==1) DecideCrossDirect(target,a->x,a->y);
    else if(GetEntityDirectKind(source)==2) DecideDirect(target,a->x,a->y);
    force=force+WINE_RAND(force/5)+__aeabi_idiv(force,-10);
    if(GetEntityDirectKind(source)==1) {
        if(b->type==13) { if(WINE_RAND(1)==0)return; force/=2; }
        GetDirecVal(a->facing,force,&x,&y);
    } else {
        x=b->x-a->x;
        y=b->y-a->y;
        ChangeToVector(&x,&y,force);
    }
    b->velocityX+=x;
    b->velocityY+=y;
}
