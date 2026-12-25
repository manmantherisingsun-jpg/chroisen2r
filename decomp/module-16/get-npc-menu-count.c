/* getNPCMenuCount; getSelectedNpcMenu. */

/* getNPCMenuCount 0x6d0d0, 26 bytes */
int getNPCMenuCount(int mask) {
    unsigned bit = 0;
    int count = 0;
    do {
        count += (mask >> (bit & 255)) & 1;
        bit++;
    } while (bit != 25);
    return count;
}

/* getSelectedNpcMenu 0x6d0ea, 38 bytes */
unsigned getSelectedNpcMenu(int mask, int selected) {
    unsigned bit = 0;
    int count = 0;
    do {
        count += (mask >> (bit & 255)) & 1;
        /* The original tests the cumulative count even when this bit is clear. */
        if ((unsigned)count == (unsigned)selected + 1u) return bit;
        bit++;
    } while (bit != 25);
    return (unsigned)-1;
}
