#ifndef MATCHING_ENEMY_TOWN_H
#define MATCHING_ENEMY_TOWN_H

typedef struct EnemyTown {
    int elapsed;
    unsigned damageTotal;
    union {
        unsigned short total;
        short signedTotal;
    };
    union {
        unsigned short killed;
        short signedKilled;
    };
    union {
        unsigned short generated;
        short signedGenerated;
    };
    union {
        unsigned short hits;
        short signedHits;
    };
    union {
        unsigned short attackCount;
        short signedUnk10;
    };
    unsigned char kinds[5];
    unsigned char variants[5];
    unsigned char maximumLevel;
    unsigned char minimumLevel;
    unsigned char wave;
    unsigned char transitionTimer;
    unsigned char population;
    unsigned char unk_21;
    unsigned char spawnX;
    unsigned char spawnY;
    unsigned char tableIndex;
    unsigned char frame;
    unsigned char unk_26[2];
} EnemyTown;

typedef union EnemyTownStorage {
    EnemyTown record;
    unsigned char bytes[40];
    unsigned short halves[20];
    int words[10];
} EnemyTownStorage;

_Static_assert(sizeof(EnemyTown) == 40, "enemy-town record allocation");
_Static_assert(sizeof(EnemyTownStorage) == 40, "enemy-town storage");
_Static_assert(__builtin_offsetof(EnemyTown, total) == 8, "enemy-town total");
_Static_assert(__builtin_offsetof(EnemyTown, generated) == 12, "enemy-town generated count");
_Static_assert(__builtin_offsetof(EnemyTown, kinds) == 18, "enemy-town kinds");
_Static_assert(__builtin_offsetof(EnemyTown, variants) == 23, "enemy-town variants");
_Static_assert(__builtin_offsetof(EnemyTown, wave) == 30, "enemy-town wave");
_Static_assert(__builtin_offsetof(EnemyTown, spawnX) == 34, "enemy-town spawn position");
_Static_assert(__builtin_offsetof(EnemyTown, tableIndex) == 36, "enemy-town table row");

extern EnemyTown gEnemyTown;

#endif
