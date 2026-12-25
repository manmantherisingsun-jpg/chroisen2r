/* AutoMoveCheck1/3 -- search the two sides of a vertical movement path. */
#define AUTO_MOVE_STEP 10
#define AUTO_MOVE_PROBE_COUNT 15

#include "../include/map.h"

extern int IsMovable(const Map *, int, int);
/* AutoMoveCheck1 0x93dc6, 152 bytes */
int AutoMoveCheck1(const Map *map, int b, int c) {
    unsigned short probe;
    unsigned short blockedSides = 0;
    for (probe = 0; probe < AUTO_MOVE_PROBE_COUNT; probe++) {
        if (blockedSides != 1) {
            unsigned short y = (unsigned short)((c - AUTO_MOVE_STEP) - AUTO_MOVE_STEP * probe);
            if (IsMovable(map, b, y) == 1) {
                return 2;
            }
            if (IsMovable(map, (unsigned short)(b - AUTO_MOVE_STEP), y) == 0) {
                blockedSides = (unsigned short)(blockedSides + 1);
            }
        }
        if (blockedSides <= 1) {
            unsigned short y = (unsigned short)((c + AUTO_MOVE_STEP) + AUTO_MOVE_STEP * probe);
            if (IsMovable(map, b, y) == 1) {
                return 1;
            }
            if (IsMovable(map, (unsigned short)(b - AUTO_MOVE_STEP), y) == 0) {
                blockedSides = (unsigned short)(blockedSides + 2);
            }
        }
        if (blockedSides == 3) {
            return 5;
        }
    }
    return 5;
}

/* AutoMoveCheck3 0x93ae2, 152 bytes */
int AutoMoveCheck3(const Map *map, int b, int c) {
    unsigned short probe;
    unsigned short blockedSides = 0;
    for (probe = 0; probe < AUTO_MOVE_PROBE_COUNT; probe++) {
        if (blockedSides != 1) {
            unsigned short y = (unsigned short)((c - AUTO_MOVE_STEP) - AUTO_MOVE_STEP * probe);
            if (IsMovable(map, b, y) == 1) {
                return 1;
            }
            if (IsMovable(map, (unsigned short)(b + AUTO_MOVE_STEP), y) == 0) {
                blockedSides = (unsigned short)(blockedSides + 1);
            }
        }
        if (blockedSides <= 1) {
            unsigned short y = (unsigned short)((c + AUTO_MOVE_STEP) + AUTO_MOVE_STEP * probe);
            if (IsMovable(map, b, y) == 1) {
                return 2;
            }
            if (IsMovable(map, (unsigned short)(b + AUTO_MOVE_STEP), y) == 0) {
                blockedSides = (unsigned short)(blockedSides + 2);
            }
        }
        if (blockedSides == 3) {
            return 5;
        }
    }
    return 5;
}

