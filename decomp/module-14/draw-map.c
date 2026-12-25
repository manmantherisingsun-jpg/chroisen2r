#include "../include/wine-drawing.h"
#include "../include/event.h"
#include "../include/entity.h"
#include "../include/world-globals.h"
#include "../include/runtime-globals.h"
#include "../include/frame-buffer.h"
#include "../include/map.h"

extern int gMapMoveCount;
extern void DrawMapBG(void *,int,int),DrawMapOBJ(void *,int,int),DrawDropItems(int,int),DrawEneitys(void *,int,int),DrawEnemyTownBase(void);
extern int getOBJBottomPos(void *,int),GetScreenSizeX(void),GetScreenSizeY(void),GetAIState(int),GetMenuStateVal(int);
extern void DrawEntity(int,int,int,int), DrawMapMovePoint(int), DrawDropItemName(int), DrawEntityInfo(int);
extern void DrawAniDigit(void),DrawParticle(void),DrawDerivative(void),DrawAttackecEffect(void);
/* DrawMap 0x651b4, 536 bytes */
void DrawMap(Map *map) {
    int x,y;
    for(y=0;y<map->height;y++)for(x=0;x<map->width;x++)DrawMapBG(map,x,y);
    for(x=0;x<map->effectCount;x++)DrawMapOBJ(map,x,0);
    int bottom=0;
    for(x=0;x<map->objectCount;x++) {
        int next=getOBJBottomPos(map,x);
        if(next!=bottom){DrawDropItems(bottom,next);DrawEneitys(map,bottom,next);}
        DrawMapOBJ(map,x,1);bottom=next;
    }
    DrawEnemyTownBase();
    DrawEneitys(map,bottom,map->height*20);DrawDropItems(bottom,map->height*20);
    for(x=0;x<map->foregroundCount;x++)DrawMapOBJ(map,x,2);
    if(InGmaeBlackOut) {
        int width=GetScreenSizeX(),height=GetScreenSizeY();
        int alpha=InGmaeBlackOut;
        WINE_FillRect(0,0,width,height,0,alpha,getOffScreen());
    } else if(InGmaeWhiteOut) {
        int width=GetScreenSizeX(),height=GetScreenSizeY();
        int alpha=InGmaeWhiteOut;
        WINE_FillRect(0,0,width,height,65535,alpha,getOffScreen());
    }
    InGmaeBlackOut>>=1;InGmaeWhiteOut>>=1;
    for(x=0;x<gEntityCount;x++)if(GetAIState(x)!=50&&DESet.bytes[x+0x3f3]!=1)DrawEntity(x,0,0,1);
    if(GetMenuStateVal(0)==2&&DESet.bytes[0x4a5]==0)for(x=0;x<gMapMoveCount;x++)DrawMapMovePoint(x);
    for(x=0;x<15;x++)DrawDropItemName(x);
    for(x=0;x<gEntityCount;x++)DrawEntityInfo(x);
    DrawAniDigit();DrawParticle();DrawDerivative();
    if(GetMenuStateVal(0)==2) {DrawAttackecEffect();if(!gEntity.entities[0].hitCooldown)DrawEntity(0,-192,1,0);}
}
