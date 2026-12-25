#ifdef C2R_PORT
#include <string.h>
#endif

/* SetItemDataSeparate (0x51ec0), called by item-resource readers. */
#include <stddef.h>
typedef struct {
    int price;
    unsigned short unknown_0004;
    unsigned short unknown_0006;
    unsigned short unknown_0008;
    unsigned short unknown_000a;
    unsigned short unknown_000c;
    unsigned short icon;
    unsigned short unknown_0010;
    unsigned short code;
    char name[40];
    char description[200];
    unsigned char kind;
    unsigned char grade;
    unsigned char detail;
    unsigned char unknown_0107;
    unsigned char unknown_0108[8];
    unsigned char unknown_0110;
    unsigned char unknown_0111;
    unsigned char unknown_0112[2];
} ItemRecord;
extern void SetItCount(ItemRecord *, int);
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned), *memset(void *, int, unsigned);
extern char *strcpy(char *, const char *);
#endif
_Static_assert(sizeof(ItemRecord) == 276, "item record stride");
_Static_assert(offsetof(ItemRecord, kind) == 260, "item kind offset");
/* SetItemDataSeparate 0x51ec0, 284 bytes */
void SetItemDataSeparate(ItemRecord *item, unsigned char *source, int flags) {
    int length;
    unsigned char *name;
    item->kind = source[0];
    item->code = source[1] + source[2] * 256;
    item->grade = source[3];
    item->detail = source[4];
    item->price = source[5] + (source[6] << 8) + (source[7] << 16) + (source[8] << 24);
    item->icon = source[9] + source[10] * 256;
    item->unknown_0010 = source[11] + source[12] * 256;
    item->unknown_0004 = source[13] + source[14] * 256;
    item->unknown_0006 = source[15] + source[16] * 256;
    item->unknown_0008 = source[17] + source[18] * 256;
    item->unknown_000a = source[19];
    item->unknown_000c = source[20];
    item->unknown_0111 = source[21];
    if (flags & 1) {
        item->unknown_0108[0] = 0;
        item->unknown_0108[1] = 0;
        item->unknown_0108[2] = 0;
        item->unknown_0108[3] = 0;
        item->unknown_0108[4] = 0;
        item->unknown_0108[5] = 0;
        item->unknown_0108[6] = 0;
        item->unknown_0108[7] = 0;
        item->unknown_0107 = 0;
    }
    if (flags & 2) {
        SetItCount(item, 1);
    }
    length = source[22] + source[23] * 256;
    memset(item->name, 0, 40);
    name = source + 24;
    if (length > 39) {
        strcpy(item->name, "Item NameLen Over");
    } else {
        memcpy(item->name, name, length);
    }
    /* Keep the second copy: the native error branch also reaches this call. */
    memcpy(item->name, name, length);
    if (item->kind > 31) {
        int descriptionLength;
        source += length;
        descriptionLength = source[24] + source[25] * 256;
        memset(item->description, 0, 200);
        if (descriptionLength > 199) {
            strcpy(item->description, "Item Descriptlen Over");
        } else {
            memcpy(item->description, source + 26, descriptionLength);
        }
    }
}
