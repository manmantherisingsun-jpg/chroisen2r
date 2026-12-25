#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/file.h"
#include "../include/language.h"
/* getMapName (0x6583c) and getMapNameNkind (0x65988), used by map UI. */



extern int FileOpen(const char *, int);
extern void FileClose(void);
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned);
extern char *strcpy(char *, const char *);
#endif
#ifdef MAP_WITH_KIND
/* getMapNameNkind 0x65988, 340 bytes */
int getMapNameNkind(char *destination, int code, unsigned char *kind) {
#else
/* getMapName 0x6583c, 332 bytes */
int getMapName(char *destination, int code) {
#endif
    unsigned char *entry;
    unsigned char *cursor;
    unsigned char *data;
    unsigned char result;
    int index;
    int entries;
    int offset;
    int count;
    unsigned length;
    int stride;
    int contentBase;
    FileOpen("data/mapname.dat", 1);
    data = FilePoint.data;
    entries = (data[1] + data[2] * 256) / 4;
    cursor = data + 1;
    index = 0;
    while (index < entries) {
        unsigned char *pos = cursor;
        cursor += 4;
        entry = data + (pos[0] + pos[1] * 256);
        if (code == entry[0] + entry[1] * 256) {
#ifdef MAP_WITH_KIND
            *kind = entry[3];
#endif
            int originalLength = entry[4] + entry[5] * 256;
            if (nLanguage == 0) {
                if (originalLength > 40) {
                    strcpy(destination, "MapNameLen Over");
                } else {
                    memcpy(destination, entry + 6, originalLength);
                }
            }
            result = entry[2];
            FileClose();
            if (nLanguage == 0) {
                return result;
            }
            goto translated;
        }
        index++;
    }
    return 0;
translated:
    offset = 0;
    count = 0;
    if (nLanguage == 1) {
        FileOpen("data/ko/mapname.dat", 1);
    } else if (nLanguage == 2) {
        FileOpen("data/jp/mapname.dat", 1);
    } else if (nLanguage == 4) {
        FileOpen("data/ch1/mapname.dat", 1);
    } else if (nLanguage == 5) {
        FileOpen("data/ch2/mapname.dat", 1);
    } else if (nLanguage == 3) {
        FileOpen("data/tha/mapname.dat", 1);
    }
    data = FilePoint.data;
    memcpy(&count, data, 4);
    stride = (data[4] + 1) * 4;
    index *= stride;
    contentBase = stride * count;
    memcpy(&length, data + index + 9, 4);
    memcpy(&offset, data + index + 5, 4);
    offset = contentBase + 5 + offset;
    if ((int)length > 40) {
        strcpy(destination, "MapNameLen Over");
    } else {
        memcpy(destination, data + offset, length);
    }
    FileClose();
    return result;
}
