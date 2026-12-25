#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/primitive.h"
#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/graphics-globals.h"
#include "../include/popup.h"
#include "../include/image.h"

extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
#ifndef C2R_PORT
extern char *strcpy(char *, const char *);
#endif
extern void DrawUIBox24(Image24 *, int, int, int, int, int);
extern void DrawSelectBox(int x, int y, int width, int height, signed char border, unsigned char shade, unsigned char alpha);
extern void TextDrawBold(const char *, int, int, int, int, int);
extern void TextDrawSentence(const char *, int, int, int, int, int, int, int, int, int, int, int);
extern void TextDraw_F(const char *, int, int, int, int, int, int);
extern void WINESetCursor(int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);

/* DrawBossAlert 0x7da3c, 632 bytes */
void DrawBossAlert(void)
{
    char labels[4][50]; /* three option labels; retail reserves a fourth row */
    int width = m_scale * 180;
    int height = m_scale * 210;
    int x = GetHScreenSizeX() - (width >> 1);
    int y = GetHScreenSizeY() - (height >> 1);
    int i;

    strcpy(labels[0], ppStr.rows[630]);
    strcpy(labels[1], ppStr1.rows[630]);
    strcpy(labels[2], ppStr2.rows[630]);
    DrawUIBox24(&I_Default24[10], x, y, width, height, 0);
    if ((PopupFrame.value / 6) & 1)
        TextDrawBold("|07ALERT!!!|", RelPos.values[0] + GetHScreenSizeX(), y + RelPos.values[1] + m_scale * 10,
                     0xffff, m_scale, 1);
    TextDrawSentence(ppStr.rows[631], x + RelPos.values[0] + m_scale * 10, y + RelPos.values[1] + m_scale * 30,
                     m_scale * 160, m_scale * 17, 0xffff, 0xf81f, 0, 3, 0, m_scale, 0);
    for (i = 0; i < 3; i++) {
        if (PopupState.values[0] == i) {
            DrawSelectBox(GetHScreenSizeX() + m_scale * -70, y + m_scale * 85 + i * 40 * m_scale, m_scale * 140,
                          m_scale * 35, 0, 0x20, 0xff);
            WINESetCursor(GetHScreenSizeX(), y + m_scale * 105 + i * 40 * m_scale, 0xaa);
        } else {
            DrawUIBox24(&I_Default24[8], GetHScreenSizeX() + m_scale * -70, y + m_scale * 85 + i * 40 * m_scale,
                        m_scale * 140, m_scale * 35, 0);
        }
        TextDraw_F(labels[i], GetHScreenSizeX() + RelPos.values[0], y + m_scale * 96 + i * 40 * m_scale + RelPos.values[1],
                   1, 10, m_scale, 1);
        SetTouchArea(GetHScreenSizeX() + m_scale * -70, y + m_scale * 85 + i * 40 * m_scale, m_scale * 140, m_scale * 35,
                     m_scale * 3, i);
    }
    PopupFrame.value++;
}
