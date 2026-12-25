#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/file.h"
#include "../include/text.h"
#include "../include/player.h"
#include "../include/language.h"
#include "../include/item.h"
#define INVENTORY_SLOTS 125
#define NO_ITEM_ROW 9999

extern int FileOpen(const char *path, int mode);
extern void FileClose(void);
extern void SetItemDataSeparate(struct Item *item, const unsigned char *record, int mode);
#ifndef C2R_PORT
extern void *memcpy(void *destination, const void *source, unsigned size);
extern void *memset(void *destination, int value, unsigned size);
extern int sprintf(char *destination, const char *format, ...);
#endif
/* SetItemDataInLoadData 0x5246c, 696 bytes */
/* reload saved item records and translated text. */
void SetItemDataInLoadData(void) {
    int selected[INVENTORY_SLOTS];
    int offset = 0;
    int file;
    for (file = 0; file < 9; file++) {
        int rows, start, slot;
        sprintf(TEMPchar.text, "data/item%d.dat", file);
        if (!FileOpen(TEMPchar.text, 1)) continue;
        rows = (FilePoint.data[1] + FilePoint.data[2] * 256) >> 2;
        start = rows * 4 + 1;
        for (slot = 0; slot < INVENTORY_SLOTS; slot++) {
            int row;
            selected[slot] = NO_ITEM_ROW;
            if (file == 0 && (Xion.record.items[slot].kind < 1 || Xion.record.items[slot].kind > 12)) continue;
            if (file == 1 && (Xion.record.items[slot].kind < 13 || Xion.record.items[slot].kind > 24)) continue;
            if (file == 2 && Xion.record.items[slot].kind != 25) continue;
            if (file == 3 && Xion.record.items[slot].kind != 26) continue;
            if (file == 4 && (Xion.record.items[slot].kind < 27 || Xion.record.items[slot].kind > 29)) continue;
            if (file == 5 && Xion.record.items[slot].kind != 30) continue;
            if (file == 6 && Xion.record.items[slot].kind != 31) continue;
            if (file == 7 && Xion.record.items[slot].kind != 32) continue;
            if (file == 8 && Xion.record.items[slot].kind != 33) continue;
            Xion.record.items[slot].level = 0;
            offset = start;
            /* Every matching row is applied; the final matching row wins. */
            for (row = 0; row < rows; row++) {
                unsigned char *record;
                if (row) offset += FilePoint.data[row * 4 - 1];
                record = FilePoint.data + offset;
                if (Xion.record.items[slot].kind == record[0] && Xion.record.items[slot].number == record[4]) {
                    selected[slot] = row;
                    SetItemDataSeparate(&Xion.record.items[slot], record, 0);
                }
            }
            if (!Xion.record.items[slot].level) Xion.record.items[slot].kind = 0;
        }
        FileClose();
        if (nLanguage) {
            int entries, length, columns, stride, contentBase;
            unsigned char *data;
            if (nLanguage == 1) sprintf(TEMPchar.text, "data/ko/item%d.dat", file);
            else if (nLanguage == 2) sprintf(TEMPchar.text, "data/jp/item%d.dat", file);
            else if (nLanguage == 4) sprintf(TEMPchar.text, "data/ch1/item%d.dat", file);
            else if (nLanguage == 5) sprintf(TEMPchar.text, "data/ch2/item%d.dat", file);
            else if (nLanguage == 3) sprintf(TEMPchar.text, "data/tha/item%d.dat", file);
            if (!FileOpen(TEMPchar.text, 1)) continue;
            data = FilePoint.data;
            memcpy(&entries, data, sizeof(entries));
            columns = data[4];
            stride = (columns + 1) * 4;
            contentBase = stride * entries + 5;
            for (slot = 0; slot < INVENTORY_SLOTS; slot++) {
                if (selected[slot] != NO_ITEM_ROW) {
                    unsigned char *text;
                    int field;
                    int consumed = 0;
                    for (field = 0; field < columns; field++) {
                        int row = stride * selected[slot];
                        memcpy(&length, data + 9 + row + field * 4, sizeof(length));
                        memcpy(&offset, data + row + 5, sizeof(offset));
                        offset = contentBase + offset + consumed;
                        text = data + offset;
                        /* The original copies translated lengths without a capacity check. */
                        if (field == 0) {
                            memset(Xion.record.items[slot].name, 0, sizeof(Xion.record.items[slot].name));
                            memcpy(Xion.record.items[slot].name, text, length);
                        } else if (field == 1) {
                            memset(Xion.record.items[slot].description, 0, sizeof(Xion.record.items[slot].description));
                            memcpy(Xion.record.items[slot].description, text, length);
                        }
                        consumed += length;
                    }
                }
            }
            FileClose();
        }
    }
}
