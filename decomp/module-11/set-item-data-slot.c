#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/file.h"
#include "../include/player.h"
#include "../include/language.h"
#include "../include/item.h"


_Static_assert(sizeof(struct Item) == 276, "item stride");
_Static_assert(__builtin_offsetof(struct Item, kind) == 0x104, "item kind offset");





extern int FileOpenItemKind(int kind);
extern int FileOpenItemKind1(int), FileClose(void);
extern void SetItemDataSeparate(struct Item *, const unsigned char *, int);
extern int QuestValCheck_GetItem(unsigned kind, unsigned item, int unused);
extern int GetItCount(const struct Item *);
extern void CheckTitleName(unsigned kind, unsigned variant, int amount);
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned), *memset(void *, int, unsigned);
#endif
/* SetItemDataSlot 0x52298, 468 bytes */
int SetItemDataSlot(int slot) {
    struct Player *inventory = &Xion.record;
    unsigned char kind = inventory->items[slot].kind;
    unsigned char detail = inventory->items[slot].number;
    int row = 0;
    int offset = 0;
    int found;
    int count;
    unsigned char *data;
    if (!FileOpenItemKind(kind)) {
        return -1;
    }
    data = FilePoint.data;
    count = (data[1] + data[2] * 256) >> 2;
    offset = count * 4 + 1;
    for (; row < count; row++) {
        unsigned char *source;
        if (row) {
            offset += data[row * 4 - 1];
        }
        source = data + offset;
        if (source[0] == kind && source[4] == detail && source[1] + source[2] * 256 < 351) {
            struct Item *item = &inventory->items[slot];
            SetItemDataSeparate(item, source, 1);
            /* A matched row also reaches the shared close below. */
            FileClose();
            QuestValCheck_GetItem(kind, detail, GetItCount(item));
            found = 1;
            if (inventory->items[slot].kind < 32) {
                CheckTitleName(15, inventory->items[slot].grade, 1);
            }
            goto loaded;
        }
    }
    found = 0;
    row = 9999;
loaded:
    FileClose();
    if (nLanguage && row != 9999) {
        int entries;
        int length;
        unsigned char fields;
        int stride;
        int textStart;
        int field;
        int consumed;
        unsigned char *text;
        FileOpenItemKind1(kind);
        data = FilePoint.data;
        memcpy(&entries, data, 4);
        fields = data[4];
        stride = (fields + 1) * 4;
        textStart = entries * stride + 5;
        consumed = 0;
        for (field = 0; field < fields; field++) {
            memcpy(&length, data + 9 + row * stride + field * 4, 4);
            memcpy(&offset, data + row * stride + 5, 4);
            offset = textStart + offset + consumed;
            text = data + offset;
            if (field == 0) {
                memset(inventory->items[slot].name, 0, 40);
                memcpy(inventory->items[slot].name, text, length);
            } else if (field == 1) {
                memset(inventory->items[slot].description, 0, 200);
                memcpy(inventory->items[slot].description, text, length);
            }
            consumed += length;
        }
        FileClose();
    }
    if (found == 1) {
        return slot;
    }
    return -1;
}
