#include "../include/map.h"
#include "../include/entity.h"


extern int WINE_RAND(int),IsMovable(void *,int,int),DistanceCheck(int,int,int,int);
/* getGenableRaandomPos 0x653cc, 268 bytes */
int getGenableRaandomPos(void *map,int actor,int x,int y,int width,int height) {
    Entity *entity=&gEntity.entities[actor];
    if(x<0)x=0;
    if(y<0)y=0;
    if(x>=cumap.width)x=cumap.width-1;
    if(y>=cumap.height)y=cumap.height-1;
    int tries=100;
    while (tries > 0) {
        int px=WINE_RAND(width*20)+x*20;
        int py=WINE_RAND(height*20)+y*20;
        if(IsMovable(map,px,py)==1) {
            entity->x=px;
            entity->y=py;
            entity->baseX=px;
            entity->baseY=py;
            break;
        }
        --tries;
    }
    tries=100;
    while (tries > 0) {
        int px=WINE_RAND(width*20)+x*20;
        int py=WINE_RAND(height*20)+y*20;
        int distance=DistanceCheck(entity->x,entity->y,px,py);
        if((unsigned)(distance-51)<49&&IsMovable(map,px,py)==1) {
            entity->patrolX=px;
            entity->patrolY=py;
            return 1;
        }
        --tries;
    }
    return 0;
}
