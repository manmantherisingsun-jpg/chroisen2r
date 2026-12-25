#include "../include/entity.h"
extern unsigned char SubFrameAttribute[];
extern int DistanceCheck(int x1, int y1, int x2, int y2);
extern int NPCCanTake(int), GetAIState(int);
extern void SetTargetNum(int),OperateFrameAttibute(int,int,int,int,int);
/* StateChangeToOthers 0x3d110, 272 bytes */
void StateChangeToOthers(int actor) {
    Entity *entity=&gEntity.entities[actor];
    if(actor) {
        if(entity->type==255) {
            if(NPCCanTake(actor)) {if(entity->nameAlpha<5)entity->nameAlpha++;}
            else if(entity->nameAlpha)entity->nameAlpha--;
        } else { switch(entity->type) {
        case 200: entity->nameAlpha=5; break;
        default:
        if(entity->type>3)entity->nameAlpha=5;
        else {
            DistanceCheck(entity->x,entity->y,gEntity.entities[0].x,gEntity.entities[0].y);
            if(GetAIState(actor)!=50&&DistanceCheck(entity->x,entity->y,gEntity.entities[0].x,gEntity.entities[0].y)<=49) {
                if(entity->nameAlpha<5)entity->nameAlpha++;
            } else if(entity->nameAlpha)entity->nameAlpha--;
        }
        }}
    }
    if(entity->type!=255) {
        SetTargetNum(actor);
        OperateFrameAttibute(actor,entity->frameKind,entity->frameValue1,entity->frameAttributes[0],entity->frameAttributes[1]);
        OperateFrameAttibute(actor,entity->frameAttributes[2],entity->frameAttributes[3],entity->frameAttributes[4],0);
        if(actor==0) {
            if(SubFrameAttribute[0])OperateFrameAttibute(0,SubFrameAttribute[0],SubFrameAttribute[1],SubFrameAttribute[2],SubFrameAttribute[3]);
            if(SubFrameAttribute[4])OperateFrameAttibute(0,SubFrameAttribute[4],SubFrameAttribute[5],SubFrameAttribute[6],0);
        }
    }
}
