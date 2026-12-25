#include "../include/map.h"

/* MovePosY.
 * Coordinate stores wrap at sixteen bits.
 * Services may mutate the coordinate owners between successive probes.
 */
extern int IsMovable(const Map *map, int x, int y);
extern int AutoMoveCheck0(const Map *map, int x, int y);
extern int AutoMoveCheck2(const Map *map, int x, int y);
extern int IsMovableEnemy(int x, int y, int direction, int mode);

int MovePosY(const Map *map, int delta, unsigned short *x,
             unsigned short *y, int mode)
{
    unsigned short height;
    unsigned short oldY;
    unsigned short nextY;
    int step;
    int limit;
    int slide;

    height = map->height;
    if (delta > 0) {
        limit = (unsigned short)(height * 20) - 7;
        step = 0;
        do {
            if (IsMovable(map, *x, *y + 8) == 0) {
                slide = AutoMoveCheck2(map, *x, *y + 8);
                if (slide == 5) {
                    return step != 0;
                }
                if (slide == 1) {
                    if (IsMovableEnemy(*x, *y, 3, mode) != 0) {
                        *x = *x - 1;
                    }
                } else {
                    if (IsMovableEnemy(*x, *y, 1, mode) != 0) {
                        *x = *x + 1;
                    }
                }
            } else if (IsMovable(map, *x + 8, *y + 1) == 0) {
                if (IsMovable(map, *x - 6, *y + 1) == 1) {
                    if (IsMovableEnemy(*x, *y, 3, mode) != 0) {
                        *x = *x - 1;
                    }
                }
            } else {
                if (IsMovable(map, *x - 6, *y + 1) == 0) {
                    if (IsMovable(map, *x + 8, *y + 1) == 1) {
                        if (IsMovableEnemy(*x, *y, 1, mode) != 0) {
                            *x = *x + 1;
                        }
                    }
                } else {
                    if (IsMovableEnemy(*x, *y, 2, mode) == 0) {
                        return step != 0;
                    }
                    oldY = *y;
                    nextY = oldY + 1;
                    *y = nextY;
                    if (nextY >= limit) {
                        *y = oldY;
                        return step != 0;
                    }
                }
            }
            step++;
        } while (step != delta);
    } else {
        for (step = 0; step != delta; step--) {
            if (IsMovable(map, *x, *y - 8) == 0) {
                slide = AutoMoveCheck0(map, *x, *y - 8);
                if (slide == 5) {
                    return step != 0;
                }
                if (slide == 1) {
                    if (IsMovableEnemy(*x, *y, 1, mode) != 0) {
                        *x = *x + 1;
                    }
                } else {
                    if (IsMovableEnemy(*x, *y, 3, mode) != 0) {
                        *x = *x - 1;
                    }
                }
            } else if (IsMovable(map, *x + 8, *y - 1) == 0) {
                if (IsMovable(map, *x - 6, *y - 1) == 1) {
                    if (IsMovableEnemy(*x, *y, 3, mode) != 0) {
                        *x = *x - 1;
                    }
                }
            } else {
                if (IsMovable(map, *x - 6, *y - 1) == 0) {
                    if (IsMovable(map, *x + 8, *y - 1) == 1) {
                        if (IsMovableEnemy(*x, *y, 1, mode) != 0) {
                            *x = *x + 1;
                        }
                    }
                } else {
                    if (IsMovableEnemy(*x, *y, 0, mode) != 0) {
                        *y = *y - 1;
                    }
                    /* The lower bound is checked even when the service refuses. */
                    if (*y < 7) {
                        *y = *y + 1;
                        return step != 0;
                    }
                }
            }
        }
    }
    return 1;
}
