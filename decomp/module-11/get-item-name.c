#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/language.h"
/* getItemName (0x49ff0), reads base or translated names for item dialogs. */
extern unsigned char *FilePoint;

extern int FileOpenItemKind(int kind);
extern int FileOpenItemKind1(unsigned);
extern void FileClose(void);
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned), *memset(void *, int, unsigned);
extern char *strcpy(char *, const char *);
#endif
/* getItemName 0x49ff0, 328 bytes */
int getItemName(char *destination, unsigned kind, unsigned detail) {
    int index = 0;
    int offset = 0;
    int count;
    int headerCount;
    unsigned length;
    int found;
    unsigned char *data;
    if (FileOpenItemKind(kind)) {
        data = FilePoint;
        if (data != 0) {
            count = (data[1] + data[2] * 256) >> 2;
            offset = count * 4 + 1;
            for (; index < count; index++) {
                unsigned char *row;
                if (index != 0) {
                    offset += data[index * 4 - 1];
                }
                row = data + offset;
                if (row[0] == kind && row[4] == detail) {
                    int originalLength = row[22] + row[23] * 256;
                    found = 1;
                    if (nLanguage == 0) {
                        memset(destination, 0, 40);
                        if (originalLength > 39) {
                            strcpy(destination, "Item NameLen Over");
                        } else {
                            memcpy(destination, row + 24, originalLength);
                        }
                    }
                    goto scanned;
                }
            }
            index = 0;
            found = 0;
scanned:
            FileClose();
            if (nLanguage == 0) {
                return found;
            }
            if (found == 1) {
                int stride;
                int end;
                FileOpenItemKind1(kind);
                data = FilePoint;
                memcpy(&headerCount, data, 4);
                stride = (data[4] + 1) * 4;
                index *= stride;
                end = stride * headerCount + 5;
                memcpy(&length, data + index + 9, 4);
                memcpy(&offset, data + index + 5, 4);
                offset = end + offset;
                memset(destination, 0, 40);
                if ((int)length > 39) {
                    strcpy(destination, "Item NameLen Over");
                } else {
                    memcpy(destination, data + offset, length);
                }
                FileClose();
                return 1;
            }
        }
    }
    return 0;
}
