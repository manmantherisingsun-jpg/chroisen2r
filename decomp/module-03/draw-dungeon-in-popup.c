#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/default-images.h"
#include "../include/dungeon.h"
#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/graphics-globals.h"
#include "../include/popup.h"

#ifndef C2R_PORT
extern char *strcpy(char *, const char *);
#endif
extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern int TwoSquare(int count);
extern void DrawUIBox24(Image24 *, int, int, int, int, int);
extern void DrawUIBox24WidthAlpha2(Image24 *, int, int, int, int, int, int);
extern void TextDraw_F(const char *, int, int, int, int, int, int);
extern void TextDrawSentence(const char *, int, int, int, int, int, int, int, int, int, int, int);
extern void DrawSelectBox(int x, int y, int width, int height, signed char border, unsigned char shade, unsigned char alpha);
extern void SetTouchArea(int, int, int, int, int, int), WINESetCursor(int, int, int);

/* DrawDungeonInPopup 0x2c7c0, 800 bytes: dungeon entry choice popup.
   MyDungeon.flags (+0xb2) holds one availability bit per choice, as
   KeyDungeonInPopup checks; unavailable choices draw text row 313 in colour 16. */
void DrawDungeonInPopup(void)
{
    char names[4][50];
    char unavailableNames[4][50];
    int width = m_scale * 200;
    int height = m_scale * 240;
    int x = GetHScreenSizeX() - (width >> 1);
    int y = GetHScreenSizeY() - (height >> 1);
    int i;

    strcpy(names[0], ppStr.rows[312]);
    strcpy(names[1], ppStr1.rows[312]);
    strcpy(names[2], ppStr2.rows[312]);
    strcpy(names[3], ppStr3.rows[312]);
    strcpy(unavailableNames[0], ppStr.rows[313]);
    strcpy(unavailableNames[1], ppStr1.rows[313]);
    strcpy(unavailableNames[2], ppStr2.rows[313]);
    strcpy(unavailableNames[3], ppStr3.rows[313]);
    DrawUIBox24(&I_Default24[10], x, y, width, height, 0);
    int margin = m_scale * 4;
    DrawUIBox24WidthAlpha2(&I_Default24[72], x + margin, y + margin,
                          m_scale * 193, 25, 255, 0);
    int relativeX = RelPos.values[0];
    int centerX = GetHScreenSizeX();
    TextDraw_F(ppStr.rows[314], relativeX + centerX,
               y + RelPos.values[1] + m_scale * 14, 9, 10, m_scale, 1);
    int scale = m_scale;
    TextDrawSentence(ppStr.rows[315], x + RelPos.values[0] + m_scale * 10,
                     y + RelPos.values[1] + scale * 45, scale * 200, scale * 17,
                     0xffff, 0xf81f, 0, 3, 0, m_scale, 0);
    for (i = 0; i < 4; i++) {
        if (PopupState.values[0] == i) {
            DrawSelectBox(GetHScreenSizeX() - m_scale * 90, y + m_scale * 84 + i * 37 * m_scale,
                          m_scale * 180, m_scale * 33, 0, 32, 255);
            WINESetCursor(GetHScreenSizeX(), y + m_scale * 98 + i * 37 * m_scale, 170);
        } else {
            DrawUIBox24(&I_Default24[8], GetHScreenSizeX() - m_scale * 90,
                        y + m_scale * 84 + i * 37 * m_scale, m_scale * 180, m_scale * 33, 0);
        }
        if ((MyDungeon.flags & TwoSquare(i)) == 0) {
            TextDraw_F(unavailableNames[i], GetHScreenSizeX() + RelPos.values[0],
                       y + m_scale * 94 + i * 37 * m_scale + RelPos.values[1], 1, 16, m_scale, 1);
        } else {
            TextDraw_F(names[i], GetHScreenSizeX() + RelPos.values[0],
                       y + m_scale * 94 + i * 37 * m_scale + RelPos.values[1], 1, 10, m_scale, 1);
        }
        SetTouchArea(GetHScreenSizeX() - m_scale * 90, y + m_scale * 83 + i * 37 * m_scale,
                     m_scale * 180, m_scale * 35, m_scale * 3, i);
    }
}
