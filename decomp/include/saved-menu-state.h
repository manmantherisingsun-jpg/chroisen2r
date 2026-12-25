#ifndef MATCHING_SAVED_MENU_STATE_H
#define MATCHING_SAVED_MENU_STATE_H

#include "primitive.h"

/* Only the first three menu values have identified word accesses. */
typedef struct SavedMenuStateStorage {
    int values[3];              /* menu values of depths 1..3 */
    Byte unk_c[8];
} SavedMenuStateStorage;

_Static_assert(sizeof(SavedMenuStateStorage) == 20, "saved menu state allocation");
_Static_assert(__alignof__(SavedMenuStateStorage) == 4, "saved menu state alignment");
_Static_assert(__builtin_offsetof(SavedMenuStateStorage, values[1]) == 4, "saved menu value 2");
_Static_assert(__builtin_offsetof(SavedMenuStateStorage, values[2]) == 8, "saved menu value 3");

extern SavedMenuStateStorage PrevStateVal;

#endif
