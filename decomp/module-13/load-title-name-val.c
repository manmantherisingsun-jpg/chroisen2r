/*
 * LoadTitleNameVal (0x5f0c8), called during shared title resource loading.
 * ptitleval is the original 12-byte allocation owner: Alloc stores the data
 * pointer, allocation pointer and requested byte size at +0, +4 and +8.
 */
#include "../include/file.h"
#include "../include/menu-globals.h"
#include <stddef.h>

typedef struct {
    unsigned char kind;
    unsigned char unknown_0001;
    unsigned short value;
    unsigned char fields[4];
} TitleValue;

typedef struct {
    TitleValue *data;
    void *allocation;
    unsigned int byteSize;
} TitleAllocation;

typedef struct __attribute__((packed)) {
    unsigned char kind;
    unsigned char value[2];
    unsigned char fields[4];
} TitleInput;

extern TitleAllocation ptitleval;

extern _Bool FileOpen(const char *path, int mode);
extern int FileClose(void), Alloc(unsigned, void *);

_Static_assert(sizeof(TitleValue) == 8, "title value stride");
#ifndef C2R_PORT
_Static_assert(sizeof(TitleAllocation) == 12, "title allocation record");
#endif
_Static_assert(offsetof(TitleAllocation, data) == 0, "title data offset");
_Static_assert(offsetof(TitleValue, value) == 2, "title value halfword offset");
_Static_assert(sizeof(TitleInput) == 7, "title input stride");

void LoadTitleNameVal(void) {
    int count;
    unsigned char stride;
    int i;

    FileOpen("data/titleval.dat", 1);
    stride = FilePoint.data[0];
    count = FilePoint.data[1] + FilePoint.data[2] * 256;
    Alloc(count * 8, &ptitleval);
    TitleCount = count;
    for (i = 0; i < count; i++) {
        TitleInput *source = (TitleInput *)(FilePoint.data + 3 + i * stride);
        TitleValue *row;
        ptitleval.data[i].kind = source->kind;
        ptitleval.data[i].value = source->value[0] + source->value[1] * 256;
        row = ptitleval.data + i;
        row->fields[0] = source->fields[0];
        row->fields[1] = source->fields[1];
        row->fields[2] = source->fields[2];
        row->fields[3] = source->fields[3];
    }
    FileClose();
}
