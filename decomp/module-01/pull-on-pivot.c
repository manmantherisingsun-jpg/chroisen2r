#include "../include/frame-buffer.h"
#include "../include/effects.h"
#include "../include/map.h"
#include "../include/selected-items.h"
#include "../include/menu-state.h"
#include "../include/input-state.h"
#include "../include/entity.h"
#include "../include/player.h"
#include "../include/runtime-globals.h"
/* Entity and menu leaves below . Callees stay external. */
/* The target addresses the position as entity + 0xfe8 plus a 4-byte index,
   and entity + 0xfea plus 4 for y. */





extern int IsMovable(Map *map, int x, int y);
extern void ChangeToVector(int *x, int *y, int scale);
extern int DistanceCheck(int x1, int y1, int x2, int y2);
extern int MovePosX(Map *map, int delta, short *x, short *y, int mode);
extern int MovePosY(Map *map, int delta, short *x, short *y, int mode);
extern int EnemyMove(int slot, int heading, int facing);
extern int IsHeatableEntity(int slot);
extern void SetAIState(int slot, int state);
extern int WINE_RAND(int span);
extern int GetItemCount(int kind, int index);
extern void CallPopup(int kind, int first, int second);
extern int GetMenuStateVal(int slot);
extern int SaveData(int slot);
extern void LoadSelectedItemIcon(Item **items, int count);
extern void LoadItemIcon(unsigned char *dest, int kind, int frame);
extern void CheckTitleName(unsigned kind, unsigned variant, int amount);
extern void QuestValCheck_ETC(int kind);
extern void FrameGoCursor(void);
extern void WINE_DrawImage24alpha(unsigned char *image, unsigned x, unsigned y, int pivotX,
                                  int pivotY, int zeroA, int zeroB, int zeroC, int mode,
                                  unsigned frame, ScreenImage *screen);





extern struct {
    unsigned short x;
    unsigned short y;
    unsigned short frame;
} Cursor;
extern unsigned char I_Default24[];





void PullEntityOnPivot(int slot, int pivotX, int pivotY, int scale) {
    Entity *entity = &gEntity.entities[slot];
    int vx = entity->x - pivotX;
    int vy = entity->y - pivotY;
    ChangeToVector(&vx, &vy, scale);
    entity->unsignedVelocity[0] = (unsigned short)(entity->unsignedVelocity[0] + vx);
    entity->unsignedVelocity[1] = (unsigned short)(entity->unsignedVelocity[1] + vy);
}

void getAttackRange(int slot, unsigned short *reach, unsigned short *span) {
    Entity *entity = &gEntity.entities[slot];
    int index = entity->kind * 15 + entity->selectedAttack;
    *reach = EnemyKindData[index * 2 + 10];
    *span = EnemyKindData[index * 2 + 11];
    if (*reach == 255) *reach = 0;
}

/* Slice strides retain separate position bases and the +4 signed loads. */
struct PosX { short pad[2], value, tail; };
struct PosY { short pad[2], value; };
int IsDontMoveEntity(int slot) {
    if (IsMovable(&cumap, ((struct PosX *)&gEntity.entities[slot])[509].value, ((struct PosY *)&gEntity.entities[slot])[679].value + 1) == 1) return 0;
    if (IsMovable(&cumap, ((struct PosX *)&gEntity.entities[slot])[509].value, ((struct PosY *)&gEntity.entities[slot])[679].value - 1) == 1) return 0;
    if (IsMovable(&cumap, ((struct PosX *)&gEntity.entities[slot])[509].value + 1, ((struct PosY *)&gEntity.entities[slot])[679].value) == 1) return 0;
    if (IsMovable(&cumap, ((struct PosX *)&gEntity.entities[slot])[509].value - 1, ((struct PosY *)&gEntity.entities[slot])[679].value) == 1) return 0;
    return IsMovable(&cumap, ((struct PosX *)&gEntity.entities[slot])[509].value, ((struct PosY *)&gEntity.entities[slot])[679].value) != 1;
}

void SetfusionEnd(void) {
    int menu;
    unsigned char kind;
    SaveData(SelectedSaveSlot);
    LoadSelectedItemIcon(pSelectedItem.items, 1);
    menu = GetMenuStateVal(2);
    {
        struct FusionRow {
            unsigned char gap[5];
            unsigned char icon;
        };
        unsigned char *base = Xion.bytes;
        unsigned char *row = base + menu;
        row += 0x87f8;
        kind = ((struct FusionRow *)row)->icon;
    }
    menu = GetMenuStateVal(2);
    LoadItemIcon(Xion.bytes + 0x30, kind, 25 * menu);
    CheckTitleName(10, -1, 1);
    QuestValCheck_ETC(4);
}

void SetAISubState(int slot, int state, int x, int y) {
    Entity *entity;
    if (!IsHeatableEntity(slot) && state) return;
    entity = &gEntity.entities[slot];
    if (entity->aiSubState == 19 && state) return;
    entity->aiSubState = (unsigned char)state;
    entity->target.x = (unsigned short)x;
    entity->target.y = (unsigned short)y;
    if (state == 1 || state == 19 || state == 2 || state == 6 || state == 14) SetAIState(slot, 0);
}

void DrawCursor(void) {
    unsigned char *image = I_Default24;
    unsigned x;
    unsigned y;
    int pivotX;
    unsigned frame;
    int pivotY;
    ScreenImage *screen;
    FrameGoCursor();
    x = Cursor.x;
    y = Cursor.y;
    pivotX = *(short *)(image + 0x158);
    frame = Cursor.frame;
    pivotY = *(short *)(image + 0x15a);
    screen = getOffScreen();
    WINE_DrawImage24alpha(image + 0x150, x, y, pivotX, pivotY, 0, 0, 0, 32, frame, screen);
}

int EnemyTrace(int slot) {
    Entity *entity = &gEntity.entities[slot];
    if (entity->route[0].coordinates.x == -1) return 1;
    if (!EnemyMove(slot, (unsigned short)entity->route[0].coordinates.x, entity->route[0].coordinates.y)) return 0;
    entity->route[0] = entity->route[1];
    entity->route[1] = entity->route[2];
    entity->route[2] = entity->route[3];
    entity->route[3] = entity->route[4];
    entity->routeHalves[8] = entity->routeHalves[10];
    return entity->route[0].coordinates.x == -1;
}

int getEnemyAttackKind(int slot) {
    Entity *entity = &gEntity.entities[slot];
    unsigned char kind = entity->type;
    int choice;
    if (kind == 2) {
        choice = WINE_RAND(3) == 0 ? 1 : 0;
    } else if (kind == 200) {
        if (entity->kind == 37) choice = 0;
        else choice = WINE_RAND(1) == 1 ? 1 : 0;
    } else if (kind == 3) {
        choice = WINE_RAND(1) == 0 ? 0 : 1;
    } else {
        int roll = WINE_RAND(2);
        if (!roll) choice = 0;
        else if (roll == 1) choice = 1;
        else choice = 2;
    }
    return entity->attackChoices[choice];
}

void PullOnPivot(int x, int y, short *px, short *py, int scale) {
    int distance = DistanceCheck(x, y, *px, *py);
    int mode = 1;
    if (distance <= 29) return;
    MovePosX(&cumap, scale * (x - *px) / distance, px, py, mode);
    MovePosY(&cumap, scale * (y - *py) / distance, px, py, mode);
}

int CallEffectSet(int kind, int x, int y, int mode, int extra) {
    int index = 0;
    do {
        if (EffSet.records[index].frame > 127) {
            EffSet.records[index].kind = (short)kind;
            if (CantDoubleKey == 1 && GetMenuStateVal(0) == 2) EffSet.records[index].frame = 255;
            else EffSet.records[index].frame = 0;
            EffSet.records[index].x = (short)x;
            EffSet.records[index].y = (short)y;
            EffSet.records[index].mode = (unsigned char)mode;
            if (extra == 255) {
                EffSet.records[index].repeat = 255;
            } else {
                if (extra <= 1) extra = 0;
                else extra = (unsigned char)(extra - 1);
                EffSet.records[index].repeat = extra;
            }
            return index;
        }
        index++;
    } while (index != 20);
    return -1;
}
