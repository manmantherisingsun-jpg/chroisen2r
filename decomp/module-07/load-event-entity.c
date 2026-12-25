#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/npc-kind.h"
#include "../include/map.h"
#include "../include/primitive.h"
#include "../include/entity.h"
#include "../include/world-globals.h"
#ifndef C2R_PORT
_Static_assert(sizeof(int) == 4 && sizeof(long) == 4 && sizeof(void *) == 4, "ARM32 matching widths");
#endif







extern void LoadEntity(int,int,unsigned,unsigned),SetEnemyStat(int,int,int),getGenableRaandomPos(void *,int,int,int,int,int),LoadEntitysImage(void);
extern int EventPos(int,int,int);
#ifndef C2R_PORT
extern char *strcpy(char *,const char *);
#endif
void LoadEventEntity(unsigned kind, unsigned index, int x, int y, int type, int stat) {
    int i;
    int tileX;
    int tileY;
    if (type != 255) {
        LoadEntity(gEntityCount, 2, kind, index);
        for (i = 0; i < NPCkindCount; i++) {
            if (NPCkind[i].kind == kind && NPCkind[i].index == index) {
                break;
            }
        }
        if (i < NPCkindCount) {
            strcpy(gEntity.entities[gEntityCount].title, NPCkind[i].title);
            strcpy(gEntity.entities[gEntityCount].name, NPCkind[i].name);
        }
    } else {
        for (i = 0; i < NPCkindCount; i++) {
            if (NPCkind[i].kind == kind && NPCkind[i].index == index) {
                break;
            }
        }
        if (i < NPCkindCount) {
            LoadEntity(gEntityCount, 255, kind, index);
            strcpy(gEntity.entities[gEntityCount].title, NPCkind[i].title);
            strcpy(gEntity.entities[gEntityCount].name, NPCkind[i].name);
        } else {
            LoadEntity(gEntityCount, 2, kind, index);
        }
        gEntity.entities[gEntityCount].dialogue = NPCkind[i].dialogue;
    }
    gEntity.entities[gEntityCount].type = type;
    SetEnemyStat(gEntityCount, stat, 0);
    tileX = EventPos(x, 0, 0);
    tileY = EventPos(y, 1, 0);
    getGenableRaandomPos(&cumap, gEntityCount, tileX / 20 - 3, tileY / 20 - 3, tileX / 20 + 3, tileY / 20 + 3);
    gEntity.entities[gEntityCount].xy[0] = EventPos(x, 0, 0);
    gEntity.entities[gEntityCount].xy[1] = EventPos(y, 1, 0);
    gEntity.entities[gEntityCount].suppressLoot = 1;
    if (gEntity.entities[gEntityCount].unsignedProbability == 0) {
        gEntity.entities[gEntityCount].unsignedProbability = 100;
    }
    gEntityCount++;
    LoadEntitysImage();
}
