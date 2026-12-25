#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/file.h"
#include "../include/language.h"
#include "../include/item-globals.h"
#define CHRO_SHOP_ROWS 125
#define UNUSED_SHOP_ROW 9999
struct ChroShopItem {
    unsigned int price;
    unsigned short counts[5];
    unsigned short icon;
    unsigned char kinds[5];
    unsigned char details[5];
    char name[40];
    char description[200];
};
struct ChroShopAllocation {
    struct ChroShopItem *data;
    void *allocation;
    int size;
};

extern struct ChroShopAllocation pChroItem;

extern _Bool FileOpen(const char *path, int mode);
extern void FileClose(void);
extern void Alloc(unsigned size, void *owner);
extern void LoadChroShopItemIcon(int count);
#ifndef C2R_PORT
extern void *memcpy(void *destination, const void *source, unsigned size);
extern void *memset(void *destination, int value, unsigned size);
extern char *strcpy(char *destination, const char *source);
extern int sprintf(char *destination, const char *format, ...);
#endif
extern int __android_log_print(int priority, const char *tag, const char *format, ...);

static unsigned ReadU16Le(const unsigned char *source) {
    return source[0] + source[1] * 256;
}

static inline unsigned char *OpenShopTable(const char *path) {
    FileOpen(path, 1);
    return FilePoint.data;
}

static inline void ReadShopIngredient(struct ChroShopItem *item, unsigned index,
                                      const unsigned char *source) {
    item->kinds[index] = source[0];
    item->details[index] = source[1];
    item->counts[index] = ReadU16Le(source + 2);
}

/* LoadChroShop 0x4dd48, 1044 bytes */
void LoadChroShop(unsigned kind) {
    int selected[CHRO_SHOP_ROWS];
    char logText[256];
    int rows, index, written, count;
    int offset, length, localizedRows, fieldLength;
    int tableStart, scanOffset;
    int columns, stride, contentBase;
    unsigned char *data;

    for (index = 0; index < CHRO_SHOP_ROWS; index++)
        selected[index] = UNUSED_SHOP_ROW;

    data = OpenShopTable("data/item12.dat");
    rows = (int)ReadU16Le(data + 1) >> 2;
    tableStart = rows * 4 + 1;
    scanOffset = tableStart;
    count = 0;
    for (index = 0; index < rows; index++) {
        if (index) scanOffset += data[index * 4 - 1];
        count += data[scanOffset] == kind;
    }
    Alloc(count * sizeof(struct ChroShopItem), &pChroItem);
    sprintf(logText, "%d", rows);
    __android_log_print(2, "C2_native", "LoadItemline = %s", logText);

    offset = tableStart;
    written = 0;
    for (index = 0; index < rows; index++) {
        unsigned char *record;
        struct ChroShopItem *item;
        if (index) offset += FilePoint.data[index * 4 - 1];
        record = FilePoint.data + offset;
        if (record[0] != kind) continue;
        selected[written] = index;
        item = &pChroItem.data[written];
        item->icon = ReadU16Le(record + 1);
        ReadShopIngredient(item, 0, record + 3);
        ReadShopIngredient(item, 1, record + 7);
        ReadShopIngredient(item, 2, record + 11);
        ReadShopIngredient(item, 3, record + 15);
        ReadShopIngredient(item, 4, record + 19);
        item->price = record[23] + (record[24] << 8) +
                      (record[25] << 16) + ((unsigned)record[26] << 24);
#ifdef C2R_PORT
        extern int port_game_shop_price(int,int);
        if (kind) item->price = port_game_shop_price(item->price,item->icon);
#endif
        if (!nLanguage) {
            length = ReadU16Le(record + 27);
            memset(pChroItem.data[written].name, 0, 40);
            if (length >= 40)
                strcpy(pChroItem.data[written].name, "ItemNameLen Over");
            else
                memcpy(pChroItem.data[written].name, record + 29, length);
        }
        if (!nLanguage) {
            record = record + 29 + length;
            length = ReadU16Le(record);
            memset(pChroItem.data[written].description, 0, 200);
            if (length >= 200)
                strcpy(pChroItem.data[written].description, "ItemDescriptLen Over");
            else
                memcpy(pChroItem.data[written].description, record + 2, length);
        }
        written++;
    }
    LoadItemCount = written;
    FileClose();
    sprintf(logText, "%d", LoadItemCount);
    __android_log_print(2, "C2_native", "LoadItemCount = %s", logText);
    LoadChroShopItemIcon(written);

    if (!nLanguage) return;
    localizedRows = 0;
    if (nLanguage == 1) {
        data = OpenShopTable("data/ko/item12.dat");
    } else if (nLanguage == 2) {
        data = OpenShopTable("data/jp/item12.dat");
    } else if (nLanguage == 4) {
        data = OpenShopTable("data/ch1/item12.dat");
    } else if (nLanguage == 5) {
        data = OpenShopTable("data/ch2/item12.dat");
    } else if (nLanguage == 3) {
        data = OpenShopTable("data/tha/item12.dat");
    } else {
        data = FilePoint.data;
    }
    memcpy(&localizedRows, data, 4);
    columns = data[4];
    stride = (columns + 1) * 4;
    contentBase = stride * localizedRows + 5;
    for (index = 0; index < CHRO_SHOP_ROWS; index++) {
        if (selected[index] != UNUSED_SHOP_ROW) {
            int field;
            int rowHeader = selected[index] * stride + 5;
            int lengthPosition = rowHeader + 4;
            int consumed = 0;
            for (field = 0; field < columns; field++, lengthPosition += 4) {
                unsigned char *source;
                data = FilePoint.data;
                memcpy(&fieldLength, data + lengthPosition, 4);
                memcpy(&offset, data + rowHeader, 4);
                offset = contentBase + offset + consumed;
                source = data + offset;
                if (field == 0) {
                    memset(pChroItem.data[index].name, 0, 40);
                    if (fieldLength >= 40)
                        strcpy(pChroItem.data[index].name, "ItemNameLen Over");
                    else
                        memcpy(pChroItem.data[index].name, source, fieldLength);
                } else if (field == 1) {
                    memset(pChroItem.data[index].description, 0, 200);
                    if (fieldLength >= 200)
                        strcpy(pChroItem.data[index].description, "ItemDescriptLen Over");
                    else
                        memcpy(pChroItem.data[index].description, source, fieldLength);
                }
                consumed += fieldLength;
            }
        }
    }
    FileClose();
}
