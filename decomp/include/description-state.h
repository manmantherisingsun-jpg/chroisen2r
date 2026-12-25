#ifndef MATCHING_DESCRIPTION_STATE_H
#define MATCHING_DESCRIPTION_STATE_H

#include "file.h"

typedef struct DescriptionState {
    FileAllocation file;
    unsigned short scrollMode;
    unsigned short lines;
    int x;
    int y;
    unsigned short width;
    unsigned short height;
    unsigned short lineHeight;
    unsigned short unk_1e;
    unsigned short *page;
    unsigned short *position;
    unsigned char kind;
    unsigned char outline;
    unsigned char unk_2a[2];
    unsigned char singleLine;
    unsigned char nextSection;
    unsigned char border;
    unsigned char unk_2f;
    unsigned unk_30;
} DescriptionState;

#ifndef C2R_PORT
_Static_assert(sizeof(DescriptionState) == 52, "description allocation");
_Static_assert(__builtin_offsetof(DescriptionState, lines) == 14,
               "description line count");
_Static_assert(__builtin_offsetof(DescriptionState, position) == 36,
               "description scroll owner");
#endif

extern DescriptionState Descript;

#endif
