#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/drop-spawn.h"
#include "../include/map.h"

/* 54-byte drop pool record: position, life timer, name, kind/number/grade.
   Both original callers pass a stack object with this layout. */
struct DropRecord {
    unsigned short x;
    unsigned short y;
    unsigned short timer;
    unsigned char name[40];
    unsigned char kind;
    unsigned char unk_2f;
    unsigned char number;
    unsigned char grade;
    unsigned char unk_32[4];
};

#ifndef C2R_PORT
extern void * memcpy(void * dst, const void * src, unsigned size);
#endif

extern struct DropRecord DropItem[15];

extern int WINE_RAND(int limit);

void AddDropItem(struct DropSpawnRecord * item, int x, int y) {
    int index = 0;
    int limit;
    int scaled;
    if (x <= 9) x = 10;
    scaled = cumap.width;
    scaled *= 20;
    limit = scaled - 9;
    if (limit <= x) x = scaled - 10;
    if (y <= 9) y = 10;
    scaled = cumap.height;
    scaled *= 20;
    limit = scaled - 9;
    if (limit <= y) y = scaled - 10;
    do {
        if (DropItem[index].kind == 0) {
            DropItem[index].kind = item->kind;
            DropItem[index].grade = item->grade;
            DropItem[index].number = item->number;
            memcpy(DropItem[index].name, item->name, 40);
            DropItem[index].timer = (unsigned short)(500 - WINE_RAND(10));
            DropItem[index].x = (unsigned short) x;
            DropItem[index].y = (unsigned short) y;
            return;
        }
        index++;
    } while (index != 15);
}
