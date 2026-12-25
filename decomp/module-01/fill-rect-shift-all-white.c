#include "../include/entity-motion.h"
#include "../include/wine-drawing.h"
#include "../include/item-state.h"
#include "../include/menu.h"
#include "../include/entity.h"
#include "../include/player.h"
#include "../include/menu-globals.h"
#include "../include/runtime-globals.h"
/* Small leaves below . Guest declarations for ARM comparison. */
extern int GetScreenSizeX(void), GetScreenSizeY(void);




extern int GetValDECODE(int value, int key);
extern int SetValENCODE(int *slot, int value);





/* FillRectShiftAllWhite 0x15504, 52 bytes */
void FillRectShiftAllWhite(int mode) {
    if (!mode) return;
    short width = (short)GetScreenSizeX();
    short height = (short)GetScreenSizeY();
    ScreenImage *screen = getOffScreen();
    WINE_FillRect(0, 0, width, height, 0xffff, mode, screen);
}

/* DecideEnemyDiectPos 0x1cc38, 34 bytes */
void DecideEnemyDiectPos(int along, int across, int *x, int *y, unsigned direction) {
    switch (direction) {
    case 0:
        *x = along;
        *y = -across;
        break;
    case 1:
        *x = along;
        *y = across;
        break;
    case 2:
        *x = -along;
        *y = across;
        break;
    case 3:
        *x = -along;
        *y = -across;
        break;
    }
}

/* SetNextStatewithVal 0x292d8, 72 bytes */
void SetNextStatewithVal(int menu, int depth, int ticks, int first, int second, int third, int fourth,
                          int fifth, int fade) {
    NextState.ticks = ticks;
    NextState.menu = menu;
    NextStateDepth = depth;
    NextStateVal[0] = first;
    NextStateVal[1] = second;
    NextStateVal[2] = third;
    NextStateVal[3] = fourth;
    NextStateVal[4] = fifth;
    NextStateFadeEffect = fade;
}

/* AddGold 0x17cf0, 68 bytes */
void AddGold(int amount) {
    unsigned sum;
    int next;
    if (amount < 0) return;
    sum = (unsigned)GetValDECODE(Xion.words[0], MyGoldKey) + (unsigned)amount;
    if (sum > 0x773593ffu) next = 0x773593ff;
    else next = GetValDECODE(Xion.words[0], MyGoldKey) + amount;
    MyGoldKey = SetValENCODE(&Xion.words[0], next);
}

/* UseGold 0x17d34, 64 bytes */
void UseGold(int amount) {
    if (amount < 0) return;
    if (GetValDECODE(Xion.words[0], MyGoldKey) - amount < 0) {
        MyGoldKey = SetValENCODE(&Xion.words[0], 0);
        return;
    }
    MyGoldKey = SetValENCODE(&Xion.words[0], GetValDECODE(Xion.words[0], MyGoldKey) - amount);
}

/* GetEntityKindGroup 0x373d4, 72 bytes */
int GetEntityKindGroup(int slot) {
    Entity *entity = &gEntity.entities[slot];
    signed char kind = entity->type;
    switch ((unsigned char)kind) {
    case 0:
        return 1;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
        return 2;
    case 200:
        return 1;
    case 255:
        return 3;
    default:
        return 0;
    }
}

/* GetEntityDirectKind 0x38e34, 64 bytes */
int GetEntityDirectKind(int slot) {
    signed char kind = gEntity.entities[slot].controlQueue[2];
    if ((unsigned char)kind <= 13) {
        if (kind == 0) return 1;
        return 2;
    }
    if ((unsigned char)kind == 200) return 2;
    return (unsigned char)kind == 255 ? 2 : 0;
}

/* getPartNumInCostumeSortTable 0x30a94, 52 bytes */
int getPartNumInCostumeSortTable(int index, int value, int occurrence) {
    EntityKindDataRecord *kind = &gEntityKindData[index];
    int cursor = 0;
    int seen = 0;
    while (cursor < kind->gridCount) {
        if (kind->gridKinds[cursor] == value) {
            if (seen == occurrence) return cursor;
            seen++;
        }
        cursor++;
    }
    return -1;
}

/* AddControlStackEnemy 0x325d4, 52 bytes */
void AddControlStackEnemy(int slot, int value) {
    int index = 0;
    do {
        signed char *entry = &gEntity.entities[slot].controlQueue[index];
        if (*entry == 0) *entry = (signed char)value;
        index++;
    } while (index != 7);
}

/* GetAISubState 0x34be8, 52 bytes */
int GetAISubState(int slot) {
    if (gEntity.entities[slot].aiSubFrame == 0) return 0;
    return gEntity.entities[slot].aiSubState;
}

/* getRelDirect 0x19608, 74 bytes */
int getRelDirect(int x1, int y1, int x2, int y2) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    if (dx > 0) {
        if (dy > dx * 2) return 2;
        if (dy * 2 > dx) return 5;
        if (-(dy * 2) < dx) return 1;
        if (dy > -(dx * 2)) return 4;
        return 0;
    }
    if (dy > -(dx * 2)) return 2;
    if (-(dy * 2) < dx) return 6;
    if (dy * 2 > dx) return 3;
    if (dy > dx * 2) return 7;
    return 0;
}
