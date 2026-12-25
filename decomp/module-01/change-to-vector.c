#include "../include/entity.h"
#include "../include/popup.h"
/* More leaves below . Callees stay external. */
extern int WINE_ROOT(int value);
extern int GetAIState(int slot);
extern void KeyPopupSelectCount(int key);







void ChangeToVector(int *x, int *y, int scale) {
    int length = WINE_ROOT(*x * *x + *y * *y);
    if (!length) return;
    *x = *x * scale / length;
    *y = *y * scale / length;
}

int IsHeatableEntity(int slot) {
    unsigned char kind;
    if (GetAIState(slot) == 3) return 0;
    if (GetAIState(slot) == 35) return 0;
    if (GetAIState(slot) == 50) return 0;
    kind = gEntity.entities[slot].type;
    if (kind == 200) return 0;
    return kind != 255;
}

void TouchPopupSelectCount(unsigned touch) {
    switch (touch) {
    case 0:
        PopupState.values[1] = 1;
        KeyPopupSelectCount(-1);
        break;
    case 1:
        PopupState.values[1] = 1;
        KeyPopupSelectCount(-2);
        break;
    case 2:
        PopupState.values[1] = 0;
        KeyPopupSelectCount(-1);
        break;
    case 3:
        PopupState.values[1] = 0;
        KeyPopupSelectCount(-2);
        break;
    }
}

void CallPopup(int kind, int first, int second) {
    int index = 0;
    unsigned char empty;
    do {
        empty = gPopup[index];
        if (empty == 0) {
            gPopup[index] = (unsigned char)kind;
            PopupState.values[index * 2] = first;
            PopupState.values[index * 2 + 1] = second;
            PopupReadyFrame[index] = empty;
            PopupFrame.value = empty;
            return;
        }
        index++;
    } while (index != 5);
}

void DecideCrossDirect(int slot, int x, int y) {
    Entity *entity = &gEntity.entities[slot];
    short across = entity->x;
    short along = entity->y;
    int direction;
    if (x < across) direction = y < along ? 3 : 2;
    else direction = y < along ? 0 : 1;
    entity->facing = (unsigned char)direction;
}
