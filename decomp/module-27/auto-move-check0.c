struct Map;
extern int IsMovable(struct Map *map, int x, int y);

/* AutoMoveCheck0 0x93a4a, 152 bytes */
int AutoMoveCheck0(struct Map *map, int x, int y)
{
    unsigned short step;
    unsigned short blocked = 0;
    for (step = 0; step < 15; step++) {
        if (blocked != 1) {
            unsigned short probeX = (x - 10) - 10 * step;
            if (IsMovable(map, probeX, y) == 1) return 2;
            if (IsMovable(map, probeX, (unsigned short)(y + 10)) == 0) blocked++;
        }
        if (blocked <= 1) {
            unsigned short probeX = (x + 10) + 10 * step;
            if (IsMovable(map, probeX, y) == 1) return 1;
            if (IsMovable(map, probeX, (unsigned short)(y + 10)) == 0) blocked += 2;
        }
        if (blocked == 3) return 5;
    }
    return 5;
}

/* AutoMoveCheck2 0x93b7a, 152 bytes */
int AutoMoveCheck2(struct Map *map, int x, int y)
{
    unsigned short step;
    unsigned short blocked = 0;
    for (step = 0; step < 15; step++) {
        if (blocked != 1) {
            unsigned short probeX = (x - 10) - 10 * step;
            if (IsMovable(map, probeX, y) == 1) return 1;
            if (IsMovable(map, probeX, (unsigned short)(y - 10)) == 0) blocked++;
        }
        if (blocked <= 1) {
            unsigned short probeX = (x + 10) + 10 * step;
            if (IsMovable(map, probeX, y) == 1) return 2;
            if (IsMovable(map, probeX, (unsigned short)(y - 10)) == 0) blocked += 2;
        }
        if (blocked == 3) return 5;
    }
    return 5;
}
