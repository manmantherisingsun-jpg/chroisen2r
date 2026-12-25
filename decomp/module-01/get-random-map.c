#include "../include/file.h"
/* GetRandomMap (0x230c8), selects an eligible map from the resource table. */

extern int FileOpen(const char *, int), WINE_RAND(int);
extern void FileClose(void);
/* GetRandomMap 0x230c8, 124 bytes */
int GetRandomMap(void) {
    int count;
    FileOpen("data/mapname.dat", 1);
    count = (FilePoint.data[1] + FilePoint.data[2] * 256) >> 2;
    for (;;) {
        int selected;
        int index;
        unsigned char *data;
        unsigned char *cursor;
        do {
            selected = WINE_RAND(999);
        } while ((unsigned)(selected - 500) < 100);
        data = FilePoint.data;
        cursor = data + 1;
        for (index = 0; index < count;) {
            unsigned char *row = data + (cursor[0] + cursor[1] * 256);
            if (selected == row[0] + row[1] * 256 && row[4] + row[5] * 256 < 41) {
                FileClose();
                return selected;
            }
            index++;
            cursor += 4;
        }
    }
}
