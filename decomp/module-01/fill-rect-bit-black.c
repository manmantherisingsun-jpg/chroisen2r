#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/frame-buffer.h"
#include "../include/player.h"
/* PLT callers that do not call the leaves in decomp/module-01/cpy-formal-message.c. */
#ifndef C2R_PORT
extern void *memcpy(void *dst, const void *src, unsigned size);
extern void *memset(void *dst, int value, unsigned size);
extern unsigned strlen(const char *text);
extern char *strcpy(char *dst, const char *src);
#endif




extern int GetScreenSizeX(void);
extern int GetScreenSizeY(void);

/* FillRectBitBlack 0x154b8, 76 bytes */
void FillRectBitBlack(int origin_x, int origin_y, int width, int height) {
    void *pixels = offScreenBuffer.buffer->pixels;
    int limit = GetScreenSizeX();
    if (width > limit) width = GetScreenSizeX();
    else width &= ~width >> 31;
    limit = GetScreenSizeY();
    if (height > limit) height = GetScreenSizeY();
    else height &= ~height >> 31;
    memset(pixels, 0, (unsigned)(width * height) << 1);
}

extern char *getNextLine(const char *text, int width, char *line);

/* getLineCount 0x47bfc, 80 bytes */
int getLineCount(const char *text, int width) {
    char line[200];
    int count = 0;
    while (*text) {
        memset(line, 0, 200);
        text = getNextLine(text, width, line);
        count++;
    }
    return count;
}

extern void AddGold(int gold);
extern int GetItCount(const unsigned char *item);
extern int getItemKind(int kind,unsigned number,int count);
extern int GetIdleSlotNum(void);


/* GetItem 0x53878, 88 bytes */
void GetItem(unsigned char *item) {
    unsigned char kind = item[0x104];
    if (kind == 50) {
        AddGold(*(int *)item);
        return;
    }
    if ((unsigned)(kind - 32) <= 1) {
        getItemKind(kind, item[0x106], GetItCount(item));
        return;
    }
    if ((unsigned)(kind - 1) <= 30)
        memcpy(Xion.bytes + GetIdleSlotNum() * 0x114 + 0x30, item, 0x114);
}

extern unsigned char MyFM[];

/* FormalMessage 0x1823c, 92 bytes */
void FormalMessage(const char *first, const char *second, int index, int timer, unsigned char color) {
    unsigned char *slot = MyFM + index * 104;
    slot[0] = (unsigned char)index;
    memset(slot + 4, 0, 50);
    memset(slot + 54, 0, 50);
    strcpy((char *)slot + 4, first);
    strcpy((char *)slot + 54, second);
    slot[1] = (unsigned char)timer;
    slot[3] = color;
}

extern unsigned char DropItem[];
extern void DrawDropItem(int index);

/* DrawDropItems 0x48d84, 96 bytes */
void DrawDropItems(int low, int high) {
    int ids[15];
    int index;
    int count;
    memset(ids, 0, 60);
    count = 0;
    for (index = count; index != 15; ++index) {
        unsigned char *entry = DropItem + index * 54;
        if (entry[46] == 0) continue;
        if (*(unsigned short *)(entry + 2) >= low && *(unsigned short *)(entry + 2) < high)
            ids[count++] = index;
    }
    for (index = 0; index < count; index++) DrawDropItem(ids[index]);
}

extern int IsEquipedItem(int slot);
extern void UnsetEquip(unsigned char *item);

/* ItemOptionCheck 0x50268, 108 bytes */
int ItemOptionCheck(int slot) {
    unsigned char *item = Xion.bytes + slot * 0x114 + 0x30;
    unsigned char kind = item[0x104];
    if ((unsigned)(kind - 1) > 30) return 0;
    if (item[0x105] == 7) {
        if (IsEquipedItem(slot) == 1) UnsetEquip(item);
        memset(item, 0, 0x114);
    }
    if (item[0x107] > 20) {
        if (IsEquipedItem(slot) == 1) UnsetEquip(item);
        memset(item, 0, 0x114);
    }
    return 0;
}
