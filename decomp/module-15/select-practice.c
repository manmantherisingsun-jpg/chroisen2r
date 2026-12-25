#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/graphics-globals.h"


extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern void TextDraw_F(const char *, int, int, int, int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);
#ifndef C2R_PORT
extern void *memset(void *, int, unsigned);
#endif

#define SELECT(name, title, top, heading, footer, up, down, buttons, shift) \
void name(int selected, int first) { \
    int x = GetHScreenSizeX() + RelPos.values[0]; \
    int y = GetHScreenSizeY() + RelPos.values[1] + shift; \
    TextDraw_F(ppStr.text + title, x, y + heading, 6, 10, m_scale, 1); \
    int row = 0; \
    int row_y = y + top; \
    do { \
        memset(TEMPchar.text, 0, 50); \
        TextDraw_F(TEMPchar.text, x, row_y, 1, 10, m_scale, 1); \
        SetTouchArea(x - 50, row_y - 5, 99, 21, 0, row); \
        row++; row_y += 20; \
    } while (row != 7); \
    memset(TEMPchar.text, 0, 50); \
    TextDraw_F(TEMPchar.text, x, y + top + (selected - first) * 20, 6, 10, m_scale, 1); \
    TextDraw_F(ppStr.text + 0x7dfa0, x, y + footer, 6, 10, m_scale, 1); \
    SetTouchArea(x + 68, y + up, 25, 75, 0, 7); \
    SetTouchArea(x + 68, y + down, 25, 75, 0, 8); \
    SetTouchArea(x - 70, y + buttons, 70, 28, 0, 9); \
    SetTouchArea(x, y + buttons, 70, 28, 0, 10); \
}
/* SelectPractice 0x68af4, 356 bytes */
SELECT(SelectPractice, 0x7d7d0, -64, -95, 83, -75, 0, 75, 0)
/* SelectDungeon 0x68c58, 360 bytes */
SELECT(SelectDungeon, 0x7dbb8, -64, -90, 83, -75, 0, 75, 10)
