#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/language.h"
/* GetTitleNameStr (0x5f25c), reads a title into the caller's text buffer. */

extern unsigned char *FilePoint;
extern _Bool FileOpen(const char *path, int mode);
extern void FileClose(void);
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned);
#endif
/* GetTitleNameStr 0x5f25c, 252 bytes */
void GetTitleNameStr(char *destination, int index) {
    int offset;
    int count;
    unsigned length;
    unsigned char *data;
    if (nLanguage == 0) {
        FileOpen("data/titlestr.dat", 1);
        data = FilePoint;
        length = data[index * 4 + 3] + data[index * 4 + 4] * 256 - 2;
        memcpy(destination, data + (data[index * 4 + 1] + data[index * 4 + 2] * 256) + 2, length);
        destination[length] = 0;
    } else {
        int stride;
        int end;
        offset = 0;
        count = 0;
        if (nLanguage == 1) {
            FileOpen("data/ko/titlestr.dat", 1);
        } else if (nLanguage == 2) {
            FileOpen("data/jp/titlestr.dat", 1);
        } else if (nLanguage == 4) {
            FileOpen("data/ch1/titlestr.dat", 1);
        } else if (nLanguage == 5) {
            FileOpen("data/ch2/titlestr.dat", 1);
        } else if (nLanguage == 3) {
            FileOpen("data/tha/titlestr.dat", 1);
        }
        data = FilePoint;
        memcpy(&count, data, 4);
        stride = (data[4] + 1) * 4;
        index *= stride;
        end = stride * count + 5;
        memcpy(&length, data + index + 9, 4);
        memcpy(&offset, data + index + 5, 4);
        memcpy(destination, data + end + offset, length);
        destination[length] = 0;
    }
    FileClose();
}
