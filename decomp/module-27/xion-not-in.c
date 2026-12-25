#include "../include/map.h"
#include "../include/entity.h"
#include "../include/player.h"
#include "../include/world-globals.h"
/* Character lifecycle: original ELF symbols below, called by stat and death menus. */



extern int getItemCostumKind(int), getItemEquipKind(int), IsHeatableEntity(int);
extern void SetXionBaseCostume(void *, int), SetCostumeData(int, int), LoadEntitysImage(void);
extern void LoadEquipIcon(void), UpdateCharacterData(void), SetCompareXion(int);
extern void SetAIState(int, int), SetMenuStateVal(int, int), CallEffectSet(int,int,int,int,int);
extern void CallPopup(int kind, int first, int second);
extern void CheckTitleName(unsigned kind, unsigned variant, int amount);
extern void SetAniDigit(int number, int x, int y, int kind, int flag);
extern int GetEntityDMG(int,int,int);
extern void SetAttack(int,int,int,int);

extern void MovePosX(void *, int, short *, short *, int), MovePosY(void *, int, short *, short *, int);
#define HALF(offset) (*(unsigned short *)(Xion.bytes + (offset)))

/* SetXionStatFirst (0x337ac): retain separate job arms and their store order. */
int SetXionStatFirst(int job) {
    switch (job / 3) {
    case 0:
        HALF(0x8746) = 5;
        HALF(0x8748) = 1;
        HALF(0x874a) = 1;
        HALF(0x874c) = 3;
        HALF(0x874e) = 3;
        break;
    case 1:
        HALF(0x8748) = 1;
        HALF(0x874a) = 4;
        HALF(0x8746) = 3;
        HALF(0x874e) = 3;
        HALF(0x874c) = 2;
        break;
    case 2:
        HALF(0x8746) = 3;
        HALF(0x8748) = 2;
        HALF(0x874a) = 3;
        HALF(0x874c) = 3;
        HALF(0x874e) = 2;
        break;
    case 3:
        HALF(0x8746) = 1;
        HALF(0x874a) = 1;
        HALF(0x874c) = 2;
        HALF(0x8748) = 6;
        HALF(0x874e) = 3;
        break;
    }
    return HALF(0x8746) + HALF(0x8748) + HALF(0x874a) + HALF(0x874c) + HALF(0x874e);
}

/* XionNotIn (0x94024), called when the player needs to leave an occupied tile. */
void XionNotIn(void) {
    gEntity.entities[0].facing = (gEntity.entities[0].facing + 2) % 4;
    switch (gEntity.entities[0].facing) {
    case 0:
        MovePosY(&cumap, -50, &gEntity.entities[0].x, &gEntity.entities[0].y, 3);
        break;
    case 1:
        MovePosX(&cumap, 50, &gEntity.entities[0].x, &gEntity.entities[0].y, 3);
        break;
    case 2:
        MovePosY(&cumap, 50, &gEntity.entities[0].x, &gEntity.entities[0].y, 3);
        break;
    case 3:
        MovePosX(&cumap, -50, &gEntity.entities[0].x, &gEntity.entities[0].y, 3);
        break;
    }
    SetAIState(0, 0);
}
