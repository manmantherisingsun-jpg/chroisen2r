#include "../include/image.h"
#include "../include/geometry.h"
/* DrawBalloon (0x402c4), called by entity dialogue rendering. */

extern int str_width(const void *input, int scale);
extern void DrawUIBox24Width(void *, int, int, int);
extern void TextDraw_F(const char *, int, int, int, int, int, int);
/* DrawBalloon 0x402c4, 96 bytes */
void DrawBalloon(int x, int y, const char *text) {
    int width = str_width(text, 1);
    DrawUIBox24Width(&I_Default24[20], x - (width + 10) / 2 - RelPos.values[0], y - RelPos.values[1], width + 10);
    TextDraw_F(text, x, y + 2, 5, 10, 1, 1);
}
