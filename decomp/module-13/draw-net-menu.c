#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/wine-drawing.h"
#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"
#include "../include/options.h"
#include "../include/frame-buffer.h"

enum {
    NET_MENU_ITEMS = 5,
    NET_SUB_MENU_ITEMS = 3
};

extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern int GetPopup(void), GetMenuStateDepth(void), GetMenuStateVal(int);
#ifndef C2R_PORT
extern char *strcpy(char *, const char *);
extern int sprintf(char *, const char *, ...);
#endif
extern void DrawUIBox24alpha(Image24 *, int, int, int, int, int, int);
extern void DrawUIBox24(Image24 *, int, int, int, int, int);
extern void DrawUIBox24Width(Image24 *, int, int, int);


extern void TextDraw_F(const char *, int, int, int, int, int, int);
extern int TextDrawSentence(char *text, int x, int y, int width, int lineHeight, int color,
    int outline, int hideCode, int windowEnd, int windowOffset, int scale, int center);
extern void WINESetCursorTarget(int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);
extern void DrawPresentBox(void), DrawDungeonRecordSearch(void);

/* DrawNetMenu 0x5e738, 1652 bytes */
void DrawNetMenu(void)
{
    char subText[NET_SUB_MENU_ITEMS][1000];
    char menuText[NET_MENU_ITEMS][1000];
    int x = GetHScreenSizeX() - m_scale * 120;
    int y = GetHScreenSizeY() - m_scale * 120;
    int i;
    strcpy(menuText[0], ppStr.rows[479]);
    strcpy(menuText[1], ppStr1.rows[479]);
    strcpy(menuText[2], ppStr2.rows[479]);
    strcpy(menuText[3], ppStr3.rows[479]);
    strcpy(menuText[4], ppStr3.rows[480]);
    strcpy(subText[0], ppStr.rows[480]);
    strcpy(subText[1], ppStr1.rows[480]);
    strcpy(subText[2], ppStr2.rows[480]);
    if (GetPopup() == 0) {
        int top;
        if (GetMenuStateDepth() == 4 && GetMenuStateVal(2) == 3)
            DrawUIBox24alpha(&I_Default24[10], GetHScreenSizeX() - m_scale * 100, GetHScreenSizeY() - m_scale * 120,
                m_scale * 200, m_scale * 240, 225, 0);
        else
            DrawUIBox24alpha(&I_Default24[10], GetHScreenSizeX() - m_scale * 120, GetHScreenSizeY() - m_scale * 120,
                m_scale * 240, m_scale * 240, 225, 0);
        WINE_DrawImage24Fastest(&I_Default24[88], GetHScreenSizeX() - m_scale * 40, GetHScreenSizeY() - m_scale * 117, getOffScreen());
        {
            int stripX = GetHScreenSizeX() - m_scale * 27;
            int stripY = GetHScreenSizeY() - m_scale * 106;
            int width;
            short stripHeight;
            void *screen;
            width = I_MainUI24[63].width;
            stripHeight = I_MainUI24[63].height;
            screen = getOffScreen();
            WINE_DrawImage24(&I_MainUI24[63], stripX, stripY, width, (short)(stripHeight / 6), 0, 5 * stripHeight / 6, 0, 32, screen);
        }
        if (GetMenuStateDepth() == 2) {
            DrawUIBox24(&I_Default24[10], x + m_scale * 31, y + m_scale * 40, m_scale * 180, m_scale * 20, 0);
            sprintf(TEMPchar.text, "%s|03%s|", ppStr.rows[481], (char *)MyOption.record.userId);
            TextDraw_F(TEMPchar.text, x + m_scale * 120 + RelPos.values[0], y + m_scale * 44 + RelPos.values[1], 1, 10, m_scale, 1);
            top = y + m_scale * 25;
            for (i = 0; i < NET_MENU_ITEMS; i++) {
                /* Two columns 105 px apart, rows 50 px apart. */
                if (GetMenuStateVal(2) == i && GetMenuStateDepth() == 2) {
                    DrawUIBox24Width(&I_MainUI24[123], x + m_scale * 30 + i % 2 * 105 * m_scale - 1,
                        top + m_scale * 66 + i / 2 * 50 * m_scale - 1, m_scale * 79);
                    TextDrawSentence(menuText[i], x + m_scale * 68 + i % 2 * 105 * m_scale + RelPos.values[0],
                        top + m_scale * 86 + i / 2 * 50 * m_scale + RelPos.values[1], m_scale * 75, 22, 15, 10, 2, 255, 255, m_scale, 1);
                    WINESetCursorTarget(x + m_scale * 68 + i % 2 * 105 * m_scale, top + m_scale * 92 + i / 2 * 50 * m_scale, 170);
                } else {
                    DrawUIBox24Width(&I_Default24[9], x + m_scale * 31 + i % 2 * 105 * m_scale,
                        top + m_scale * 68 + i / 2 * 50 * m_scale, m_scale * 75);
                    TextDrawSentence(menuText[i], x + m_scale * 68 + i % 2 * 105 * m_scale + RelPos.values[0],
                        top + m_scale * 86 + i / 2 * 50 * m_scale + RelPos.values[1], m_scale * 75, 22, 1, 10, 2, 255, 255, m_scale, 1);
                }
                SetTouchArea(x + m_scale * 31 + i % 2 * 105 * m_scale, top + m_scale * 65 + i / 2 * 50 * m_scale,
                    m_scale * 75, m_scale * 45, 0, i);
            }
        } else if (GetMenuStateDepth() > 2) {
            switch (GetMenuStateVal(2)) {
            case 1:
                for (i = 0; i < NET_SUB_MENU_ITEMS; i++) {
                    /* Boxes centre on x + 120: the selected box is 2 px further left. */
                    if (GetMenuStateVal(3) == i) {
                        DrawUIBox24Width(&I_MainUI24[123], x + m_scale * 118 - m_scale * 37, y + m_scale * 66 + i * 50 * m_scale, m_scale * 79);
                        TextDraw_F(subText[i], x + m_scale * 120 + RelPos.values[0],
                            y + m_scale * 80 + i * 50 * m_scale + RelPos.values[1], 3, 10, m_scale, 1);
                        WINESetCursorTarget(x + m_scale * 120, y + m_scale * 92 + i * 50 * m_scale, 170);
                    } else {
                        DrawUIBox24Width(&I_Default24[9], x + m_scale * 120 - m_scale * 37, y + m_scale * 68 + i * 50 * m_scale, m_scale * 75);
                        TextDraw_F(subText[i], x + m_scale * 120 + RelPos.values[0],
                            y + m_scale * 80 + i * 50 * m_scale + RelPos.values[1], 1, 10, m_scale, 1);
                    }
                    SetTouchArea(x + m_scale * 120 - m_scale * 37, y + m_scale * 67 + i * 50 * m_scale, m_scale * 75, m_scale * 45, 0, i);
                }
                break;
            case 2:
                DrawPresentBox();
                break;
            case 3:
                DrawDungeonRecordSearch();
                break;
            }
        }
    }
}
