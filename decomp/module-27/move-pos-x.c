/* MovePosX: walk an actor `delta` pixels along x on a collision map, sliding up or down
 * around corners. Halfword coordinates wrap; callbacks may change them between probes.
 */
extern int IsMovable(const unsigned short *map, int x, int y);
extern int AutoMoveCheck1(const unsigned short *map, int x, int y);
extern int AutoMoveCheck3(const unsigned short *map, int x, int y);
extern int IsMovableEnemy(int x, int y, int direction, int mode);

enum { DIR_UP = 0, DIR_RIGHT = 1, DIR_DOWN = 2, DIR_LEFT = 3 };

int MovePosX(const unsigned short *map, int delta, unsigned short *x, unsigned short *y, int mode)
{
    unsigned short width = map[1];
    unsigned short oldX;
    int step;
    int limit;
    int slide;

    if (delta > 0) {
        limit = (unsigned short)(width * 20) - 7;
        step = 0;
        do {
            if (IsMovable(map, *x + 8, *y) == 0) {
                slide = AutoMoveCheck1(map, *x + 8, *y);
                if (slide == 5)
                    return step != 0;
                if (slide == 1) {
                    if (IsMovableEnemy(*x, *y, DIR_DOWN, mode))
                        *y = *y + 1;
                } else {
                    if (IsMovableEnemy(*x, *y, DIR_UP, mode))
                        *y = *y - 1;
                }
            } else if (IsMovable(map, *x + 1, *y + 8) == 0) {
                if (IsMovable(map, *x + 1, *y - 6) == 1) {
                    if (IsMovableEnemy(*x, *y, DIR_UP, mode))
                        *y = *y - 1;
                }
            } else if (IsMovable(map, *x + 1, *y - 6) == 0) {
                if (IsMovable(map, *x + 1, *y + 8) == 1) {
                    if (IsMovableEnemy(*x, *y, DIR_DOWN, mode))
                        *y = *y + 1;
                }
            } else {
                if (IsMovableEnemy(*x, *y, DIR_RIGHT, mode) == 0)
                    return step != 0;
                oldX = *x;
                *x = oldX + 1;
                if (*x >= limit) {
                    *x = oldX;
                    return step != 0;
                }
            }
            step++;
        } while (step != delta);
    } else {
        for (step = 0; step != delta; step--) {
            if (IsMovable(map, *x - 8, *y) == 0) {
                slide = AutoMoveCheck3(map, *x - 8, *y);
                if (slide == 5)
                    return step != 0;
                if (slide == 1) {
                    if (IsMovableEnemy(*x, *y, DIR_UP, mode))
                        *y = *y - 1;
                } else {
                    if (IsMovableEnemy(*x, *y, DIR_DOWN, mode))
                        *y = *y + 1;
                }
            } else if (IsMovable(map, *x - 1, *y + 8) == 0) {
                if (IsMovable(map, *x - 1, *y - 6) == 1) {
                    if (IsMovableEnemy(*x, *y, DIR_UP, mode))
                        *y = *y - 1;
                }
            } else if (IsMovable(map, *x - 1, *y - 6) == 0) {
                if (IsMovable(map, *x - 1, *y + 8) == 1) {
                    if (IsMovableEnemy(*x, *y, DIR_DOWN, mode))
                        *y = *y + 1;
                }
            } else {
                if (IsMovableEnemy(*x, *y, DIR_LEFT, mode))
                    *x = *x - 1;
                if (*x < 7) {
                    *x = *x + 1;
                    return step != 0;
                }
            }
        }
    }
    return 1;
}
