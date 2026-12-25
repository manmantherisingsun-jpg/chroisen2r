#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/language.h"
#include "../include/file.h"
/* LoadFuctionDial (0x77aa0), called when an NPC function dialogue opens. */

extern FileAllocation pEventScript;
extern _Bool FileOpen(const char *path, int mode);
extern void FileClose(void), Alloc(unsigned, void *);
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned), *memset(void *, int, unsigned);
#endif
extern void LoadEventTable(int), SetMenuStateVal(int, int), InitEventDialog(int);
/* LoadFuctionDial 0x77aa0, 332 bytes */
void LoadFuctionDial(int index) {
    int count;
    unsigned length;
    int offset;
    unsigned char *source;
    int i;
    if (nLanguage == 0) {
        FileOpen("data/fucdial.dat", 1);
        source = FilePoint.data + (FilePoint.data[index * 4 + 1] + FilePoint.data[index * 4 + 2] * 256);
        length = source[0] + source[1] * 256;
        Alloc(length + 10, &pEventScript);
        memset(pEventScript.data, 0, length + 10);
        memcpy(pEventScript.data, source + 2, length);
    } else {
        unsigned char *data;
        int stride;
        int contentBase;
        count = 0;
        if (nLanguage == 1) {
            FileOpen("data/ko/fucdial.dat", 1);
        } else if (nLanguage == 2) {
            FileOpen("data/jp/fucdial.dat", 1);
        } else if (nLanguage == 4) {
            FileOpen("data/ch1/fucdial.dat", 1);
        } else if (nLanguage == 5) {
            FileOpen("data/ch2/fucdial.dat", 1);
        } else if (nLanguage == 3) {
            FileOpen("data/tha/fucdial.dat", 1);
        }
        data = FilePoint.data;
        memcpy(&count, data, 4);
        stride = (data[4] + 1) * 4;
        index *= stride;
        contentBase = stride * count + 5;
        memcpy(&length, data + index + 9, 4);
        memcpy(&offset, data + index + 5, 4);
        offset = contentBase + offset;
        Alloc(length + 10, &pEventScript);
        memset(pEventScript.data, 0, length + 10);
        memcpy(pEventScript.data, FilePoint.data + offset, length);
    }
    FileClose();
    LoadEventTable(0);
    SetMenuStateVal(7, 0);
    for (i = 0; i < 85; i++) {
        InitEventDialog(i);
    }
}
