#ifndef MATCHING_PARTICLE_H
#define MATCHING_PARTICLE_H

#include "primitive.h"

typedef struct ParticleRecord {
    int x;
    int y;
    int z;
    int vectorX;
    int vectorY;
    int vectorZ;
    int unk_18[7];
    int elapsed;
    int amount;
    unsigned short lifetime;
    Byte kind;
    Byte frame;
    Byte mark;
    Byte flag;
    Byte unk_42[2];
} ParticleRecord;

typedef union ParticleBank {
    ParticleRecord records[100];
    Byte rows[100][68];
    Byte bytes[6800];
} ParticleBank;

_Static_assert(sizeof(ParticleRecord) == 68, "particle stride");
_Static_assert(__builtin_offsetof(ParticleRecord, elapsed) == 52, "particle elapsed time");
_Static_assert(__builtin_offsetof(ParticleRecord, lifetime) == 60, "particle lifetime");
_Static_assert(__builtin_offsetof(ParticleRecord, kind) == 62, "particle kind");
_Static_assert(__builtin_offsetof(ParticleRecord, flag) == 65, "particle flag");
_Static_assert(sizeof(ParticleBank) == 6800, "particle bank");

extern ParticleBank Particle;

#endif
