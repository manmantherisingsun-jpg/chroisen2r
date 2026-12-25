#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/file.h"
#include "../include/entity.h"
#include "../include/language.h"


extern FileAllocation  pEventScript;


extern _Bool FileOpen(const char *path, int mode);
extern int WINE_RAND(int);
extern void FileClose(void), Alloc(unsigned, FileAllocation *);
extern void SetMenuStateVal(int, int), LoadEventTable(int);
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned), *memset(void *, int, unsigned);
#endif

/* DialCheck 0x6cb10, 476 bytes */
int DialCheck(int actor)
{
    enum { DIAL_MATCH_CAPACITY = 10 };
    int matches[DIAL_MATCH_CAPACITY];
    int index;
    int count = 0;
    int chosen;
    int pick;
    int rows;
    unsigned char *data;
    unsigned char *dialogue;
    unsigned length;
    FileOpen("data/npcdial.dat", 1);
    data = FilePoint.data;
    rows = (data[1] + data[2] * 256) >> 2;
    for (index = 0; index < rows; index++) {
        dialogue = data + (data[index * 4 + 1] + data[index * 4 + 2] * 256);
        if (gEntity.entities[actor].kind == dialogue[0] && gEntity.entities[actor].weaponKind == dialogue[1])
            matches[count++] = index;
    }
    if (!count) {
        FileClose();
        return 0;
    }
    pick = WINE_RAND(count - 1);
    data = FilePoint.data;
    chosen = matches[pick];
    dialogue = data + (data[chosen * 4 + 1] + data[chosen * 4 + 2] * 256);
    length = dialogue[4] + dialogue[5] * 256;
    if (nLanguage == 0) {
        unsigned capacity = length + 10;
        Alloc(capacity, &pEventScript);
        memset(pEventScript.data, 0, capacity);
        memcpy(pEventScript.data, dialogue + 6, length);
    }
    FileClose();
    if (nLanguage) {
        int tableCount = 0;
        unsigned translatedLength;
        int translatedOffset;
        int stride;
        int tableBytes;
        int payloadOffset;
        unsigned capacity;
        if (nLanguage == 1)
            FileOpen("data/ko/npcdial.dat", 1);
        else if (nLanguage == 2)
            FileOpen("data/jp/npcdial.dat", 1);
        else if (nLanguage == 4)
            FileOpen("data/ch1/npcdial.dat", 1);
        else if (nLanguage == 5)
            FileOpen("data/ch2/npcdial.dat", 1);
        else if (nLanguage == 3)
            FileOpen("data/tha/npcdial.dat", 1);
        data = FilePoint.data;
        memcpy(&tableCount, data, sizeof(tableCount));
        stride = (data[4] + 1) * 4;
        tableBytes = stride * tableCount;
        memcpy(&translatedLength, data + chosen * stride + 9, sizeof(translatedLength));
        memcpy(&translatedOffset, data + chosen * stride + 5, sizeof(translatedOffset));
        payloadOffset = tableBytes + 5 + translatedOffset;
        capacity = translatedLength + 10;
        Alloc(capacity, &pEventScript);
        memset(pEventScript.data, 0, capacity);
        /* The payload is the padded buffer less its 10-byte pad. */
        memcpy(pEventScript.data, FilePoint.data + payloadOffset, capacity - 10);
        FileClose();
    }
    SetMenuStateVal(7, 0);
    LoadEventTable(1);
    return 1;
}
