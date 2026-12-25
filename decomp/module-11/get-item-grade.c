#include "../include/file.h"
#include "../include/player.h"

typedef struct ItemKindEntry {
    unsigned char offset[2];
    unsigned char length;
    unsigned char unk_3;
} ItemKindEntry;

typedef struct ItemKindFile {
    unsigned char unk_0;
    ItemKindEntry entries[];
} ItemKindFile;

typedef struct ItemKindRow {
    unsigned char kind;
    unsigned char number[2];
    unsigned char grade;
    unsigned char detail;
    unsigned char payload[];
} ItemKindRow;

_Static_assert(sizeof(ItemKindEntry) == 4, "item directory stride");
_Static_assert(__builtin_offsetof(ItemKindFile, entries) == 1, "item directory start");
_Static_assert(sizeof(ItemKindRow) == 5, "item row header");

extern int FileOpenItemKind(int kind);
extern int GetIdleSlotNum(void);
extern int WINE_RAND(int);
extern int getItemKind(int kind,unsigned number,int count);
extern void FileClose(void);

/* Serialized fields may be unaligned on ARMv5. */
static int ReadItemKindU16(const unsigned char *bytes)
{
    return bytes[0] + bytes[1] * 256;
}

/* GetItemGrade 0x538d0: count eligible rows, then select one in file order. */
int GetItemGrade(unsigned kind, unsigned grade)
{
    if (FileOpenItemKind(kind)) {
        int idle = GetIdleSlotNum();
        unsigned char *data = FilePoint.data;
        int rows = ReadItemKindU16(((const ItemKindFile *)data)->entries[0].offset) >> 2;

        int offset = rows * 4 + 1;
        int index;
        int count = 0;
        Xion.record.items[idle].kind = 0;
        for (index = 0; index < rows; index++) {
            const ItemKindRow *row;
            if (index != 0) {
                offset += ((const ItemKindFile *)data)->entries[index - 1].length;
            }
            row = (const ItemKindRow *)(data + offset);
            unsigned rowGrade = row->grade;
            if (row->kind == kind && rowGrade == grade) {
                if (ReadItemKindU16(row->number) < 351)
                    count++;
            }
        }
        if (count != 0) {
            int selected = WINE_RAND(count - 1);
            int found = 0;
            const ItemKindEntry *cursor;
            data = FilePoint.data;
            cursor = ((const ItemKindFile *)data)->entries;
            for (index = 0; index < rows; index++, cursor++) {
                const ItemKindRow *row = (const ItemKindRow *)(data + ReadItemKindU16(cursor->offset));
                unsigned char rowGrade = row->grade;
                unsigned char detail = row->detail;
                if (row->kind == kind && rowGrade == grade && ReadItemKindU16(row->number) < 351) {
                    if (found == selected) {
                        FileClose();
                        return getItemKind(kind, detail, 1);
                    }
                    found++;
                }
            }
        }
        FileClose();
    }
    return -1;
}
