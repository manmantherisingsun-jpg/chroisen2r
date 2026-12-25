#ifndef MATCHING_MAP_MOVE_H
#define MATCHING_MAP_MOVE_H

typedef struct MapMove {
    unsigned short map;
    unsigned short destination;
    unsigned char facing;
    unsigned char x;
    unsigned char y;
    unsigned char width;
    unsigned char height;
    unsigned char destinationKind;
    unsigned char destinationX;
    unsigned char destinationY;
    unsigned char unk_c[2];
    unsigned char gate;
} MapMove;

typedef struct MapMoveRecord {
    unsigned short map;
    unsigned short destination;
    unsigned char facing;
    unsigned char x;
    unsigned char y;
    unsigned char width;
    unsigned char height;
    unsigned char destinationKind;
    unsigned char destinationX;
    unsigned char destinationY;
    unsigned char unk_c[2];
    unsigned char gate;
} __attribute__((packed)) MapMoveRecord;

typedef struct MapMoveFile {
    unsigned char unk_0;
    unsigned char countLow;
    unsigned char countHigh;
    MapMoveRecord records[];
} MapMoveFile;

typedef struct MapMoveStorage {
    MapMove records[10];
} MapMoveStorage;

_Static_assert(sizeof(MapMove) == 16, "runtime map transition stride");
_Static_assert(sizeof(MapMoveRecord) == 15, "packed map transition stride");
_Static_assert(sizeof(MapMoveFile) == 3, "map transition file header");
_Static_assert(sizeof(MapMoveStorage) == 160, "map transition bank");
_Static_assert(__builtin_offsetof(MapMove, destination) == 2, "map destination");
_Static_assert(__builtin_offsetof(MapMove, facing) == 4, "map entrance facing");
_Static_assert(__builtin_offsetof(MapMove, destinationKind) == 9, "map destination kind");
_Static_assert(__builtin_offsetof(MapMove, gate) == 14, "map transition gate");

extern MapMoveStorage gMapMove;

#endif
