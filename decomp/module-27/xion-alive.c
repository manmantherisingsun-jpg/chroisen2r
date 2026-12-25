#include "../include/entity.h"
#include "../include/player.h"
#include "../include/world-globals.h"





extern void SetAIState(int, int), SetMenuStateVal(int, int);
extern void CallEffectSet(int, int, int, int, int);
extern void SetAniDigit(int number, int x, int y, int kind, int flag);
extern void CallPopup(int kind, int first, int second);
extern void CheckTitleName(unsigned kind, unsigned variant, int amount);
extern int IsHeatableEntity(int), GetEntityDMG(int, int, int);
extern void SetAttack(int, int, int, int);

/* XionAlive 0x95e44, 192 bytes */
void XionAlive(void) {
    SetAIState(0, 0);
    SetMenuStateVal(2, 0);
    gEntity.entities[0].health = gEntity.entities[0].maximumHealth;
    Xion.record.manaResource.current = Xion.record.manaResource.maximum;
    CallEffectSet(81, gEntity.entities[0].x, gEntity.entities[0].y, 0, 1);
    SetAniDigit(gEntity.entities[0].health, gEntity.entities[0].x,
                gEntity.entities[0].y - gEntity.entities[0].height, 0, 3);
    gEntity.entities[0].hitCooldown = 100;
    CheckTitleName(11, -1, 1);
    CallPopup(94, 0, 0);
    int slot;
    for (slot = 1; slot < gEntityCount; slot++) {
        if (IsHeatableEntity(slot)) {
            SetAttack(0, slot, GetEntityDMG(0, 0, 0) / 2, 1);
        }
    }
}

