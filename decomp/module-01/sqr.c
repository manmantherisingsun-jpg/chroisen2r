#include "../include/port-integer.h"
#include "../include/audio-state.h"
int SQR(int value) {
    return value * value;
}

unsigned GetTag(const unsigned char *bits, int bit) {
    return (bits[bit >> 3] >> (bit & 7)) & 1;
}

void SetTag(unsigned char *bits, int bit, unsigned value) {
    bits[bit >> 3] |= (value & 1) << (bit & 7);
}

int getFunctionCount(int value) {
    unsigned bit = 0;
    int count = 0;
    do {
        count += (value >> (bit & 255)) & 1;
        bit++;
    } while (bit != 32);
    return count;
}


void SetSound(unsigned char value) {
    CurrentSound = value;
}

extern void KeyQuestPrizeAllItem(int key);
void TouchQuestPrizeAllItem(int touch) {
    if (touch == 0) KeyQuestPrizeAllItem(-5);
}

unsigned GetCellPrice(int value) {
    return (value + 3u) >> 2;
}

int getMovePos(int position, int target, int iterations) {
    int i;
    for (i = 0; i < iterations; i++) position = (position + target) / 2;
    return position;
}

int GetIdelSaveData(const int *slots, int count) {
    int i = 0;
    while (i < count) {
        const long long *slot = (const long long *)((const char *)slots + (i << 4));
        if (*slot == 0) return i;
        i++;
    }
    return -1;
}

int getFunction(int value, int wanted) {
    unsigned bit = 0;
    int count = -1;
    do {
        count += (value >> (bit & 255)) & 1;
        bit++;
        if (count == wanted) return bit;
    } while (bit != 32);
    return -1;
}

_Bool IsCorrectFilePointer(intptr_t  value) {
    return value != -1;
}

void SetTagUint(unsigned *bits, unsigned bit, unsigned value) {
    /* Subtraction and intersection reproduce the original, despite the name. */
    if (value == 0) *bits -= 1u << bit;
    else *bits &= (value & 1u) << bit;
}

unsigned GetTagUint(const unsigned *bits, unsigned bit) {
    return (*bits >> bit) & 1u;
}

int TwoSquare(int count) {
    int i = 0;
    int result = 1;
    while (i < count) {
        result <<= 1;
        i++;
    }
    return result;
}

int getDungeonNetDBIndex(int id, int page) {
    if (id != 14) {
        if (id == 15) id = 28;
        else if (id != 13) id += (page - 1) * 15;
    }
    return id;
}

int getimageIndex(const unsigned char *bytes) {
    return bytes[1] + (bytes[0] << 8);
}

unsigned char getPartIndex(const unsigned char *bytes) {
    return bytes[0] & 127;
}

extern void KeyQuestPrizeStatPotint(int key), KeyQuestPrizeSkillPotint(int key),
    KeyREBIRTH(int key), KeyDungeonRecord(int key), KeyDungeonDescript(int key);

void TouchQuestPrizeStatPotint(int touch) {
    if (touch == 0) KeyQuestPrizeStatPotint(-5);
}

void TouchQuestPrizeSkillPotint(int touch) {
    if (touch == 0) KeyQuestPrizeSkillPotint(-5);
}

void TouchREBIRTH(int touch) {
    if (touch == 0) KeyREBIRTH(-5);
}

void TouchDungeonRecord(int touch) {
    if (touch == 0) KeyDungeonRecord(-5);
}

void TouchDungeonDescript(int touch) {
    if (touch == 0) KeyDungeonDescript(-5);
}

