#include "../include/map.h"
#include "../include/popup.h"
/* Leaves in ..0x70000. Guest layouts follow the Thumb bodies. */

extern void KeySendItem(int key);
extern void KeySendGold(int key);
extern int GetItCount(const unsigned char *item);
extern void SetItCount(const unsigned char *item, int count);
extern void GetTempSavedItem(void);
void TouchSendItem(int area) {
    if (PopupState.values[0] == 0) {
        if (area <= 9) KeySendItem(area + 48);
        else if (area == 10) KeySendItem(-16);
    } else {
        int next = area + 1;
        if (next == PopupState.values[0]) KeySendItem(-5);
        else PopupState.values[0] = next;
    }
}

void TouchSendGold(int area) {
    if (PopupState.values[0] <= 1) {
        if (area <= 9) KeySendGold(area + 48);
        else if (area == 10) KeySendGold(-16);
    } else {
        int next = area + 2;
        if (next == PopupState.values[0]) KeySendGold(-5);
        else PopupState.values[0] = next;
    }
}

void TrashItem(unsigned char *item, int count) {
    unsigned char *kind = item + 255;
    if (kind[5] <= 31) kind[5] = 0;
    else if (GetItCount(item) >= count) {
        SetItCount(item, GetItCount(item) - count);
        if (GetItCount(item) == 0) kind[5] = 0;
    }
    GetTempSavedItem();
}

int GetLevelDes(const unsigned char *item) {
    const unsigned char *row = item + 255;
    unsigned first = row[9];
    unsigned second;
    unsigned third;
    int sum = 0;
    if (first == 12) sum = row[12];
    second = row[10];
    if (second == 12) sum += row[13];
    third = row[11];
    if (third == 12) sum += row[14];
    if (first == 21) sum <<= 1;
    if (second == 21) sum <<= 1;
    if (third == 21) sum <<= 1;
    if (row[15] == 12) sum += row[16];
    return sum;
}

/* is8Drect */
int is8Drect(unsigned direction, unsigned otherDirection) {
    int result = 0;
    if (direction == otherDirection) return 1;
    switch (direction) {
    case 0:
        if (otherDirection == 4) result = 1;
        else result = otherDirection == 7;
        break;
    case 1: result = otherDirection - 4 <= 1; break;
    case 2: result = otherDirection - 5 <= 1; break;
    case 3: result = otherDirection - 6 <= 1; break;
    }
    return result;
}

int IsMovable(Map *map, int x, int y) {
    int width = map->width;
    int span;
    int col;
    int row;
    unsigned char *bits;
    unsigned char block;
    if (x >= width * 20) return 0;
    if (y >= (int)map->height * 20) return 0;
    if (x < 0 || y < 0) return 0;
    col = y / 10;
    row = x / 10;
    bits = map->collision;
    span = (col * width) << 1;
    block = bits[(span + row) >> 3];
    block = (unsigned char)(block >> ((span + row) & 7));
    return 1 & ~block;
}
