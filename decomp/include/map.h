#ifndef MATCHING_MAP_H
#define MATCHING_MAP_H

#include "file.h"

typedef struct MapObject {
    unsigned char kind;
    unsigned char flags;
    short x;
    short y;
} MapObject;

typedef struct MapEffect {
    unsigned char kind;
    unsigned char frame;
    unsigned short x;
    unsigned short y;
} MapEffect;

typedef struct Map {
    unsigned short id;
    unsigned short width;
    unsigned short height;
    unsigned short exitCount;
    FileAllocation exits;
    union {
        FileAllocation tileAllocation;
        struct {
            unsigned char *tiles;
            void *tileOwner;
            int tileBytes;
        };
    };
    unsigned char unk_20[12];
    union {
        FileAllocation effectAllocation;
        struct {
            MapEffect *effects;
            void *effectOwner;
            int effectBytes;
        };
    };
    union {
        FileAllocation objectAllocation;
        struct {
            union {
                MapObject *objects;
                unsigned char *objectBytes;
            };
            void *objectOwner;
            int objectSize;
        };
    };
    union {
        FileAllocation depthAllocation;
        struct {
            signed char *heightAdjust;
            void *depthOwner;
            int depthBytes;
        };
    };
    FileAllocation foreground;
    union {
        FileAllocation collisionAllocation;
        struct {
            unsigned char *collision;
            void *collisionOwner;
            int collisionBytes;
        };
    };
    unsigned char unk_68[12];
    unsigned short objectCount;
    unsigned short foregroundCount;
    unsigned short effectCount;
    char name[40];
    unsigned char imageSets[9];
    unsigned char metadata[3];
    unsigned char kind;
    unsigned char hideMap;
} Map;

_Static_assert(sizeof(MapObject) == 6, "map object stride");
_Static_assert(sizeof(MapEffect) == 6, "map effect stride");
#ifndef C2R_PORT
_Static_assert(sizeof(Map) == 176, "map record allocation");
#endif
_Static_assert(__builtin_offsetof(Map, width) == 2, "map width");
#ifndef C2R_PORT
_Static_assert(__builtin_offsetof(Map, tiles) == 20, "map tile data");
_Static_assert(__builtin_offsetof(Map, effects) == 44, "map effect records");
_Static_assert(__builtin_offsetof(Map, objects) == 56, "map object records");
_Static_assert(__builtin_offsetof(Map, heightAdjust) == 68, "map object depths");
_Static_assert(__builtin_offsetof(Map, collision) == 92, "map collision data");
_Static_assert(__builtin_offsetof(Map, effectCount) == 120, "map effect count");
_Static_assert(__builtin_offsetof(Map, name) == 122, "map name");
_Static_assert(__builtin_offsetof(Map, imageSets) == 162, "map image selectors");
_Static_assert(__builtin_offsetof(Map, kind) == 174, "map kind");
#endif

extern Map cumap;

#endif
