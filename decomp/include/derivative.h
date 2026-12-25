#ifndef MATCHING_DERIVATIVE_H
#define MATCHING_DERIVATIVE_H

#include "primitive.h"

typedef struct DerivativeRecord {
    short vectorX;
    short vectorY;
    short unk_4;
    short x;
    short y;
    short z;
    short destination[2];      /* planar x, y pair */
    short destinationZ;        /* height, a scalar member */
    short angle;
    short velocityY;
    short velocityZ;
    unsigned short speed;      /* retail loads it with ldrh */
    union {
        unsigned short attribute;
        unsigned short frame;
    };
    short active;
    short elapsed;
    Byte unk_20;
    Byte kind;
    Byte repeatCount;
    Byte facing;
    Byte variant;
    Byte targetIndex;
} DerivativeRecord;

typedef struct DerivativeBank {
    DerivativeRecord records[20];
} DerivativeBank;

_Static_assert(sizeof(DerivativeRecord) == 38, "derivative stride");
_Static_assert(__alignof__(DerivativeBank) == 2, "derivative pool alignment");
_Static_assert(__builtin_offsetof(DerivativeRecord, destination) == 12, "derivative destination");
_Static_assert(__builtin_offsetof(DerivativeRecord, attribute) == 26, "derivative frame attribute");
_Static_assert(__builtin_offsetof(DerivativeRecord, active) == 28, "derivative active time");
_Static_assert(__builtin_offsetof(DerivativeRecord, elapsed) == 30, "derivative elapsed time");
_Static_assert(__builtin_offsetof(DerivativeRecord, kind) == 33, "derivative kind");
_Static_assert(__builtin_offsetof(DerivativeRecord, variant) == 36, "derivative variant");
_Static_assert(sizeof(DerivativeBank) == 760, "derivative pool");

extern DerivativeBank gDerivative;

/* One frame attribute of a derivative animation (10 bytes, loaded from data/derivate.dat): when a
   derivative of `kind` shows `frame`, OperateDerivative fires the attack the remaining bytes describe. */
typedef struct DerivativeFrameAttribute {
    Byte kind;
    Byte frame;
    Byte unk_2;
    Byte unk_3;
    Byte unk_4;
    Byte unk_5;
    Byte unk_6;
    Byte unk_7;
    Byte unk_8;
    Byte unk_9;
} DerivativeFrameAttribute;

_Static_assert(sizeof(DerivativeFrameAttribute) == 10, "derivative frame attribute stride");

extern DerivativeFrameAttribute *pDerivativeFrameAttribute;

#endif
