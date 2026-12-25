#include "../include/entity.h"
#include "../include/world-globals.h"




extern int GetEntityKind(int,int),GetAIState(int),WINE_RAND(int),GetEntityKindGroup(int),IsHeatableEntity(int),DistanceCheck(int,int,int,int);
/* SetTargetNum 0x3741c, 268 bytes */
void SetTargetNum(int actor) {
    Entity *entity=&gEntity.entities[actor];
    switch(entity->type) {
    case 1:case 2:case 3:case 4:case 5:case 6:case 7:
    case 9:case 10:case 11:case 12:case 13: {
        int target=GetEntityKind(200,0);
        if(target!=-1&&GetAIState(target)!=50&&gEntity.entities[target].aggroTimer>WINE_RAND(1000))entity->targetIndex=target;
        else entity->targetIndex=0;
        break;
    }
    case 0:case 200: {
        entity->targetIndex=255;
        int closest=10000,i;
        for(i=0;i<gEntityCount;i++) {
            if(i!=actor&&!(GetEntityKindGroup(i)&1)&&IsHeatableEntity(i)) {
                int distance=DistanceCheck(entity->x,entity->y,gEntity.entities[i].x,gEntity.entities[i].y);
                if(closest>distance) { closest=distance;entity->targetIndex=i; }
            }
        }
        break;
    }
    }
}
