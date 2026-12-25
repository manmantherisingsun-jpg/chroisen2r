#ifndef MATCHING_GEOMETRY_H
#define MATCHING_GEOMETRY_H

typedef union IntPair {
    int values[2];
    unsigned unsignedValues[2];
    short signedHalves[4];
    unsigned short halves[4];
    unsigned char bytes[8];
} IntPair;

_Static_assert(sizeof(int) == 4 && sizeof(short) == 2, "geometry word widths");
_Static_assert(sizeof(IntPair) == 8, "coordinate pair storage");

extern IntPair RelPos;
extern IntPair ScreenSize;
extern IntPair ScreenSize_Scoped;
extern IntPair FullScreenSize;

#endif
