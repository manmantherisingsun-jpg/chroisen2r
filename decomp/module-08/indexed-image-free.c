#include "../include/item-banks.h"
#include "../include/world-map.h"
#include "../include/map.h"
#include "../include/options.h"
#include "../include/geometry.h"
#include "../include/player.h"
#include "../include/frame-buffer.h"
extern void SetAchieve(int id);

extern int IsExistItem(const unsigned char *item);
extern void *MC_knlFree(void *block);
extern int GetMenuStateDepth(void);
extern int GetMenuStateVal(int depth);
extern void KeyExInven(int key);
extern void TouchMyInven(int area);
extern void TouchExInven2(int area);
extern int GetScreenSizeX(void);
extern int GetScreenSizeY(void);
extern int GetItCount(const unsigned char *item);


#include "../include/image.h"

extern Image24 I_BG[];

extern void WINE_DrawImageFastest(Image24 *image, int x, int y, int mode, void *screen);








void CheckAchieve(int kind, int value) {
    if (kind == 0) {
        if (value <= 9) return;
        SetAchieve(kind);
        if (value <= 19) return;
        SetAchieve(1);
        if (value <= 49) return;
        SetAchieve(2);
        if (value <= 99) return;
        SetAchieve(3);
        if (value <= 199) return;
        SetAchieve(4);
        if (value > 299) {
            __asm__ volatile("" ::: "memory");
            SetAchieve(5);
        }
        return;
    }
    if (kind == 1) {
        if (value == 0) {
            unsigned char flag = Xion.bytes[0x8804];
            if (flag == 1) {
                SetAchieve(6);
                return;
            }
            if (flag != 2) return;
            SetAchieve(6);
            SetAchieve(7);
            return;
        }
        if (value == 1) {
            SetAchieve(8);
            return;
        }
        if (value != 2) return;
        SetAchieve(9);
        return;
    }
    if (kind != 2) return;
    if (value <= 9) return;
    SetAchieve(10);
    if (value <= 14) return;
    SetAchieve(11);
    if (value <= 17) return;
    SetAchieve(12);
    if (value == 18) return;
    SetAchieve(13);
}

void IndexedImageFree(PartImage *image) {
    if (image->frames != 0) {
        int index = 0;
        for (;;) {
            unsigned char count = image->partCount;
            void **frames = image->frames;
            if (index >= count) break;
            {
                void *frame = frames[index];
                if (frame != 0) MC_knlFree(frame);
            }
            frames = image->frames;
            frames[index] = 0;
            index = index + 1;
        }
        MC_knlFree(image->frames);
    }
    if (image->palette != 0) MC_knlFree(image->palette);
    if (image->widths != 0) MC_knlFree(image->widths);
    if (image->heights != 0) MC_knlFree(image->heights);
    image->palette = 0;
    image->widths = 0;
    image->heights = 0;
}

int GetIdleSlotCount(void) {
    int count = 0;
    int group = 0;
    do {
        int slot = 0;
        int base = group * 25;
        unsigned char limit = Xion.bytes[0x87fd + group];
        while (slot < limit) {
            unsigned char *item = Xion.bytes + 0x30;
            item += (base + slot) * 0x114;
            count += IsExistItem(item) == 0;
            slot++;
        }
        group++;
    } while (group != 5);
    return count;
}

int GetIdleSlotNum(void) {
    int group = 0;
    int found;
    do {
        int slot = 0;
        int base = group * 25;
        while (slot < Xion.bytes[0x87fd + group]) {
            if (IsExistItem(Xion.bytes + 0x30 + (base + slot) * 0x114) == 0) {
                found = base + slot;
                goto done;
            }
            slot++;
        }
        group++;
    } while (group != 5);
    found = -1;
done:
    return found;
}

void TouchExInven(int area) {
    int depth = GetMenuStateDepth();
    int key;
    if (depth == 2) {
        if (area == GetMenuStateVal(depth)) key = 5;
        else key = 3;
        KeyExInven(-key);
        return;
    }
    if (depth < 2 || depth > 4) return;
    if (GetMenuStateVal(2) == 0) TouchMyInven(area);
    else TouchExInven2(area);
}

void SetSubWayMapLimit(void) {
    int y, x, product, screen, limit;
    if (WMap.scrollY < -20) WMap.scrollY = -20;
    y = WMap.scrollY;
    product = (int)WMap.rows * WMap.cellHeight;
    screen = GetScreenSizeY();
    limit = product - screen + 30;
    if (y > limit) WMap.scrollY = (int)WMap.rows * WMap.cellHeight - GetScreenSizeY() + 30;
    x = WMap.scrollX;
    product = (int)WMap.columns * WMap.cellWidth;
    screen = GetScreenSizeX();
    limit = product - screen + 70;
    if (x > limit) WMap.scrollX = (int)WMap.columns * WMap.cellWidth - GetScreenSizeX() + 70;
    if (WMap.scrollX < -130) WMap.scrollX = -130;
}

void DrawMapBG(Map *map, int x, int y) {
    unsigned tile = map->tiles[x + (int)map->width * y];
    Image24 *image = &I_BG[tile];
    int dx = x * 20 - RelPos.values[0];
    int dy = y * 20 - RelPos.values[1];
    void *screen = getOffScreen();
    WINE_DrawImageFastest(image, dx, dy, 0, screen);
}

int GetItemCount(unsigned kind, unsigned number) {
    int total = 0;
    int group = 0;
    do {
        int slot = 0;
        unsigned char *item = Xion.bytes + 0x30 + group * 0x114 * 25;
        unsigned char limit = Xion.bytes[0x87fd + group];
        while (slot < limit) {
            if (item[0x104] == kind && item[0x106] == number) total += GetItCount(item);
            item += 0x114;
            slot++;
        }
        group++;
    } while (group != 5);
    return total;
}

int GetItemCountInExInven(unsigned kind, unsigned number) {
    int total = 0;
    int bag = 0;
    int bags = MyOption.bytes[147];
    while (bag < bags) {
        unsigned char *item = &ExinvenData.records[bag * 25].kind;
        int left = 25;
        do {
            if (item[0] == kind && item[2] == number) total += *(signed char *)(item + 12);
            item += 0x114;
            left--;
        } while (left != 0);
        bag++;
    }
    return total;
}
