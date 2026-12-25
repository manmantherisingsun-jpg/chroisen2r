#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/drop-spawn.h"
#include "../include/file.h"
#include "../include/player.h"
#include "../include/language.h"

/* Dropped item record built on the stack and copied by AddDropItem (54 bytes). */


extern int FileOpenItemKind(int kind), FileOpenItemKind1(unsigned kind);
extern void FileClose(void);
extern int MakeItemPreFix(int kind, int grade, unsigned char *prefix, unsigned char *value);

#ifndef C2R_PORT
extern void *memcpy(void *destination, const void *source, unsigned size);
extern void *memset(void *destination, int value, unsigned size);
extern char *strcpy(char *destination, const char *source);
#endif

/* DropEquipItem (0x486e0): drop the closest-level equipment record of a kind/grade. */
void DropEquipItem(unsigned kind, int level, unsigned grade, int x, int y) {
    int offset = 0;
    int best, count, i;
    unsigned char *data, *record;
    struct DropSpawnRecord item;

    if (!FileOpenItemKind(kind))
        return;
    if (!Xion.record.extreme) {
        if (level > 250)
            level = 249;
    } else if (level > 350)
        level = 349;
    if (level < 1)
        level = 1;
    memset(&item, 0, sizeof(item));
    data = FilePoint.data;
    count = (data[1] + data[2] * 256) >> 2;
    offset = count * 4 + 1;
    best = 9999;
    for (i = 0; i < count; i++) {
        int recordKind, low, recordGrade, high;
        if (i)
            offset += data[i * 4 - 1];
        record = data + offset;
        low = record[1];
        recordKind = record[0];
        high = record[2];
        recordGrade = record[3];
        if (recordKind == kind && recordGrade == grade) {
            int value = low + high * 256;
            if ((value <= level || item.kind == 0) && level - value >= -9 && level - value <= 9 && value < 351) {
                int length;
                item.kind = record[0];
                item.unk_2f = record[1];
                item.grade = record[3];
                item.number = record[4];
                length = record[22] + record[23] * 256;
                memset(item.name, 0, 40);
                best = i;
                if (length > 39)
                    strcpy(item.name, "Item NameLen Over");
                else
                    memcpy(item.name, record + 24, length);
            }
        }
    }
    FileClose();
    if (item.kind) {
        if (nLanguage && best != 9999) {
            int total, length, stride, index, position;
            unsigned char *source;
            FileOpenItemKind1(kind);
            source = FilePoint.data;
            memcpy(&total, source, 4);
            stride = (source[4] + 1) * 4;
            index = stride * best;
            position = stride * total;
            memcpy(&length, source + index + 9, 4);
            memcpy(&offset, source + index + 5, 4);
            position = position + 5 + offset;
            source += position;
            memset(item.name, 0, 40);
            memcpy(item.name, source, length);
            FileClose();
        }
        MakeItemPreFix(item.kind, item.grade, &item.prefix, item.prefixValue);
        AddDropItem(&item, x, y);
    }
}
