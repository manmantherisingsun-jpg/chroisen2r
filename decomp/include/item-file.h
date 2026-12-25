#ifndef MATCHING_ITEM_FILE_H
#define MATCHING_ITEM_FILE_H

#include "primitive.h"

/* Size-prefixed name and description text follows this serialized header. */
typedef struct ItemFileRecord {
    Byte kind;
    Byte level[2];
    Byte grade;
    Byte number;
    Byte price[4];
    Byte icon[2];
    Byte unk_b[2];
    Byte primary[2];
    Byte secondary[2];
    Byte duration[2];
    Byte bonusKind;
    Byte bonusValue;
    Byte flags;
    Byte nameLength[2];
    Byte text[];
} ItemFileRecord;

_Static_assert(__alignof__(ItemFileRecord) == 1, "serialized item alignment");
_Static_assert(__builtin_offsetof(ItemFileRecord, grade) == 3, "serialized item grade");
_Static_assert(__builtin_offsetof(ItemFileRecord, number) == 4, "serialized item number");
_Static_assert(__builtin_offsetof(ItemFileRecord, nameLength) == 22, "serialized item name length");
_Static_assert(__builtin_offsetof(ItemFileRecord, text) == 24, "serialized item text");

#endif
