#ifndef MATCHING_CHRO_ITEM_H
#define MATCHING_CHRO_ITEM_H

typedef struct ChroItemIngredient {
    unsigned char kind;
    unsigned char number;
    unsigned char countLow;
    unsigned char countHigh;
} ChroItemIngredient;

typedef struct ChroItemRow {
    unsigned char tab;
    unsigned char icon[2];
    ChroItemIngredient ingredients[5];
    unsigned char priceBytes[4];
    unsigned char nameLength[2];
    unsigned char text[];
} ChroItemRow;

typedef struct ChroItemEntry {
    unsigned char offsetLow;
    unsigned char offsetHigh;
    unsigned char length;
    unsigned char unk_3;
} ChroItemEntry;

typedef struct ChroItemFile {
    unsigned char unk_0;
    ChroItemEntry entries[];
} ChroItemFile;

_Static_assert(sizeof(ChroItemIngredient) == 4, "crafting ingredient stride");
_Static_assert(sizeof(ChroItemEntry) == 4, "crafting file entry stride");
_Static_assert(__builtin_offsetof(ChroItemEntry, length) == 2, "crafting row length");
_Static_assert(__builtin_offsetof(ChroItemFile, entries) == 1, "crafting entry table");
_Static_assert(__builtin_offsetof(ChroItemRow, ingredients) == 3, "crafting ingredient list");
_Static_assert(__builtin_offsetof(ChroItemRow, text) == 29, "crafting row text");

extern int FileOpenItemKind(int);
extern void FileClose(void);

#endif
