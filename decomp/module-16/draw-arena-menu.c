#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"

enum {
    ARENA_COUNT = 23,      /* arenas listed in the menu */
    ARENA_VISIBLE = 6      /* two columns of three cells */
};

extern int GetHScreenSizeX(void), GetHScreenSizeY(void), GetMenuStateVal(int), GetMenuStateVal2(int);
#ifndef C2R_PORT
extern char *strcpy(char *, const char *);
#endif
extern void DrawSmallBase(int, int, int);
extern void DrawNpcMenuTitle(int, int);
extern void DrawScrollBar(int, int, int, int, int, int);
extern void DrawUIBox24Width(Image24 *, int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);
extern void TextDraw_F(char *, int, int, int, int, int, int);
extern void WINESetCursorTarget(int, int, int);

/* DrawArenaMenu 0x742ac, 1508 bytes: the arena list, two columns of name and description cells. */
void DrawArenaMenu(void)
{
    int x = GetHScreenSizeX() - m_scale * 120;
    int y = GetHScreenSizeY() - m_scale * 120;
    int scroll = GetMenuStateVal2(2);
    int i;
    char name[ARENA_COUNT][1000];
    char info[ARENA_COUNT][1000];

    strcpy(name[0], ppStr.text + 624000);
    strcpy(name[1], ppStr1.text + 624000);
    strcpy(name[2], ppStr2.text + 624000);
    strcpy(name[3], ppStr3.text + 624000);
    strcpy(name[4], ppStr.text + 625000);
    strcpy(name[5], ppStr1.text + 625000);
    strcpy(name[6], ppStr2.text + 625000);
    strcpy(name[7], ppStr3.text + 625000);
    strcpy(name[8], ppStr1.text + 631000);
    strcpy(name[9], ppStr2.text + 631000);
    strcpy(name[10], ppStr3.text + 631000);
    strcpy(name[11], ppStr1.text + 632000);
    strcpy(name[12], ppStr2.text + 632000);
    strcpy(name[13], ppStr3.text + 632000);
    strcpy(name[14], ppStr1.text + 633000);
    strcpy(name[15], ppStr2.text + 633000);
    strcpy(name[16], ppStr3.text + 633000);
    strcpy(name[17], ppStr1.text + 634000);
    strcpy(name[18], ppStr2.text + 634000);
    strcpy(name[19], ppStr3.text + 634000);
    /* Shipped typo: 6435000 for 635000 (retail adds 0x6230b8 to ppStr1). */
    strcpy(name[20], ppStr1.text + 6435000);
    strcpy(name[21], ppStr2.text + 635000);
    strcpy(name[22], ppStr3.text + 635000);
    strcpy(info[0], ppStr.text + 627000);
    strcpy(info[1], ppStr1.text + 627000);
    strcpy(info[2], ppStr2.text + 627000);
    strcpy(info[3], ppStr3.text + 627000);
    strcpy(info[4], ppStr1.text + 628000);
    strcpy(info[5], ppStr2.text + 628000);
    strcpy(info[6], ppStr3.text + 628000);
    strcpy(info[7], ppStr1.text + 629000);
    strcpy(info[8], ppStr2.text + 629000);
    strcpy(info[9], ppStr3.text + 629000);
    strcpy(info[10], ppStr.text + 409000);
    strcpy(info[11], ppStr1.text + 409000);
    strcpy(info[12], ppStr2.text + 409000);
    strcpy(info[13], ppStr3.text + 409000);
    strcpy(info[14], ppStr1.text + 410000);
    strcpy(info[15], ppStr2.text + 410000);
    strcpy(info[16], ppStr3.text + 410000);
    strcpy(info[17], ppStr1.text + 411000);
    strcpy(info[18], ppStr2.text + 411000);
    strcpy(info[19], ppStr3.text + 411000);
    strcpy(info[20], ppStr1.text + 412000);
    strcpy(info[21], ppStr2.text + 412000);
    strcpy(info[22], ppStr3.text + 412000);

    DrawSmallBase(0, 240, 0);
    DrawNpcMenuTitle(1, 0);
    DrawScrollBar(x + m_scale * 218, y + m_scale * 65, m_scale * 160, 12, 3, scroll);

    for (i = 0; i < ARENA_VISIBLE; i++) {
        if (GetMenuStateVal2(2) * 2 + i < ARENA_COUNT) {
            DrawUIBox24Width(&I_Default24[9], x + m_scale * 31 + (i & 1) * 105 * m_scale,
                             y + m_scale * 75 + (i >> 1) * 50 * m_scale, m_scale * 75);
            SetTouchArea(x + m_scale * 31 + (i & 1) * 105 * m_scale, y + m_scale * 75 + (i >> 1) * 50 * m_scale,
                         m_scale * 75, I_Default24[9].height, m_scale * 5, i);
            if (GetMenuStateVal(2) - GetMenuStateVal2(2) * 2 == i) {
                TextDraw_F(name[i + scroll * 2], x + m_scale * 68 + (i & 1) * 105 * m_scale + RelPos.values[0],
                           y + m_scale * 81 + (i >> 1) * 50 * m_scale + RelPos.values[1], 2, 10, m_scale, 1);
                TextDraw_F(info[i + scroll * 2], x + m_scale * 68 + (i & 1) * 105 * m_scale + RelPos.values[0],
                           y + m_scale * 98 + (i >> 1) * 50 * m_scale + RelPos.values[1], 2, 10, m_scale, 1);
                WINESetCursorTarget(x + m_scale * 68 + (i & 1) * 105 * m_scale, y + m_scale * 100 + (i >> 1) * 50 * m_scale, 170);
            } else {
                TextDraw_F(name[i + scroll * 2], x + m_scale * 68 + (i & 1) * 105 * m_scale + RelPos.values[0],
                           y + m_scale * 81 + (i >> 1) * 50 * m_scale + RelPos.values[1], 1, 10, m_scale, 1);
                TextDraw_F(info[i + scroll * 2], x + m_scale * 68 + (i & 1) * 105 * m_scale + RelPos.values[0],
                           y + m_scale * 98 + (i >> 1) * 50 * m_scale + RelPos.values[1], 1, 10, m_scale, 1);
            }
        }
    }
}
