#ifdef C2R_PORT
#include <stdlib.h>
#endif

#include "../include/map.h"
#include "../include/entity.h"
#include "../include/world-globals.h"





#ifdef C2R_PORT
extern int GetAIState(int);
#else
extern int GetAIState(int), abs(int);
#endif
extern int MovePosX(Map *,int,short *,short *,int), MovePosY(Map *,int,short *,short *,int);
/* IsMovableEnemy 0x64928, 516 bytes.
   Actor kind and solid flags are read through the unsigned member of each union, matching
   retail's plain byte compares (no sign extension); the negative sentinel is therefore 0xFF. */
int IsMovableEnemy(int x, int y, unsigned direction, int mode) {
    if (mode != 1) {
        int nextX = x;
        int nextY = y;
        int index = 0;
        int distance = 30;
        Entity *entity;
        switch (direction) {
        case 0: nextY--; break;
        case 1: nextX++; break;
        case 2: nextY++; break;
        case 3: nextX--; break;
        }
        for (entity = gEntity.entities; index < gEntityCount; index++, entity++) {
            /* Retail tests the solid byte zero-extended; "active" is the unsigned view of the
               same union byte in EntityPartState. */
            if ((entity->position.x != x || entity->position.y != y) &&
                GetAIState(index) != 50 && entity->active && GetAIState(index) != 3 &&
                GetAIState(index) != 35 && GetAIState(index) != 57) {
                /* Retail retains the larger threshold for later actors after a kind-13 actor.
                   "type" is the unsigned view of signedType; retail compares the raw byte (13, 0xFF). */
                if (entity->type == 13) distance = 50;
                if (mode != 2) {
                    if (mode == 3) {
                        if (abs(nextX-entity->position.x) < distance && abs(nextY-entity->position.y) < distance/2) {
                            switch (direction) {
                            case 0:
                                if (entity->position.y <= nextY) {
                                    if (entity->type == 0xff) return 0;
                                    if (!MovePosY(&cumap,-1,&entity->position.x,&entity->position.y,0)) return 0;
                                }
                                break;
                            case 1:
                                if (entity->position.x >= nextX) {
                                    if (entity->type == 0xff) return 0;
                                    if (!MovePosX(&cumap,1,&entity->position.x,&entity->position.y,0)) return 0;
                                }
                                break;
                            case 2:
                                if (entity->position.y >= nextY) {
                                    if (entity->type == 0xff) return 0;
                                    if (!MovePosY(&cumap,1,&entity->position.x,&entity->position.y,1)) return 0;
                                }
                                break;
                            case 3:
                                if (entity->position.x <= nextX) {
                                    if (entity->type == 0xff) return 0;
                                    if (!MovePosX(&cumap,-1,&entity->position.x,&entity->position.y,1)) return 0;
                                }
                                break;
                            }
                        }
                    } else {
                        if (abs(nextX-entity->position.x) < distance && abs(nextY-entity->position.y) < distance/2) {
                            switch (direction) {
                            case 0: if (entity->position.y <= nextY) return 0; break;
                            case 1: if (entity->position.x >= nextX) return 0; break;
                            case 2: if (entity->position.y >= nextY) return 0; break;
                            case 3: if (entity->position.x <= nextX) return 0; break;
                            }
                        }
                    }
                }
            }
        }
    }
    return 1;
}
