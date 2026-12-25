#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/wine-drawing.h"
#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/entity.h"
#include "../include/player.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"
#include "../include/frame-buffer.h"

#ifndef C2R_PORT
extern int strcmp(const char *, const char *), sprintf(char *, const char *, ...);
extern char *strcpy(char *, const char *);
#endif
extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern void DrawUIBox24WidthAlpha2(void *, int, int, int, int, int, int);
extern void TextDrawBold(void *, int, int, int, int, int);


/* DrawNpcMenuTitle (0x6ccec). */
void DrawNpcMenuTitle(unsigned mode, int y) {
    int x = GetHScreenSizeX(), s = m_scale;
    int h = GetHScreenSizeY(), t = m_scale;

    if (mode < 2) {
        int boxY;
        int boxX;
        int n;
        char *p;
        int xx;

        x = x - s * 120;
        y = h - t * 120 + y;
        boxY = y + t * 9;
        boxX = x + t * 19;
        DrawUIBox24WidthAlpha2(&I_MainUI24[137], boxX, boxY, t * 202, 25, 255, 0);
        n = Xion.record.npc;
        p = gEntity.entities[n].title;
        if (strcmp(p, "0") == 0) {
            strcpy(TEMPchar.text, gEntity.entities[n].name);
        } else {
            sprintf(TEMPchar.text, "%s %s", p, gEntity.entities[n].name);
        }
        xx = GetHScreenSizeX();
        TextDrawBold(TEMPchar.text, xx + RelPos.values[0],
                     y + RelPos.values[1] + m_scale * 19, 0, m_scale, 1);
        if (mode == 0) {
            int u = m_scale;
            int arrowX = x + u * 190;
            int arrowY = y + u * 29;
            ScreenImage *off = getOffScreen();
            WINE_DrawImage24Fastest(&I_MainUI24[68], arrowX, arrowY, off);
        }
    } else {
        int n;
        char *p;
        int xx;

        x = GetHScreenSizeX();
        s = m_scale;
        x -= s * 120;
        h = GetHScreenSizeY();
        t = m_scale;
        y = h - t * 120 + y;
        DrawUIBox24WidthAlpha2(&I_MainUI24[137], x - t * 5, y + t * 6,
                             t * 248, 25, 255, 0);
        n = Xion.record.npc;
        p = gEntity.entities[n].title;
        if (strcmp(p, "0") == 0) {
            strcpy(TEMPchar.text, gEntity.entities[n].name);
        } else {
            sprintf(TEMPchar.text, "%s %s", p, gEntity.entities[n].name);
        }
        xx = GetHScreenSizeX();
        TextDrawBold(TEMPchar.text, xx + RelPos.values[0],
                     y + RelPos.values[1] + m_scale * 16, 0, m_scale, 1);
    }
}
