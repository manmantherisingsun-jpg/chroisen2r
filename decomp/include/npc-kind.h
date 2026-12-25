#ifndef MATCHING_NPC_KIND_H
#define MATCHING_NPC_KIND_H

#include "primitive.h"

typedef struct NpcKind {
    union {
        unsigned flags;
        int dialogue;
    };
    Byte kind;
    Byte index;
    Byte job;
    char name[40];
    char title[40];
    Byte unk_57;
} NpcKind;

typedef union NpcKindPointer {
    NpcKind *records;
    Byte *data;
    Byte bytes[4];
} NpcKindPointer;

_Static_assert(sizeof(NpcKind) == 88, "NPC kind stride");
_Static_assert(__builtin_offsetof(NpcKind, kind) == 4, "NPC kind discriminator");
_Static_assert(__builtin_offsetof(NpcKind, name) == 7, "NPC kind name");
_Static_assert(__builtin_offsetof(NpcKind, title) == 47, "NPC kind title");
#ifndef C2R_PORT
_Static_assert(sizeof(NpcKindPointer) == 4, "NPC kind pointer cell");
#endif

extern NpcKind *NPCkind;
extern int NPCkindCount;

#endif
