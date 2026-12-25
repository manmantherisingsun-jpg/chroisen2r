#ifdef C2R_PORT
#include <stdio.h>
#endif

#include "../include/geometry.h"
#include "../include/graphics-globals.h"

#ifndef C2R_PORT
extern int sprintf(char *, const char *, ...);
#endif
extern void TextDraw_F(const char *, int, int, int, int, int, int);
void DrawDigitTimer(int ticks, int x, int y) {
    char text[256];
    int fraction = (ticks % 12) * 100 / 12;
    int seconds = ticks / 12;
    int remainder;
    int minutes;
    if (seconds == 0) {
        minutes = 0;
        remainder = 0;
    } else {
        remainder = seconds % 60;
        minutes = seconds / 60;
    }
    sprintf(text, "%03d:%02d.%02d", minutes, remainder, fraction);
    TextDraw_F(text, x + m_scale * 7 + RelPos.values[0], y + RelPos.values[1], 1, 11, m_scale, 0);
}
