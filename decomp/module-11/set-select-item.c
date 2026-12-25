#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/item-banks.h"
#include "../include/file.h"
#include "../include/language.h"

extern int FileOpenItemKind(int kind), FileOpenItemKind1(unsigned kind);
extern void FileClose(void), SetItemDataSeparate(Item *item, unsigned char *record, int mode);
#ifndef C2R_PORT
extern void *memcpy(void *destination, const void *source, unsigned size);
extern void *memset(void *destination, int value, unsigned size);
#endif

/* SetSelectItem (0x52d90): load the best record of a kind/grade into a selection slot. */
void SetSelectItem(unsigned kind, unsigned grade, int level, int slot) {
    /* The file is closed and reopened between the two passes, so this keeps the
       address of the data field instead of a copy of the current pointer. */
    unsigned char **fileData = &FilePoint.data;
    int offset = 0;
    int best = 9999;
    int count, i;
    unsigned char *record;

    if (FileOpenItemKind(kind)) {
        if (level < 1)
            level = 1;
        if ((int)grade < 1)
            grade = 1;
        count = (FilePoint.data[1] + FilePoint.data[2] * 256) >> 2;
        offset = count * 4 + 1;
        SelectItem.records[slot].kind = 0;
        for (i = 0; i < count; i++) {
            int recordKind, low, recordGrade, high;
            if (i)
                offset += (*fileData)[i * 4 - 1];
            record = *fileData + offset;
            recordKind = record[0];
            low = record[1];
            recordGrade = record[3];
            high = record[2];
            if (recordKind == kind && recordGrade == grade) {
                int value = low + high * 256;
                if (value < 351 && (value <= level || SelectItem.records[slot].kind == 0)) {
                    SetItemDataSeparate(&SelectItem.records[slot], record, 2);
                    SelectItem.records[slot].prefix = 0;
                    SelectItem.records[slot].prefixValue = 0;
                    best = i;
                }
            }
        }
        FileClose();
        if (nLanguage && best != 9999) {
            int total, length, stride, index, position;
            unsigned char *source, *text;
            FileOpenItemKind1(kind);
            source = *fileData;
            memcpy(&total, source, 4);
            stride = (source[4] + 1) * 4;
            index = stride * best;
            position = stride * total;
            memcpy(&length, source + index + 9, 4);
            memcpy(&offset, source + index + 5, 4);
            position = position + 5 + offset;
            text = source + position;
            memset(SelectItem.records[slot].name, 0, 40);
            memcpy(SelectItem.records[slot].name, text, length);
            FileClose();
        }
    }
}
