#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/wine-drawing.h"
#include "../include/geometry.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"
#include "../include/text.h"
#include "../include/frame-buffer.h"

extern Image24 I_Default24[100];
extern Image24 I_MainUI24[139];
extern Image24 I_Infobg, I_Info;   /* help page background and foreground (16 bytes each in .dynsym) */

extern int GetHScreenSizeX(void), GetHScreenSizeY(void), GetScreenSizeY(void);
extern int GetMenuStateDepth(void), GetMenuStateVal(int);
#ifndef C2R_PORT
extern char *strcpy(char *, const char *);
extern int sprintf(char *, const char *, ...);
#endif
extern void DrawMainBase(int);
extern void DrawMainMenuIcon(int);
extern void DrawUIBox24Width(Image24 *, int, int, int);
extern void DrawDescript(int, int);
extern void DrawVersion(int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);
extern void TextDraw_F(const char *, int, int, int, int, int, int);
extern void TextDrawBold(const char *, int, int, int, int, int);
extern void WINESetCursorTarget(int, int, int);



enum {
    SUBMENU_BUTTONS = 7,   /* settings buttons, two columns */
    HELP_PAGES = 18        /* help pages, shown as "page/18" */
};

/* DrawMainMenuSubMenu 0x5d578, 4544 bytes: the settings buttons (depth <= 2) or the help pages. */
void DrawMainMenuSubMenu(void)
{
    int x = GetHScreenSizeX() - m_scale * 120;
    int y = GetHScreenSizeY() - m_scale * 68;
    int i;
    char text[SUBMENU_BUTTONS][1000];

    strcpy(text[0], ppStr.rows[478]);
    strcpy(text[1], ppStr1.rows[478]);
    strcpy(text[2], ppStr2.rows[478]);
    strcpy(text[3], ppStr3.rows[478]);
    strcpy(text[4], ppStr1.rows[477]);
    strcpy(text[5], ppStr2.rows[477]);
    strcpy(text[6], ppStr3.rows[477]);

    if (GetMenuStateDepth() <= 2) {
        DrawMainBase(3);
        DrawMainMenuIcon(5);
        for (i = 0; i < SUBMENU_BUTTONS; i++) {
            if (GetMenuStateVal(2) == i && GetMenuStateDepth() == 2) {
                DrawUIBox24Width(&I_MainUI24[123], x + m_scale * 27 + (i & 1) * 100 * m_scale, y + (i >> 1) * 45 * m_scale - m_scale * 2 - 1, m_scale * 82);
                TextDraw_F(text[i], x + m_scale * 68 + (i & 1) * 100 * m_scale + RelPos.values[0], y + m_scale * 11 + (i >> 1) * 45 * m_scale + RelPos.values[1], 15, 10, m_scale, 1);
                WINESetCursorTarget(x + m_scale * 68 + (i & 1) * 100 * m_scale, y + m_scale * 23 + (i >> 1) * 45 * m_scale, 170);
            } else {
                DrawUIBox24Width(&I_Default24[9], x + m_scale * 29 + (i & 1) * 100 * m_scale, y + (i >> 1) * 45 * m_scale, m_scale * 78);
                TextDraw_F(text[i], x + m_scale * 68 + (i & 1) * 100 * m_scale + RelPos.values[0], y + m_scale * 11 + (i >> 1) * 45 * m_scale + RelPos.values[1], 1, 10, m_scale, 1);
            }
            SetTouchArea(x + m_scale * 31 + (i & 1) * 100 * m_scale, y + m_scale + (i >> 1) * 45 * m_scale, m_scale * 75, I_Default24[9].height, m_scale * 5, i + 6);
        }
        return;
    }

    /* Help: title, logo and the page arrows. */
    WINE_DrawImage24(&I_MainUI24[63], m_scale * 33, m_scale * 15, I_MainUI24[63].width, I_MainUI24[63].height / 6, 0, I_MainUI24[63].height / 2, 0, 32, getOffScreen());
    WINE_DrawImage24Fastest(&I_Default24[88], m_scale * 20, m_scale * 5, getOffScreen());
    WINE_DrawImage24(&I_Default24[41], GetHScreenSizeX() - m_scale * 26, GetScreenSizeY() - m_scale * 32, I_Default24[41].width / 2, I_Default24[41].height, 0, 0, 0, 32, getOffScreen());
    WINE_DrawImage24(&I_Default24[41], GetHScreenSizeX() + m_scale * 20, GetScreenSizeY() - m_scale * 32, I_Default24[41].width / 2, I_Default24[41].height, I_Default24[41].width / 2, 0, 0, 32, getOffScreen());

    if (GetMenuStateVal(3) == 0) {
        WINE_DrawImage24Fastest(&I_Infobg, GetHScreenSizeX() - I_Infobg.width / 2, GetHScreenSizeY() - I_Infobg.height / 2, getOffScreen());
        WINE_DrawImage24Fastest(&I_Info, GetHScreenSizeX() - I_Info.width / 2, GetHScreenSizeY() - I_Info.height / 2 + 12, getOffScreen());
        TextDrawBold(ppStr1.rows[638], GetHScreenSizeX() + m_scale * 100 + RelPos.values[0], GetHScreenSizeY() - m_scale * 52 + RelPos.values[1], 0xffff, 1, 0);
        TextDrawBold(ppStr1.rows[639], GetHScreenSizeX() + m_scale * 100 + RelPos.values[0], GetHScreenSizeY() - m_scale * 44 + RelPos.values[1], 0xffff, 1, 0);
        TextDrawBold(ppStr1.rows[640], GetHScreenSizeX() - m_scale * 95 + RelPos.values[0], GetHScreenSizeY() + m_scale * 66 + RelPos.values[1], 0xffff, 1, 0);
        TextDrawBold(ppStr1.rows[641], GetHScreenSizeX() + m_scale * 100 + RelPos.values[0], GetHScreenSizeY() + m_scale * 41 + RelPos.values[1], 0xffff, 1, 0);
        TextDrawBold(ppStr1.rows[642], GetHScreenSizeX() + m_scale * 100 + RelPos.values[0], GetHScreenSizeY() + m_scale * 49 + RelPos.values[1], 0xffff, 1, 0);
    } else if (GetMenuStateVal(3) == 1) {
        WINE_DrawImage24Fastest(&I_Infobg, GetHScreenSizeX() - I_Infobg.width / 2, GetHScreenSizeY() - I_Infobg.height / 2, getOffScreen());
        WINE_DrawImage24Fastest(&I_Info, GetHScreenSizeX() - I_Info.width / 2, GetHScreenSizeY() - I_Info.height / 2 + 12, getOffScreen());
        TextDrawBold(ppStr1.rows[644], GetHScreenSizeX() + m_scale * 103 + RelPos.values[0], GetHScreenSizeY() - m_scale * 48 + RelPos.values[1], 0xffff, 1, 0);
        TextDrawBold(ppStr1.rows[645], GetHScreenSizeX() + m_scale * 80 + RelPos.values[0], GetHScreenSizeY() + RelPos.values[1], 0xff8d, 1, 0);
        TextDrawBold(ppStr1.rows[646], GetHScreenSizeX() + m_scale * 103 + RelPos.values[0], GetHScreenSizeY() + m_scale * 48 + RelPos.values[1], 0xffff, 1, 0);
        TextDrawBold(ppStr1.rows[647], GetHScreenSizeX() - m_scale * 95 + RelPos.values[0], GetHScreenSizeY() + m_scale * 66 + RelPos.values[1], 0xffff, 1, 0);
    } else if (GetMenuStateVal(3) == 2) {
        WINE_DrawImage24Fastest(&I_Infobg, GetHScreenSizeX() - I_Infobg.width / 2, GetHScreenSizeY() - I_Infobg.height / 2, getOffScreen());
    } else if (GetMenuStateVal(3) == 3) {
        WINE_DrawImage24Fastest(&I_Infobg, GetHScreenSizeX() - I_Infobg.width / 2, GetHScreenSizeY() - I_Infobg.height / 2, getOffScreen());
        WINE_DrawImage24Fastest(&I_Info, GetHScreenSizeX() - I_Info.width / 2, GetHScreenSizeY() - I_Info.height / 2, getOffScreen());
        TextDrawBold(ppStr2.rows[638], GetHScreenSizeX() - m_scale * 113 + RelPos.values[0], GetHScreenSizeY() - m_scale * 55 + RelPos.values[1], 0xff8d, 1, 2);
        TextDrawBold(ppStr2.rows[639], GetHScreenSizeX() - m_scale * 113 + RelPos.values[0], GetHScreenSizeY() - m_scale * 30 + RelPos.values[1], 0xff8d, 1, 2);
        TextDrawBold(ppStr2.rows[640], GetHScreenSizeX() - m_scale * 113 + RelPos.values[0], GetHScreenSizeY() + m_scale * 40 + RelPos.values[1], 0xff8d, 1, 2);
        TextDrawBold(ppStr2.rows[641], GetHScreenSizeX() - m_scale * 113 + RelPos.values[0], GetHScreenSizeY() + m_scale * 50 + RelPos.values[1], 0xff8d, 1, 2);
        TextDrawBold(ppStr2.rows[642], GetHScreenSizeX() - m_scale * 42 + RelPos.values[0], GetHScreenSizeY() - m_scale * 68 + RelPos.values[1], 0xff8d, 1, 0);
        TextDrawBold(ppStr2.rows[643], GetHScreenSizeX() - m_scale * 25 + RelPos.values[0], GetHScreenSizeY() - m_scale * 68 + RelPos.values[1], 0xff8d, 1, 0);
        TextDrawBold(ppStr2.rows[644], GetHScreenSizeX() + m_scale * 45 + RelPos.values[0], GetHScreenSizeY() - m_scale * 68 + RelPos.values[1], 0xff8d, 1, 0);
        TextDrawBold(ppStr2.rows[645], GetHScreenSizeX() + m_scale * 70 + RelPos.values[0], GetHScreenSizeY() - m_scale * 68 + RelPos.values[1], 0xff8d, 1, 0);
        TextDrawBold(ppStr2.rows[646], GetHScreenSizeX() + m_scale * 95 + RelPos.values[0], GetHScreenSizeY() - m_scale * 68 + RelPos.values[1], 0xff8d, 1, 0);
        TextDrawBold(ppStr2.rows[647], GetHScreenSizeX() + m_scale * 98 + RelPos.values[0], GetHScreenSizeY() - m_scale * 60 + RelPos.values[1], 0xffff, 1, 0);
        TextDrawBold(ppStr2.rows[648], GetHScreenSizeX() + m_scale * 98 + RelPos.values[0], GetHScreenSizeY() - m_scale * 55 + RelPos.values[1], 0xffff, 1, 0);
        TextDrawBold(ppStr2.rows[649], GetHScreenSizeX() + m_scale * 100 + RelPos.values[0], GetHScreenSizeY() - m_scale * 20 + RelPos.values[1], 0xff8d, 1, 0);
        TextDrawBold(ppStr2.rows[650], GetHScreenSizeX() + m_scale * 65 + RelPos.values[0], GetHScreenSizeY() + m_scale * 8 + RelPos.values[1], 0xff8d, 1, 0);
        TextDrawBold(ppStr2.rows[651], GetHScreenSizeX() + m_scale * 65 + RelPos.values[0], GetHScreenSizeY() + m_scale * 18 + RelPos.values[1], 0xffff, 1, 0);
        TextDrawBold(ppStr2.rows[652], GetHScreenSizeX() + m_scale * 78 + RelPos.values[0], GetHScreenSizeY() + m_scale * 52 + RelPos.values[1], 0xff8d, 1, 0);
    } else if (GetMenuStateVal(3) == 4) {
        WINE_DrawImage24Fastest(&I_Infobg, GetHScreenSizeX() - I_Infobg.width / 2, GetHScreenSizeY() - I_Infobg.height / 2, getOffScreen());
    } else if (GetMenuStateVal(3) == 5) {
        WINE_DrawImage24Fastest(&I_Infobg, GetHScreenSizeX() - I_Infobg.width / 2, GetHScreenSizeY() - I_Infobg.height / 2, getOffScreen());
    } else if (GetMenuStateVal(3) == 6) {
        WINE_DrawImage24Fastest(&I_Infobg, GetHScreenSizeX() - I_Infobg.width / 2, GetHScreenSizeY() - I_Infobg.height / 2, getOffScreen());
    } else if (GetMenuStateVal(3) == 7) {
        WINE_DrawImage24Fastest(&I_Infobg, GetHScreenSizeX() - I_Infobg.width / 2, GetHScreenSizeY() - I_Infobg.height / 2, getOffScreen());
    } else if (GetMenuStateVal(3) == 8) {
        WINE_DrawImage24Fastest(&I_Infobg, GetHScreenSizeX() - I_Infobg.width / 2, GetHScreenSizeY() - I_Infobg.height / 2, getOffScreen());
    } else if (GetMenuStateVal(3) == 9) {
        WINE_DrawImage24Fastest(&I_Infobg, GetHScreenSizeX() - I_Infobg.width / 2, GetHScreenSizeY() - I_Infobg.height / 2, getOffScreen());
    } else if (GetMenuStateVal(3) == 10) {
        WINE_DrawImage24Fastest(&I_Infobg, GetHScreenSizeX() - I_Infobg.width / 2, GetHScreenSizeY() - I_Infobg.height / 2, getOffScreen());
    } else if (GetMenuStateVal(3) == 10) {   /* shipped: a second, unreachable page 10 arm */
        WINE_DrawImage24Fastest(&I_Infobg, GetHScreenSizeX() - I_Infobg.width / 2, GetHScreenSizeY() - I_Infobg.height / 2, getOffScreen());
    } else if (GetMenuStateVal(3) == 11) {
        WINE_DrawImage24Fastest(&I_Infobg, GetHScreenSizeX() - I_Infobg.width / 2, GetHScreenSizeY() - I_Infobg.height / 2, getOffScreen());
        WINE_DrawImage24Fastest(&I_Info, GetHScreenSizeX() - I_Info.width / 2, GetHScreenSizeY() - I_Info.height / 2 + 6, getOffScreen());
    } else if (GetMenuStateVal(3) == 12) {
        WINE_DrawImage24Fastest(&I_Infobg, GetHScreenSizeX() - I_Infobg.width / 2, GetHScreenSizeY() - I_Infobg.height / 2, getOffScreen());
    } else if (GetMenuStateVal(3) == 13) {
        WINE_DrawImage24Fastest(&I_Infobg, GetHScreenSizeX() - I_Infobg.width / 2, GetHScreenSizeY() - I_Infobg.height / 2, getOffScreen());
    } else if (GetMenuStateVal(3) == 14) {
        WINE_DrawImage24Fastest(&I_Infobg, GetHScreenSizeX() - I_Infobg.width / 2, GetHScreenSizeY() - I_Infobg.height / 2, getOffScreen());
    } else if (GetMenuStateVal(3) == 15) {
        WINE_DrawImage24Fastest(&I_Infobg, GetHScreenSizeX() - I_Infobg.width / 2, GetHScreenSizeY() - I_Infobg.height / 2, getOffScreen());
    } else if (GetMenuStateVal(3) == 16) {
        WINE_DrawImage24Fastest(&I_Infobg, GetHScreenSizeX() - I_Infobg.width / 2, GetHScreenSizeY() - I_Infobg.height / 2, getOffScreen());
        TextDrawBold(ppStr3.rows[638], GetHScreenSizeX() - m_scale * 90 + RelPos.values[0], GetHScreenSizeY() - m_scale * 60 + RelPos.values[1], 0xffff, 3, 1);
        TextDrawBold(ppStr3.rows[639], GetHScreenSizeX() + m_scale * 6 + RelPos.values[0], GetHScreenSizeY() - m_scale * 60 + RelPos.values[1], 0xffff, 3, 1);
        TextDrawBold(ppStr3.rows[640], GetHScreenSizeX() + m_scale * 98 + RelPos.values[0], GetHScreenSizeY() - m_scale * 60 + RelPos.values[1], 0xffff, 3, 1);
        TextDrawBold(ppStr3.rows[641], GetHScreenSizeX() - m_scale * 83 + RelPos.values[0], GetHScreenSizeY() + RelPos.values[1], 0xffff, 3, 1);
        TextDrawBold(ppStr3.rows[642], GetHScreenSizeX() + m_scale * 6 + RelPos.values[0], GetHScreenSizeY() + RelPos.values[1], 0xffff, 3, 1);
        TextDrawBold(ppStr3.rows[644], GetHScreenSizeX() - m_scale * 90 + RelPos.values[0], GetHScreenSizeY() - m_scale * 46 + RelPos.values[1], 0xffff, 1, 1);
        TextDrawBold(ppStr3.rows[645], GetHScreenSizeX() + m_scale * 6 + RelPos.values[0], GetHScreenSizeY() - m_scale * 46 + RelPos.values[1], 0xffff, 1, 1);
        TextDrawBold(ppStr3.rows[646], GetHScreenSizeX() + m_scale * 98 + RelPos.values[0], GetHScreenSizeY() - m_scale * 46 + RelPos.values[1], 0xffff, 1, 1);
        TextDrawBold(ppStr3.rows[647], GetHScreenSizeX() - m_scale * 83 + RelPos.values[0], GetHScreenSizeY() + m_scale * 15 + RelPos.values[1], 0xffff, 1, 1);
    } else if (GetMenuStateVal(3) == 17) {
        WINE_DrawImage24Fastest(&I_Infobg, GetHScreenSizeX() - I_Infobg.width / 2, GetHScreenSizeY() - I_Infobg.height / 2, getOffScreen());
        TextDraw_F(ppStr1.rows[705], GetHScreenSizeX() - m_scale * 90 + RelPos.values[0], GetHScreenSizeY() - m_scale * 45 + RelPos.values[1] - 20, 1, 10, m_scale, 0);
        TextDraw_F(ppStr1.rows[706], GetHScreenSizeX() - m_scale * 90 + RelPos.values[0], GetHScreenSizeY() - m_scale * 45 + RelPos.values[1] + 26, 1, 10, m_scale, 0);
        TextDraw_F(ppStr1.rows[707], GetHScreenSizeX() - m_scale * 70 + RelPos.values[0], GetHScreenSizeY() - m_scale * 45 + RelPos.values[1] + 52, 1, 10, m_scale, 0);
        TextDraw_F(ppStr1.rows[708], GetHScreenSizeX() - m_scale * 90 + RelPos.values[0], GetHScreenSizeY() - m_scale * 45 + RelPos.values[1] + 88, 1, 10, m_scale, 0);
        TextDraw_F(ppStr1.rows[709], GetHScreenSizeX() - m_scale * 70 + RelPos.values[0], GetHScreenSizeY() - m_scale * 45 + RelPos.values[1] + 114, 1, 10, m_scale, 0);
        TextDraw_F(ppStr1.rows[710], GetHScreenSizeX() - m_scale * 90 + RelPos.values[0], GetHScreenSizeY() - m_scale * 45 + RelPos.values[1] + 150, 1, 10, m_scale, 0);
        DrawVersion(GetHScreenSizeX() - m_scale * 70, GetHScreenSizeY() - m_scale * 45 + 176, 255);
    }

    DrawDescript(0, 5);
    sprintf(TEMPchar.text, "%d/%d", GetMenuStateVal(3) + 1, HELP_PAGES);
    TextDraw_F(TEMPchar.text, GetHScreenSizeX() + RelPos.values[0], GetScreenSizeY() - m_scale * 30 + RelPos.values[1], 1, 10, m_scale, 1);
}
