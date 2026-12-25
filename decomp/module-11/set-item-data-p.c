#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/file.h"
#include "../include/text.h"
#include "../include/language.h"
#include "../include/item.h"
#define INVENTORY_SLOTS 125
#define NO_ITEM_ROW 9999


_Static_assert(sizeof(struct Item) == 276, "item stride");
_Static_assert(__builtin_offsetof(struct Item, kind) == 0x104, "item kind offset");





extern _Bool FileOpen(const char *path, int mode);
extern void FileClose(void);
extern void SetItemDataSeparate(struct Item *item, const unsigned char *record, int mode);
#ifndef C2R_PORT
extern void *memcpy(void *destination, const void *source, unsigned size);
extern void *memset(void *destination, int value, unsigned size);
extern int sprintf(char *destination, const char *format, ...);
#endif
/* SetItemDataP 0x52724, 696 bytes */
/* reload a supplied item array and its translated text. */
void SetItemDataP(struct Item *items, int count) {
    int selected[INVENTORY_SLOTS];
    int offset = 0;
    int file;
    for (file = 0; file < 9; file++) {
        int rows, start, slot;
        sprintf(TEMPchar.text, "data/item%d.dat", file);
        if (!FileOpen(TEMPchar.text, 1)) continue;
        rows = (FilePoint.data[1] + FilePoint.data[2] * 256) >> 2;
        for (slot = 0; slot < INVENTORY_SLOTS; slot++) selected[slot] = NO_ITEM_ROW;
        start = rows * 4 + 1;
        for (slot = 0; slot < count; slot++) {
            int row;
            /* Each item file holds a range of item kinds. */
            if (file == 0 && (items[slot].kind < 1 || items[slot].kind > 12)) continue;
            if (file == 1 && (items[slot].kind < 13 || items[slot].kind > 24)) continue;
            if (file == 2 && items[slot].kind != 25) continue;
            if (file == 3 && items[slot].kind != 26) continue;
            if (file == 4 && (items[slot].kind < 27 || items[slot].kind > 29)) continue;
            if (file == 5 && items[slot].kind != 30) continue;
            if (file == 6 && items[slot].kind != 31) continue;
            if (file == 7 && items[slot].kind != 32) continue;
            if (file == 8 && items[slot].kind != 33) continue;
            offset = start;
            for (row = 0; row < rows; row++) {
                unsigned char *record;
                if (row) offset += FilePoint.data[row * 4 - 1];
                record = FilePoint.data + offset;
                if (items[slot].kind == record[0] && items[slot].number == record[4]) {
                    selected[slot] = row;
                    SetItemDataSeparate(&items[slot], record, 0);
                }
            }
        }
        FileClose();
        if (nLanguage) {
            int entries = 0;
            int field;
            int length, columns, stride, contentBase;
            unsigned char *data;
            unsigned char *text;
            if (nLanguage == 1) sprintf(TEMPchar.text, "data/ko/item%d.dat", file);
            else if (nLanguage == 2) sprintf(TEMPchar.text, "data/jp/item%d.dat", file);
            else if (nLanguage == 4) sprintf(TEMPchar.text, "data/ch1/item%d.dat", file);
            else if (nLanguage == 5) sprintf(TEMPchar.text, "data/ch2/item%d.dat", file);
            else if (nLanguage == 3) sprintf(TEMPchar.text, "data/tha/item%d.dat", file);
            /* This path uses the allocation even when the translated open fails. */
            FileOpen(TEMPchar.text, 1);
            data = FilePoint.data;
            memcpy(&entries, data, sizeof(entries));
            columns = data[4];
            stride = (columns + 1) * 4;
            contentBase = stride * entries + 5;
            for (slot = 0; slot < INVENTORY_SLOTS; slot++) {
                if (selected[slot] != NO_ITEM_ROW) {
                    int consumed = 0;
                    for (field = 0; field < columns; field++) {
                        data = FilePoint.data;
                        memcpy(&length, data + 9 + selected[slot] * stride + field * 4, sizeof(length));
                        memcpy(&offset, data + selected[slot] * stride + 5, sizeof(offset));
                        offset = contentBase + offset + consumed;
                        text = data + offset;
                        /* The original copies translated lengths without a capacity check. */
                        if (field == 0) {
                            memset(items[slot].name, 0, sizeof(items[slot].name));
                            memcpy(items[slot].name, text, length);
                        } else if (field == 1) {
                            memset(items[slot].description, 0, sizeof(items[slot].description));
                            memcpy(items[slot].description, text, length);
                        }
                        consumed += length;
                    }
                }
            }
            FileClose();
        }
    }
}
