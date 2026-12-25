#ifndef MATCHING_PRIMITIVE_H
#define MATCHING_PRIMITIVE_H

typedef unsigned char Byte;
typedef unsigned int UInt;

_Static_assert(sizeof(Byte) == 1, "guest byte width");
_Static_assert(sizeof(UInt) == 4, "guest unsigned word width");

typedef union ByteStorage {
    unsigned char value;
    signed char signedValue;
    char charValue;
    unsigned char bytes[1];
    char text[1];
    signed char signedBytes[1];
} ByteStorage;

typedef union HalfwordStorage {
    unsigned short value;
    short signedValue;
    unsigned char bytes[2];
    char text[2];
    signed char signedBytes[2];
    unsigned char byteValue;
    signed char signedByteValue;
    char charValue;
    unsigned short halves[1];
    short signedHalves[1];
} HalfwordStorage;

typedef union WordStorage {
    int value;
    unsigned unsignedValue;
    unsigned char byteValue;
    signed char signedByteValue;
    char charValue;
    short shortValue;
    unsigned short halfValue;
    unsigned char bytes[4];
    char text[4];
    signed char signedBytes[4];
    short signedHalves[2];
    unsigned short halves[2];
    int values[1];
    unsigned words[1];
} WordStorage;

typedef union DoublewordStorage {
    long long value;
    unsigned long long unsignedValue;
    long long signedDoublewords[1];
    unsigned long long doublewords[1];
    unsigned char bytes[8];
    char text[8];
    int values[2];
    unsigned words[2];
    int intValue;
    unsigned unsignedIntValue;
} DoublewordStorage;

_Static_assert(sizeof(ByteStorage) == 1, "byte cell");
_Static_assert(sizeof(HalfwordStorage) == 2, "halfword cell");
_Static_assert(sizeof(WordStorage) == 4, "word cell");
_Static_assert(sizeof(DoublewordStorage) == 8, "doubleword cell");

#endif
