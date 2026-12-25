#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/map.h"
#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"
enum { HARBOR_OPTIONS = 2, HARBOR_LABEL_LENGTH = 10, HARBOR_FARE = 5000, ALTERNATE_HARBOR_MAP = 560 };






extern int GetHScreenSizeX(void), GetHScreenSizeY(void), GetMenuStateVal(int);
extern void DrawNpcMenuTitle(int, int), DrawUIBox24Width(void *, int, int, int);
extern void SetTouchArea(int, int, int, int, int, int), TextDraw_F(const char *, int, int, int, int, int, int);
extern void WINESetCursorTarget(int, int, int);
#ifndef C2R_PORT
extern char *strcpy(char *, const char *);
extern int sprintf(char *, const char *, ...);
#endif
/* DrawHarbor 0x712ec, 792 bytes */
void DrawHarbor(void) {
    int x = GetHScreenSizeX() - m_scale * 120;
    int y = GetHScreenSizeY() - m_scale * 120;
    int prices[HARBOR_OPTIONS] = {HARBOR_FARE, 0};
    char labels[HARBOR_OPTIONS][HARBOR_LABEL_LENGTH];
    int i;
    strcpy(labels[0], ppStr.rows[622]);
    strcpy(labels[1], "???");
    if (cumap.id == ALTERNATE_HARBOR_MAP) strcpy(labels[0], ppStr.rows[623]);
    DrawNpcMenuTitle(1, 50);
    for (i = 0; i < HARBOR_OPTIONS; ++i) {
        int dx = i * 105;
        DrawUIBox24Width(&I_Default24[9], x + m_scale * 31 + dx * m_scale, y + m_scale * 125, m_scale * 75);
        SetTouchArea(x + m_scale * 31 + dx * m_scale, y + m_scale * 125, m_scale * 75, I_Default24[9].height, m_scale * 5, i);
        if (prices[i] == 0) {
            if (GetMenuStateVal(2) == i) {
                TextDraw_F(labels[i], x + m_scale * 68 + dx * m_scale + RelPos.values[0], y + m_scale * 138 + RelPos.values[1], 2, 10, m_scale, 1);
                WINESetCursorTarget(x + m_scale * 68 + dx * m_scale, y + m_scale * 150, 170);
            } else {
                TextDraw_F(labels[i], x + m_scale * 68 + dx * m_scale + RelPos.values[0], y + m_scale * 138 + RelPos.values[1], 1, 10, m_scale, 1);
            }
        } else if (GetMenuStateVal(2) == i) {
            TextDraw_F(labels[i], x + m_scale * 68 + dx * m_scale + RelPos.values[0], y + m_scale * 130 + RelPos.values[1], 2, 10, m_scale, 1);
            WINESetCursorTarget(x + m_scale * 68 + dx * m_scale, y + m_scale * 150, 170);
            sprintf(TEMPchar.text, "%d Gold", prices[i]);
            TextDraw_F(TEMPchar.text, x + m_scale * 68 + dx * m_scale + RelPos.values[0], y + m_scale * 146 + RelPos.values[1], 3, 10, m_scale, 1);
        } else {
            TextDraw_F(labels[i], x + m_scale * 68 + dx * m_scale + RelPos.values[0], y + m_scale * 130 + RelPos.values[1], 1, 10, m_scale, 1);
            sprintf(TEMPchar.text, "%d Gold", prices[i]);
            TextDraw_F(TEMPchar.text, x + m_scale * 68 + dx * m_scale + RelPos.values[0], y + m_scale * 146 + RelPos.values[1], 1, 10, m_scale, 1);
        }
    }
}
