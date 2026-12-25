#include "../include/map.h"
#include "../include/allocation-pointer-api.h"
#include "../include/buff.h"
#include "../include/item-tables.h"
#include "../include/frame-buffer.h"
#include "../include/file-state.h"
#include "../include/menu.h"
#include "../include/geometry.h"
#include "../include/file.h"
#include "../include/image.h"
#include "../include/entity.h"
#include "../include/player.h"
#include "../include/popup.h"
#include "../include/menu-globals.h"
#include "../include/network-globals.h"
/* Small leaves in ..0x70000. Guest types exist to match the
   original Thumb bodies; they are not a host ABI. */
extern void MakePacket(int arg, int kind);
extern void ClosePopup(void);
extern void TextDraw(int text, int x, int y, int color, int outline, int scale, int align);
extern void MC_netSocketClose(int fd);
extern void MC_netClose(void);
extern void MC_knlFree(void *block);
extern void *MC_knlAlloc(int size);
extern void KeyUpgradeItem2(int key);
extern void KeyShortCut(int key);
extern void SetMenuStateVal(int value, int slot);
extern void FreeMainUI(void);
extern void KeyCellAuctionSetGold(int key);
extern void KeyChroItemBuy(int key);
extern void KeyMoveDungeon(int key);
extern void TextDraw_OL(int text, int x, int y, int color, int outline, int a, int b, int c);
extern void SetMapMovewithFade(int map, int a, int b, int c, int fade);
extern void KeyUseBag(int key);
extern void KeyMainMenuQuest(int key);
extern void KeySendItem(int key);
extern void KeySendGold(int key);
extern int GetTouchArea(int x, int y);
extern int getSubQuestCount(void);
extern int GetItCount(const unsigned char *item);
extern int GetItemKindCount(int kind);
extern int GetItemSlotNum(int kind, int number);
extern void setAlpha(int value);

extern int nNetRequestDelay[4];
extern FileAllocation pTitleStr;






extern unsigned char Ani12[];






extern unsigned char *ptitleval;




extern Image24 I_Info, I_Infobg, I_SHORTCUT[];


int png_read_int(const unsigned char *data, int offset);
int GetMagicGiveCount(const unsigned char *item);
void Free(FileAllocation *block);
void ImageFree(Image24 *image);
void MakePacketSmart(int arg) { MakePacket(arg, 1); }
int png_get_PLTE_count(const unsigned char *data, int offset) { return png_read_int(data, offset) / 3; }
void NetRequestDelay(int a, int b, int c, int d) {
    nNetRequestDelay[0] = a;
    nNetRequestDelay[1] = b;
    nNetRequestDelay[2] = c;
    nNetRequestDelay[3] = d;
}
void KeyChroItemGet(int key) {
    if (key + 16 == 0 || key + 5 == 0) ClosePopup();
}
void FreeTitleNameStr(void) { Free(&pTitleStr); }
void closeSocket(void) {
    MC_netSocketClose(sockFD);
    MC_netClose();
}
void FreePackedImage(Image24 *images, int count) {
    int index = 0;
    while (index < count) {
        ImageFree(images + index);
        index++;
    }
}
void FileClose(void) {
    if (FilePoint.allocation) {
        MC_knlFree(FilePoint.allocation);
        FilePoint.allocation = 0;
    }
}
void FreeInfo(void) {
    ImageFree(&I_Info);
    ImageFree(&I_Infobg);
}
void FreeImageChroShop(void) {
    int index = 0;
    do {
        ImageFree(&I_Chroshop24[index]);
        index++;
    } while (index != 8);
}
void TouchUpgradeItem2(int area) {
    if (area == PopupState.values[0]) KeyUpgradeItem2(-5);
    else PopupState.values[0] = area;
}
void FreeShortCutIcon(void) {
    int index = 0;
    do {
        ImageFree(&I_SHORTCUT[index]);
        index++;
    } while (index != 10);
}
void TouchShortCut(unsigned area) {
    area -= 6;
    if (area <= 11) {
        PopupState.values[0] = area;
        KeyShortCut(-5);
    }
}
void EndNpcMenu(void) {
    SetMenuStateVal(2, 0);
    FreeMainUI();
    MenuState.records[0].frame = 6;
}
int GetMagicGiveGold(const unsigned char *item, int socket) {
    const unsigned char *row = item + 255;
    int grade = row[6];
    int level = *(const unsigned short *)(item + 18);
    int squared = grade;
    squared *= grade;
    level = squared * level;
    level = GetMagicGiveCount(item) * level;
    level *= 9;
    socket += 1;
    return level * socket;
}
void TouchCellAuctionSetGold(unsigned area) {
    int key;
    if (area <= 9) key = (int)area + 48;
    else {
        if (area == 10) key = 16;
        else if (area == 11) key = 5;
        else return;
        key = -key;
    }
    KeyCellAuctionSetGold(key);
}
ScreenImage *getOffScreen(void) {
    return SelectedSceenberffer.value == 1 ? &pOffScreenBuffer_Scoped : &pOffScreenBuffer;
}
void *getOBJ(const Map *map, int index, int kind) {
    if (kind == 0) return (unsigned char *)map->effects + index * 6;
    if (kind == 1) return map->objectBytes + index * 6;
    if (kind == 2) return map->foreground.data + index * 6;
    return 0;
}
int IsExistItem(const unsigned char *item) {
    unsigned kind = item[0x104];
    int result = 0;
    if (kind == 50) result = 1;
    else if (kind - 1 <= 33) {
        result = 1;
        if (kind > 31) result = GetItCount(item) > 0;
    }
    return result;
}
int IsBuffRun(unsigned kind) {
    int index = 0;
    do {
        if (Buff.records[index].remaining != 0 && Buff.records[index].kinds[0] == kind) return 1;
        index++;
    } while (index != 6);
    return 0;
}
void TouchMainMenuQuest(int x, int y) {
    int area = GetTouchArea(x, y);
    unsigned slot = (unsigned)area - 6;
    if (slot <= 7) {
        if (getSubQuestCount() >= (int)slot) SetMenuStateVal((int)slot, 2);
    } else if (area == 14) KeyMainMenuQuest(35);
}
int getShortCutItemCoolTimekind(int slot) {
    unsigned char *row = Xion.bytes;
    unsigned offset;
    int index = GetItemSlotNum(32, ShortCutInfoNumber[slot]);
    offset = (unsigned)index * 0x114;
    row = row + offset;
    return *(unsigned short *)(row + 0x3a);
}
void UnLoadShortCutImages(void) {
    int slot = 0;
    do {
        ImageFree(I_SHORTCUT + slot);
        ShortCutInfoKind[slot] = 0;
        slot++;
    } while (slot != 10);
}
int png_get_PLTE_pos(const unsigned char *data) {
    int pos = 8;
    while (data[pos + 4] != 80 || data[pos + 5] != 76 ||
           data[pos + 6] != 84 || data[pos + 7] != 69)
        pos += png_read_int(data, pos) + 12;
    return pos;
}
void DrawEmoEvent(int unused0, int unused1, unsigned frame, unsigned tick) {
    frame -= 1;
    if (frame <= 10) {
        unsigned value = Ani12[tick % 12];
        setAlpha(((value << 27) + (255u << 24)) >> 24);
        setAlpha(255);
    }
    (void)unused0;
    (void)unused1;
}
int getFormalEquationVal(int level, int power, int base, int scale) {
    int numerator;
    int denominator;
    int step;
    int product;
    if (power == 0) return base + level * scale;
    if (power != 100) {
        denominator = 1;
        numerator = denominator;
        step = 0;
        level += 10;
        while (step < power) {
            numerator *= level;
            denominator *= 10;
            step++;
        }
        product = scale;
        product *= numerator;
        return base + product / denominator;
    }
    return base - level * scale;
}
void Alloc(int size, FileAllocation *block) {
    void *allocated;
    if (size) {
        allocated = MC_knlAlloc(size + 10);
        block->allocation = allocated;
        UsedMemory = size + UsedMemory;
        if (allocated) {
            block->size = size;
            block->data = getDPtr(allocated);
        }
    }
}
int NetCoreItemCheck(const unsigned char *item) {
    unsigned kind = item[0];
    if (kind == 50) return 1;
    if (kind - 1 > 32) return 0;
    return GetItemKindCount((int)kind) >= item[3];
}
void TouchChroItemBuy(unsigned area) {
    if (area <= 1) {
        if (PopupState.values[0] == (int)area) KeyChroItemBuy(-5);
        else PopupState.values[0] = (int)area;
    }
}
void TouchMoveDungeon(unsigned area) {
    if (area <= 5) {
        PopupState.values[0] = (int)area + PopupState.values[1] * 2;
        KeyMoveDungeon(-5);
    }
}
void FreeMap(Map *map) {
    Free(&map->exits);
    Free(&map->tileAllocation);
    Free(&map->effectAllocation);
    Free(&map->objectAllocation);
    Free(&map->foreground);
    Free(&map->collisionAllocation);
    Free(&map->depthAllocation);
}
int GetTitlenameIndex(unsigned title) {
    int index = 0;
    while (index < TitleCount) {
        if (ptitleval[index * 8] == title) return index;
        index++;
    }
    return 0;
}
void MakePatal(void) {
    SetMapMovewithFade(250 << 1, gEntity.entities[0].facing, 13, 43, 5);
}
void TouchUseBag(int area) {
    switch (area) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        PopupState.values[0] = area;
    case 5:
    case 6:
        KeyUseBag(-5);
        break;
    default:
        break;
    }
}
