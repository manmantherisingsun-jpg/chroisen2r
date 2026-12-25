/* getCrossArea 0x85320, 116 bytes */
unsigned char getCrossArea(int x, int y, int x1, int y1, int x2, int y2)
{
    int left = x2;
    int top = y2;
    int right = x2;
    int bottom = y2;
    int vertical;
    int cross;
    unsigned char result;
    if (left > x1) left = x1;
    if (top > y1) top = y1;
    if (right < x1) right = x1;
    if (bottom < y1) bottom = y1;
    vertical = x * (bottom - top);
    cross = y * (left - right) + vertical;
    result = 0;
    if (cross < left * bottom - top * right) result = 2;
    if ((right - left) * y + vertical < right * bottom - top * left) {
        result++;
    } else if (result == 0) {
        result = 1;
        goto done;
    }
    if (result == 1) result = 0;
done:
    return result;
}
