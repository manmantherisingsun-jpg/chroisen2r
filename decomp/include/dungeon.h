#ifndef MATCHING_DUNGEON_H
#define MATCHING_DUNGEON_H

#include "file.h"

typedef struct DungeonRoom {
    unsigned char count;
    unsigned char kind;
    unsigned char link;
} DungeonRoom;

typedef struct DungeonSpawn {
    unsigned char kind;
    unsigned char id;
    unsigned char entityKind;
} DungeonSpawn;

typedef struct Dungeon {
    int timer;
    int clearTimer;
    union {
        FileAllocation roomAllocation;
        struct {
            DungeonRoom *rooms;
            void *roomOwner;
            int roomBytes;
        };
    };
    int viewOffsetX;                 /* map view x offset (DrawDungeonMap adds it to the origin) */
    int viewOffsetY;                 /* map view y offset */
    int gold;                   /* entry fee, loaded from dungeon.dat */
    int value;                  /* written from the dungeon network packet */
    int time;                   /* ranking time, from the dungeon network packet */
    unsigned short roomMaps[15]; /* door maps; GetDungeonMapNum's slot is 1-based */
    unsigned short returnMap;
    unsigned short unk_48;      /* number drawn beside the mode icon */
    union {
        short counts[6];
        struct {
            unsigned short kind12Total;
            unsigned short kind12Dead;
            unsigned short kind3Total;
            unsigned short kind3Dead;
            unsigned short kind5Total;
            unsigned short kind5Dead;
        };
    };
    unsigned char bossTotal;
    unsigned char bossesDead;
    unsigned char enemyTotal;
    unsigned char enemiesDead;
    DungeonSpawn spawns[20];
    unsigned char returnX;
    unsigned char returnY;
    unsigned char facing;
    unsigned char width;
    unsigned char height;
    unsigned char roomX;
    unsigned char roomY;
    unsigned char enemyKinds[6];
    unsigned char enemyIds[6];
    unsigned char bossKind;
    unsigned char secondBoss;
    unsigned char bossId;
    unsigned char secondBossId;
    unsigned char maximumLevel;
    unsigned char minimumLevel;
    unsigned char active;
    unsigned char mode;
    unsigned char index;
    unsigned char flags;
    unsigned char cleared;
} Dungeon;

_Static_assert(sizeof(DungeonRoom) == 3, "dungeon room stride");
_Static_assert(sizeof(DungeonSpawn) == 3, "dungeon spawn stride");
#ifndef C2R_PORT
_Static_assert(sizeof(Dungeon) == 180, "dungeon record allocation");
#endif
_Static_assert(__builtin_offsetof(Dungeon, rooms) == 8, "dungeon room data");
#ifndef C2R_PORT
_Static_assert(__builtin_offsetof(Dungeon, gold) == 0x1c, "dungeon gold");
_Static_assert(__builtin_offsetof(Dungeon, time) == 0x24, "dungeon ranking time");
_Static_assert(__builtin_offsetof(Dungeon, roomMaps) == 0x28, "dungeon door maps");
_Static_assert(__builtin_offsetof(Dungeon, returnMap) == 70, "dungeon return map");
_Static_assert(__builtin_offsetof(Dungeon, counts) == 74, "dungeon kill counters");
_Static_assert(__builtin_offsetof(Dungeon, bossTotal) == 86, "dungeon bosses");
_Static_assert(__builtin_offsetof(Dungeon, spawns) == 90, "dungeon spawn list");
_Static_assert(__builtin_offsetof(Dungeon, returnX) == 150, "dungeon return position");
_Static_assert(__builtin_offsetof(Dungeon, width) == 153, "dungeon width");
_Static_assert(__builtin_offsetof(Dungeon, roomX) == 155, "dungeon room position");
_Static_assert(__builtin_offsetof(Dungeon, enemyKinds) == 0x9d, "dungeon enemy kinds");
_Static_assert(__builtin_offsetof(Dungeon, enemyIds) == 0xa3, "dungeon enemy ids");
_Static_assert(__builtin_offsetof(Dungeon, bossKind) == 0xa9, "dungeon boss kind");
_Static_assert(__builtin_offsetof(Dungeon, secondBoss) == 170, "dungeon second boss");
_Static_assert(__builtin_offsetof(Dungeon, secondBossId) == 0xac, "dungeon second boss id");
_Static_assert(__builtin_offsetof(Dungeon, active) == 175, "dungeon activity");
_Static_assert(__builtin_offsetof(Dungeon, index) == 177, "dungeon index");
_Static_assert(__builtin_offsetof(Dungeon, cleared) == 179, "dungeon clear state");
#endif

extern Dungeon MyDungeon;

#endif
