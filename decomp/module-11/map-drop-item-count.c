#include "../include/item-banks.h"
#include "../include/map.h"
#include "../include/options.h"
#include "../include/image.h"
#include "../include/player.h"
#include "../include/menu-globals.h"

/* New leaves in ..0x70000. Layouts follow the Thumb bodies. */
extern unsigned char DropItem[];

/* Direct record subscripts keep the target's in-loop index * 0x114 multiply;
   a pointer walk lets ivopts strength-reduce the address instead. */


extern unsigned char TempSavedItem[];

extern Image24 I_OBJ[];

extern unsigned char *ptitleval;
extern int tempsaveditemcount;
extern int GetItCount(const unsigned char *item);
extern void SetItCount(const unsigned char *item, int count);
extern void CallPopup(int kind, int first, int second);


extern void ImageFree(Image24 *image);




extern Image24 I_MapUI[];

int MapDropItemCount(int kind, int item) {
    unsigned char *drops = DropItem;
    int count = 0;
    int offset = 0;
    while (offset != 15 * 54) {
        unsigned char *entry = drops + offset;
        unsigned char slot = entry[46];
        if (slot == kind) {
            int diff = (int)entry[48] - item;
            count += diff == 0;
        }
        offset += 54;
    }
    return count;
}

int IsMovableSmallBlock(int x, int y) {
    int result = 1;
    unsigned width = cumap.width;
    if (x >= (int)(width << 1)) return result;
    if (y >= (int)(cumap.height << 1)) return result;
    if (x < 0 || y < 0) return result;
    {
        int index = y * (int)width;
        index <<= 1;
        index += x;
        return result & (cumap.collision[index >> 3] >> (index & 7));
    }
}

void AddEffectSet(int x, int y, int kind, int flag) {
    if (flag) return;
    cumap.effects[cumap.effectCount].x = (unsigned short)x;
    cumap.effects[cumap.effectCount].y = (unsigned short)y;
    cumap.effects[cumap.effectCount].frame = 14;
    cumap.effects[cumap.effectCount].kind = (unsigned char)kind;
    cumap.effectCount++;
}

void FreeMapUI(void) {
    int index = 0;
    do {
        ImageFree(&I_MapUI24[index]);
        index++;
    } while (index != 8);
    ImageFree(&I_MapUI[0]);
    ImageFree(&I_MapUI[1]);
    ImageFree(&I_MapUI[2]);
}

struct TempKindRow {
    unsigned char gap[4];
    unsigned char kind;
    unsigned char pad;
    unsigned char number;
};

int SetTempSavedItem(int kind, int number, int count) {
    int result = 0;
    int saved = tempsaveditemcount;
    if (saved <= 8) {
        unsigned char *item = TempSavedItem + saved * (0x8a << 1);
        unsigned char *row = item + 1;
        row += 255;
        ((struct TempKindRow *)row)->kind = (unsigned char)kind;
        ((struct TempKindRow *)row)->number = (unsigned char)number;
        SetItCount(item, count);
        tempsaveditemcount = tempsaveditemcount + 1;
        CallPopup(146, result, result);
        result = 1;
    }
    return result;
}

int getOBJBottomPos(Map *map, int index) {
    int slot = index * 6;
    unsigned kind = cumap.objectBytes[slot];
    Image24 *image = &I_OBJ[kind];
    int bottom = image->height;
    unsigned char *object = map->objectBytes + slot;
    int y = *(short *)(object + 4);
    signed char *adjust = map->heightAdjust;
    return bottom + y - adjust[index];
}

int findExInven(unsigned kind, unsigned number) {
    unsigned char *option = MyOption.bytes + 147;
    int index = 0;
    while (index < option[0] * 25) {
        if (ExinvenData.records[index].kind == kind && ExinvenData.records[index].number == number
            && GetItCount((unsigned char *)&ExinvenData.records[index]) <= 98)
            return index;
        index += 1;
    }
    return -1;
}

int getTitleNameLevel(unsigned title) {
    int level = 0;
    int index = 0;
    unsigned char *row = ptitleval;
    unsigned offset = (title + 0x4384) << 1;
    while (index < TitleCount) {
        if (row[0] == title) {
            unsigned have = *(unsigned short *)(row + 2);
            unsigned need = *(unsigned short *)(Xion.bytes + offset);
            if (have > need) break;
            level += 1;
        }
        index += 1;
        row += 8;
    }
    return level;
}
