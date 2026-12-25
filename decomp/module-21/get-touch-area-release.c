extern short TouchAreaRelease[3][8];

/* GetTouchAreaRelease 0x84ff8, 64 bytes.
   guess: the non-negative test is real source. GCC erases it because i starts
   at 0 and signed overflow is undefined, so the binary has no compare. An
   unbounded for(;;) leaves the row offset in a different register. */
signed char GetTouchAreaRelease(int x, int y) {
    int i;
    for (i = 0; i >= 0; i++) {
        if (TouchAreaRelease[i][3] < y) continue;
        if (TouchAreaRelease[i][1] > y) continue;
        if (TouchAreaRelease[i][2] < x) continue;
        if (TouchAreaRelease[i][0] <= x) break;
    }
    return i;
}
