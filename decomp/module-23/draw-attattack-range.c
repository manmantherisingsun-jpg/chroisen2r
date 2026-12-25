#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <stdlib.h>
#include <string.h>
#endif

#include "../include/wine-drawing.h"
/* original object 23 (0x889c0-0x88e44, DrawAttattackRange .. IscorrectGold) as one unit: its 14
   functions in retail address order, each body taken unchanged from its registered exact unit.
   Retail places this object's read-only data (bit_pairs, the "fdebug.dat" literal) after obj22's. */
#include "../include/geometry.h"
#include "../include/entity.h"
#include "../include/frame-buffer.h"


extern int MC_knlGetTotalMemory(void);
extern int MC_knlGetFreeMemory(void);
extern intptr_t MC_fsOpen(char *path, int mode, int extra);
extern void MC_fsWrite(intptr_t file, void *buf, int size);
extern void MC_fsRead(intptr_t file, void *buf, int size);
extern void MC_fsClose(intptr_t file);
extern int WINE_RAND(int);
extern int GetGold(void);
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned);
unsigned strlen(const char *text);
void *memset(void *dst, int value, unsigned size);
int atoi(const char *text);
#endif

enum { ATTACK_CELL = 10, ATTACK_ORIGIN = 48, RANGE_COLOR = 0xf800, RANGE_ALPHA = 255 };

/* DrawAttattackRange 0x889c0, 308 bytes: outline each entity's pending attack area, a strip of
   ATTACK_CELL-pixel cells reaching attackLength cells out from attackOrigin in the facing direction.
   getOffScreen() is the last argument: GCC evaluates it first, before the width and height. */
void DrawAttattackRange(void)
{
    int i;

    for (i = 0; i < 25; i++) {
        int length = gEntity.entities[i].attackLength;
        int x;
        int y;

        if (length == 0)
            continue;
        switch (gEntity.entities[i].facing) {
        case 0:
            x = gEntity.entities[i].xy[0] - gEntity.entities[i].attackHalfWidth * ATTACK_CELL - RelPos.values[0];
            y = gEntity.entities[i].xy[1] + (ATTACK_ORIGIN - gEntity.entities[i].attackOrigin - length) * ATTACK_CELL
                - RelPos.values[1];
            WINE_DrawRect(x, y, gEntity.entities[i].attackHalfWidth * ATTACK_CELL * 2, length * ATTACK_CELL,
                          RANGE_COLOR, RANGE_ALPHA, getOffScreen());
            break;
        case 1:
            x = gEntity.entities[i].xy[0] + (gEntity.entities[i].attackOrigin - ATTACK_ORIGIN) * ATTACK_CELL
                - RelPos.values[0];
            y = gEntity.entities[i].xy[1] - gEntity.entities[i].attackHalfWidth * ATTACK_CELL - RelPos.values[1];
            WINE_DrawRect(x, y, length * ATTACK_CELL, gEntity.entities[i].attackHalfWidth * ATTACK_CELL * 2,
                          RANGE_COLOR, RANGE_ALPHA, getOffScreen());
            break;
        case 2:
            x = gEntity.entities[i].xy[0] - gEntity.entities[i].attackHalfWidth * ATTACK_CELL - RelPos.values[0];
            y = gEntity.entities[i].xy[1] + (gEntity.entities[i].attackOrigin - ATTACK_ORIGIN) * ATTACK_CELL
                - RelPos.values[1];
            WINE_DrawRect(x, y, gEntity.entities[i].attackHalfWidth * ATTACK_CELL * 2, length * ATTACK_CELL,
                          RANGE_COLOR, RANGE_ALPHA, getOffScreen());
            break;
        case 3:
            x = gEntity.entities[i].xy[0] + (ATTACK_ORIGIN - gEntity.entities[i].attackOrigin - length) * ATTACK_CELL
                - RelPos.values[0];
            y = gEntity.entities[i].xy[1] - gEntity.entities[i].attackHalfWidth * ATTACK_CELL - RelPos.values[1];
            WINE_DrawRect(x, y, length * ATTACK_CELL, gEntity.entities[i].attackHalfWidth * ATTACK_CELL * 2,
                          RANGE_COLOR, RANGE_ALPHA, getOffScreen());
            break;
        }
    }
}

/* getUsedMemory 0x88af4, 16 bytes */
int getUsedMemory(void) {
    int total = MC_knlGetTotalMemory();
    return total - MC_knlGetFreeMemory();
}

/* FileDebug 0x88b04, 44 bytes */
void FileDebug(int value) {
    char byte;
    intptr_t file;
    byte = (char)value;
    file = MC_fsOpen("fdebug.dat", 8, 1);
    MC_fsWrite(file, &byte, 1);
    MC_fsClose(file);
}

/* GetFileDebug 0x88b30, 52 bytes */
int GetFileDebug(void) {
    intptr_t file;
    char byte;
    file = MC_fsOpen("fdebug.dat", 1, 1);
    if ((int)file <= 0) return -1;
    MC_fsRead(file, &byte, 1);
    MC_fsClose(file);
    return (unsigned char)byte;
}

/* SetValENCODE (0x88b64), GetValDECODE (0x88bf8), SetCharValENCODE (0x88c70),
   GetCharValDECODE (0x88d08), called by item counts and character-value storage. */
static const int bit_pairs[] = {
    20, 29, 18, 24, 25, 23, 31, 16, 22, 28, 27, 17, 21, 19, 30, 26,
    6, 4, 5, 7
};
/* SetValENCODE 0x88b64, 148 bytes */
int SetValENCODE(int *output, int value) {
    int key = WINE_RAND(65535);
    key += WINE_RAND(65535) << 16;
    int pairs[16];
    int bits[32];
    int index;
    memcpy(pairs, bit_pairs, sizeof(pairs));
    for (index = 0; index < 16; index++) {
        bits[pairs[index]] = (value >> index) & 1;
        bits[index] = (value >> pairs[index]) & 1;
    }
    for (index = 0; index < 32; index++) {
        if ((key >> index) & 1) {
            bits[index] = !bits[index];
        }
    }
    int encoded = 0;
    for (index = 0; index < 32; index++) {
        encoded += bits[index] << index;
    }
    *output = encoded;
    return key;
}

/* GetValDECODE 0x88bf8, 120 bytes */
int GetValDECODE(int value, int key) {
    int pairs[16];
    int bits[32];
    int index;
    memcpy(pairs, bit_pairs, sizeof(pairs));
    for (index = 0; index < 32; index++) {
        bits[index] = (value >> index) & 1;
    }
    for (index = 0; index < 32; index++) {
        if ((key >> index) & 1) {
            bits[index] = !bits[index];
        }
    }
    for (index = 0; index < 16; index++) {
        int temporary = bits[index];
        bits[index] = bits[pairs[index]];
        bits[pairs[index]] = temporary;
    }
    index = 0;
    value = 0;
    do {
        value += bits[index] << index;
        index++;
    } while (index != 32);
    return value;
}

/* SetCharValENCODE 0x88c70, 152 bytes */
int SetCharValENCODE(unsigned char *output, int value, int key) {
    int first = WINE_RAND(65535);
    int second = WINE_RAND(65535);
    int pairs[4];
    int bits[8];
    int index;
    memcpy(pairs, bit_pairs + 16, sizeof(pairs));
    if (!key) {
        key = first + (second << 16);
    }
    for (index = 0; index < 4; index++) {
        bits[pairs[index]] = (value >> index) & 1;
        bits[index] = (value >> pairs[index]) & 1;
    }
    for (index = 0; index < 8; index++) {
        if ((key >> index) & 1) {
            bits[index] = !bits[index];
        }
    }
    int encoded = 0;
    for (index = 0; index < 8; index++) {
        encoded += bits[index] << index;
    }
    *output = encoded;
    return key;
}

/* GetCharValDECODE 0x88d08, 120 bytes */
int GetCharValDECODE(int value, int key) {
    int pairs[4];
    int bits[8];
    int index;
    memcpy(pairs, bit_pairs + 16, sizeof(pairs));
    for (index = 0; index < 8; index++) {
        bits[index] = (value >> index) & 1;
    }
    for (index = 0; index < 8; index++) {
        if ((key >> index) & 1) {
            bits[index] = !bits[index];
        }
    }
    for (index = 0; index < 4; index++) {
        int temporary = bits[index];
        bits[index] = bits[pairs[index]];
        bits[pairs[index]] = temporary;
    }
    index = 0;
    value = 0;
    do {
        value += bits[index] << index;
        index++;
    } while (index != 8);
    return value;
}

/* InitDES 0x88d80, 2 bytes */
void InitDES(void) {}

/* SetValDES 0x88d82, 4 bytes */
void SetValDES(int *out, int value) { *out = value; }

/* GetvalDES 0x88d86, 4 bytes */
int GetvalDES(const int *value) { return *value; }

/* getIntValue 0x88d8c, 88 bytes: keeps a digit buffer and the stack canary. */
int getIntValue(char *text) {
    char buf[10];
    char *cursor;
    int len;
    int out = 0;
    cursor = text;
    len = (int)strlen(cursor);
    memset(buf, 0, 10);
    while (cursor - text < len) {
        unsigned char c = (unsigned char)*cursor;
        if ((unsigned)(c - 48) <= 9) {
            char *cell = buf + out;
            *cell = (char)c;
            out++;
        }
        cursor++;
    }
    return atoi(buf);
}

/* IscorrectID 0x88de4, 44 bytes */
int IscorrectID(unsigned char *text) {
    int length = (int)strlen((char *)text);
    int index = 0;
    if ((unsigned)(length - 4) > 7) return 0;
    while (index != length) {
        unsigned value = text[index];
        if (value > 160) return 0;
        if (value == 32) return 0;
        index = index + 1;
    }
    return 1;
}

/* IscorrectGold 0x88e10, 52 bytes */
int IscorrectGold(unsigned char *text) {
    int length = (int)strlen((char *)text);
    int index = 0;
    int result = 0;
    if ((unsigned)(length - 1) > 5) return result;
    while (index != length) {
        if (text[index] != 0) return 0;
        index = index + 1;
    }
    if (index > GetGold())
        result = -1;
    else
        result = 1;
    return result;
}
