#ifndef MATCHING_WORLD_GLOBALS_H
#define MATCHING_WORLD_GLOBALS_H

extern int NextMap;
extern long long SpeedDec[2];
extern unsigned char MaxPatternKind;

extern int gEntityCount;

extern unsigned char DungeonRanking[] __attribute__((aligned(4)));
extern unsigned short MiniRelPos[2];
#ifdef C2R_PORT
#include "map.h"
extern Map oldmap; /* Port: Map holds pointers (include/map.h). */
#else
extern unsigned char oldmap[] __attribute__((aligned(4)));
#endif
extern unsigned char rouletteForce[] __attribute__((aligned(4)));
extern unsigned char rouletteVel[] __attribute__((aligned(4)));
extern unsigned char roulettedist[] __attribute__((aligned(4)));

#endif
