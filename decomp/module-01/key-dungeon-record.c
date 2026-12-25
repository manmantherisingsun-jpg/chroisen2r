#include "../include/image.h"
#include "../include/port-integer.h"
#include "../include/dungeon.h"
#include "../include/menu-state.h"
#include "../include/menu.h"
#include "../include/entity.h"
#include "../include/world-globals.h"
#include "../include/popup.h"
/* Callers and entity leaves below . Callees stay external. */
extern void ClosePopup(void);
extern void SetMapMovewithFade(int map, int a, int b, int c, int fade);
extern void UnSetDungeon(void);
extern void CallPopup(int kind, int first, int second);
extern void SetMenuStateVal(int menu, int depth);
extern void KeyGraperSet(int key);








extern void SetAIState(int slot, int state);

struct EffSetSlot {
    short at0;
    short at2;
    short at4;
    unsigned char at6;
    unsigned char at7;
    unsigned char at8;
    unsigned char at9;
    unsigned char at10;
    unsigned char at11;
};
extern struct EffSetSlot EffSet[20];
extern void DrawEffectSet(int image, int frame, signed char op, int x, int y, int absolute);

extern void Free(void *block);
extern FileAllocation pDialog[50];
extern unsigned char pEventScript[];
extern Image24 I_Illust[3];
extern void ImageFree(Image24 *slot);

extern unsigned char *patterndata;
extern int WINE_ROOT_I(int value);

void KeyDungeonRecord(int key) {
    unsigned char turn;
    if (key != -5) return;
    ClosePopup();
    turn = (unsigned char)((MyDungeon.facing + 2) & 3);
    SetMapMovewithFade(MyDungeon.returnMap, turn, MyDungeon.returnX, MyDungeon.returnY, 5);
    UnSetDungeon();
    nAdViewVal_Dungeon++;
}

void KeyDungeonInfo(int key) {
    if (key == -5) {
        if (PopupState.values[0] == 1) {
            ClosePopup();
            CallPopup(200, 0, 1);
        } else {
            ClosePopup();
        }
        return;
    }
    if (key > -5) {
        if (key > -3) return;
        PopupState.values[0] ^= 1;
        return;
    }
    if (key == -16) ClosePopup();
}

void KeyDungeonDescript(int key) {
    switch (key) {
    case -2:
        MenuState.records[2].selection++;
        break;
    case -1:
        if (MenuState.records[2].selection) MenuState.records[2].selection--;
        break;
    case -16:
    case -5:
        SetMenuStateVal(-1, 1);
        break;
    }
}

void TouchGraperSet(unsigned area) {
    switch (area) {
    case 0:
        PopupState.values[0] = 0;
        KeyGraperSet(-3);
        break;
    case 1:
        PopupState.values[0] = 0;
        KeyGraperSet(-4);
        break;
    case 2:
        PopupState.values[0] = 1;
        KeyGraperSet(-3);
        break;
    case 3:
        PopupState.values[0] = 1;
        KeyGraperSet(-4);
        break;
    case 4:
        PopupState.values[0] = 2;
        KeyGraperSet(-3);
        break;
    case 5:
        PopupState.values[0] = 2;
        KeyGraperSet(-4);
        break;
    case 6:
        if (PopupState.values[0] == 3) KeyGraperSet(-5);
        else PopupState.values[0] = 3;
        break;
    }
}

struct AggroField {
    unsigned char pad[6];
    unsigned short timer;
};

void OperateAggro(int slot) {
    /* Distinct address forms retain the second timer address calculation. */
    struct AggroField *aggro = (struct AggroField *)((intptr_t)gEntity.entities + slot * 0x1104 + 0xff8);
    unsigned short raw = aggro->timer;
    if ((short)raw > 0) aggro->timer = (unsigned short)(raw - 1);
    if ((short)((struct AggroField *)((unsigned char *)&gEntity.entities[slot] + 0xff8))->timer <= 0)
        SetAIState(slot, 0);
}

int IsInHeatArea(int slot, int *box) {
    Entity *entity = &gEntity.entities[slot];
    int x = entity->x;
    int radius = entity->collisionRadius;
    if (x + radius <= box[0]) return 0;
    if (x - radius >= box[1]) return 0;
    int y = entity->y;
    if (y + radius <= box[2]) return 0;
    return y - radius < box[3];
}

int getSkillAttVal(int slot) {
    Entity *entity = &gEntity.entities[slot];
    int column;
    if (entity->type != 13) return 0;
    column = entity->pattern * 3 + (entity->phase & 3);
    return patterndata[column * 55 + entity->selectedAttack + 30];
}

void FreeEvent(void) {
    int index = 0;
    do {
        Free(&pDialog[index]);
        index++;
    } while (index != 50);
    Free(pEventScript);
    ImageFree(&I_Illust[0]);
    ImageFree(&I_Illust[1]);
    ImageFree(&I_Illust[2]);
}

void DrawEffectSets(void) {
    unsigned char *base = (unsigned char *)EffSet;
    unsigned char *cursor = base + 7;
    unsigned char *end = base + 247;
    do {
        signed char age = (signed char)*cursor;
        if (age >= 0)
            DrawEffectSet(*(short *)(cursor - 3), age, 0, *(short *)(cursor - 7), *(short *)(cursor - 5),
                          cursor[1]);
        cursor += 12;
    } while (cursor != end);
}

void CallEffectSetFrame(short kind, short x, short y, unsigned char mode, int age, int extra) {
    int index = 0;
    do {
        if (EffSet[index].at7 > 127) {
            EffSet[index].at4 = kind;
            EffSet[index].at7 = (unsigned char)age;
            EffSet[index].at0 = x;
            EffSet[index].at8 = mode;
            EffSet[index].at2 = y;
            EffSet[index].at10 = (unsigned char)extra;
            return;
        }
        index++;
    } while (index != 20);
}

int GetEffectSetCount(int kind) {
    int count = 0;
    int offset = count;
    do {
        unsigned char *entry = (unsigned char *)EffSet + offset;
        if (*(short *)(entry + 4) == kind && entry[7] <= 127) count = count + 1;
        offset = offset + 12;
    } while (offset != 240);
    return count;
}

void DistanceUp(int x, int y, int *px, int *py, int extra) {
    int dx = x - *px;
    int dy = *py - y;
    int root = WINE_ROOT_I(dx * dx + dy * dy);
    if (!root) return;
    int span = root + 100 * extra;
    *px = (*px - x) * span / root + x;
    *py = (*py - y) * span / root + y;
}
