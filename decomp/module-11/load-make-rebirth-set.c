#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/item-banks.h"
#include "../include/file.h"
#include "../include/language.h"
#include "../include/item.h"
/* LoadMakeRebirthSet (0x53244), called by the rebirth recipe selector. */




extern int GetCashEquipKindNumber(int, int), GetCashEquipDetailNumber(int, int, int);
extern int FileOpenItemKind(int kind);
extern int FileOpenItemKind1(int), FileClose(void);
extern void SetItemDataSeparate(void *, const unsigned char *, int);
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned), *memset(void *, int, unsigned);
#endif
/* LoadMakeRebirthSet 0x53244, 536 bytes */
int LoadMakeRebirthSet(int recipe, int job) {
    int rows[255];
    int offset = 0;
    int i;
    int loaded = 0;
    int tier;
    unsigned char *items = (unsigned char *)MartItem.records;
    for (i = 0; i < 255; i++) {
        rows[i] = 9999;
    }
    memset(items, 0, 255 * 276);
    tier = recipe ? 4 : 3;
    for (i = 0; i < 9; i++) {
        int kind = GetCashEquipKindNumber(job, i);
        int detail = GetCashEquipDetailNumber(job, i, tier);
        int count;
        int row;
        if (!FileOpenItemKind(kind)) {
            continue;
        }
        count = (FilePoint.data[1] + FilePoint.data[2] * 256) >> 2;
        offset = count * 4 + 1;
        for (row = 0; row < 255; row++) {
            rows[row] = 9999;
        }
        for (row = 0; row < count; row++) {
            unsigned char *source;
            if (row) {
                offset += FilePoint.data[row * 4 - 1];
            }
            source = FilePoint.data + offset;
            if (source[0] == kind && source[4] == detail && source[1] + source[2] * 256 <= 350) {
                rows[loaded] = row;
                unsigned char *item = items + loaded * 276;
                SetItemDataSeparate((void *)item, source, 2);
                item = (unsigned char *)((intptr_t)item + 264);
                item[6] = 0;
                item[7] = 0;
                loaded++;
            }
        }
        FileClose();
        if (nLanguage) {
            unsigned char *data;
            intptr_t item;
            int entries;
            int length;
            int fields;
            int stride;
            int end;
            FileOpenItemKind1(kind);
            data = FilePoint.data;
            memcpy(&entries, data, 4);
            fields = data[4];
            stride = (fields + 1) * 4;
            end = stride * entries + 5;
            item = (intptr_t)items + 20;
            for (row = 0; row < 255 * 4; row += 4, item += 276) {
                int field;
                int consumed = 0;
                int index;
                const unsigned char *header;
                if (*(int *)((unsigned char *)rows + row) == 9999) {
                    continue;
                }
                index = *(int *)((unsigned char *)rows + row) * stride;
                header = data + (index + 5);
                for (field = 0; field < fields; field++) {
                    memcpy(&length, data + 9 + index + field * 4, 4);
                    memcpy(&offset, header, 4);
                    offset = end + offset + consumed;
                    if (field == 0) {
                        memset((void *)item, 0, 40);
                        memcpy((void *)item, data + offset, length);
                    } else if (field == 1) {
                        memset((void *)(item + 40), 0, 200);
                        memcpy((void *)(item + 40), data + offset, length);
                    }
                    consumed += length;
                }
            }
            FileClose();
        }
    }
    return loaded;
}
