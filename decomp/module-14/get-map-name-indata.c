#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/language.h"
/* getMapNameIndata (0x6638c), used by map labels and travel menus. */

#include "../include/world-map.h"
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned);
extern char *strcpy(char *, const char *);
#endif

/* getMapNameIndata 0x6638c, 252 bytes */
void getMapNameIndata(char *out, int map_id) {
    int block = 0;
    int stride;
    int base_offset;
    int language = nLanguage;
    int index;
    unsigned char *table;
    unsigned char *entry;
    int entries;
    if (language) {
        unsigned char *base = WMap.files[2].data;
        memcpy(&block, base, 4);
        stride = base[4];
        base_offset = block * ((stride + 1) * 4) + 5;
    } else {
        stride = base_offset = 0;
    }
    table = WMap.files[1].data;
    entries = (table[1] + (table[2] << 8)) >> 2;
    entry = table + 1;
    for (index = 0; index < entries; index++) {
        unsigned char *record = table + (entry[0] + (entry[1] << 8));
        entry += 4;
        if (map_id == record[0] + (record[1] << 8)) {
            if (!language) {
                int length = record[4] + (record[5] << 8);
                if (length > 40) strcpy(out, "MapNameLen Over");
                else memcpy(out, record + 6, length);
            } else {
                unsigned char *base = WMap.files[2].data;
                int length;
                int offset;
                int at = index * ((stride + 1) * 4);
                memcpy(&length, base + at + 9, 4);
                memcpy(&offset, base + at + 5, 4);
                offset += base_offset;
                if (length > 40) strcpy(out, "MapNameLen Over");
                else memcpy(out, base + offset, length);
            }
            break;
        }
    }
}
