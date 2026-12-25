/* GetTouchArea 0x85cdc, 156 bytes.
   A hit in the main table is handled before the extra pair is scanned. */
extern signed char TouchAreaCount;
extern short TouchArea[50][4];
extern short TouchAreaEx[2][4];

int GetTouchArea(int x, int y) {
    int i;
    unsigned char answer;
    for (i = 0; i <= TouchAreaCount; i++) {
        if (TouchArea[i][3] < y) continue;
        if (TouchArea[i][1] > y) continue;
        if (TouchArea[i][2] < x) continue;
        if (TouchArea[i][0] <= x) goto found;
    }
    goto scanExtra;
found:
    answer = (unsigned char)i;
    goto done;
scanExtra:
    for (i = 0; i != 2; i++) {
        if (TouchAreaEx[i][3] < y) goto missExtra;
        if (TouchAreaEx[i][1] > y) goto missExtra;
        if (TouchAreaEx[i][2] < x) goto missExtra;
        if (TouchAreaEx[i][0] > x) goto missExtra;
        answer = i == 0 ? 50 : 255;
        goto done;
    missExtra:;
    }
    answer = 254;
    goto done;
done:
    return (signed char)answer;
}
