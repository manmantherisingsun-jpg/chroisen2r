#ifndef MATCHING_WORLD_MAP_H
#define MATCHING_WORLD_MAP_H

#include "file.h"

typedef struct WorldMapRecord {
    FileAllocation files[3];
    int scrollX;
    int scrollY;
    int cellWidth;
    int cellHeight;
    union {
        unsigned short region;
        struct {
            unsigned char column;
            unsigned char row;
        };
    };
    unsigned char currentZone;
    unsigned char selectedZone;
    unsigned char scale;
    unsigned char layer;
    unsigned char columns;
    unsigned char rows;
} WorldMapRecord;

#ifndef C2R_PORT
_Static_assert(sizeof(WorldMapRecord) == 60, "world-map record allocation");
_Static_assert(__builtin_offsetof(WorldMapRecord, scrollX) == 36, "world-map scroll origin");
_Static_assert(__builtin_offsetof(WorldMapRecord, cellWidth) == 44, "world-map cell width");
_Static_assert(__builtin_offsetof(WorldMapRecord, region) == 52, "world-map saved region");
_Static_assert(__builtin_offsetof(WorldMapRecord, currentZone) == 54, "world-map current zone");
_Static_assert(__builtin_offsetof(WorldMapRecord, columns) == 58, "world-map column count");
#endif

extern WorldMapRecord WMap;

#endif
