#include "../include/image.h"
/* DrawScrollBar (0x7160c), DrawHScrollBar (0x74f24): menu scroll indicators. */
extern void DrawUIBox24HeightAlpha(void *, int, int, int, int);
extern void DrawUIBox24Height(void *, int, int, int);
extern void DrawUIBox24WidthAlpha(void *, int, int, int, int, int);
extern void DrawUIBox24Width(void *, int, int, int);
/* DrawScrollBar 0x7160c, 88 bytes */
void DrawScrollBar(int x, int y, int height, int total, int shown, int offset) {
    int start = offset * height / total;
    int length = shown * height / total;
    void *image = &I_Default24[30];
    DrawUIBox24HeightAlpha(image, x, y, height, 100);
    DrawUIBox24Height(image, x, y + start, length);
}
/* DrawHScrollBar 0x74f24, 96 bytes */
void DrawHScrollBar(int x, int y, int width, int total, int shown, int offset) {
    if (total > 0) {
        int start = offset * width / total;
        int length = shown * width / total;
        void *image = &I_Default24[31];
        DrawUIBox24WidthAlpha(image, x, y, width, 100, 0);
        DrawUIBox24Width(image, x + start, y, length);
    }
}
