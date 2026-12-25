#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/graphics-globals.h"
#include "../include/popup.h"
#include "../include/image.h"

extern Image24 I_Default24[100];
extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern void DrawUIBox24(Image24 *, int, int, int, int, int);
extern void DrawSelectBox(int x, int y, int width, int height, signed char border, unsigned char shade, unsigned char alpha);
extern void TextDrawBold(const char *, int, int, int, int, int);
extern int TextDrawSentence(const char *, int, int, int, int, int, int, int, int, int, int, int);
extern void TextDraw_F(const char *, int, int, int, int, int, int);
extern void WINESetCursorTarget(int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);
#ifndef C2R_PORT
extern int sprintf(char *, const char *, ...);
extern char *strcpy(char *, const char *);
#endif

/* DrawExtreamModeCall2 0x23658, 1146 bytes: the extreme-mode explanation
   (five wrapped paragraphs) with two buttons below. */
void DrawExtreamModeCall2(void)
{
    int height = m_scale * 220;
    int x = GetHScreenSizeX() - m_scale * 110;
    int y = GetHScreenSizeY() - (height >> 1);
    int lineHeight = m_scale * 16;
    int lines;
    char text[256];

    DrawUIBox24(&I_Default24[10], x, y, m_scale * 220, height, 0);
    TextDrawBold("Extream Mode", x + RelPos.values[0] + m_scale * 110, y + RelPos.values[1] + m_scale * 10, 0xffff, m_scale, 1);
    lines = TextDrawSentence(ppStr.rows[276], x + RelPos.values[0] + m_scale * 10, y + RelPos.values[1] + m_scale * 30, 400, 34, 0xffff, 0xf81f, 0, 255, 255, m_scale, 0);
    sprintf(text, "%s%s", ppStr.rows[277], ppStr1.rows[277]);
    lines += TextDrawSentence(text, x + RelPos.values[0] + m_scale * 10, y + RelPos.values[1] + m_scale * 30 + lines * lineHeight, 400, 34, 0xffff, 0xf81f, 0, 255, 255, m_scale, 0);
    sprintf(text, "%s%s", ppStr.rows[278], ppStr1.rows[278]);
    lines += TextDrawSentence(text, x + RelPos.values[0] + m_scale * 10, y + RelPos.values[1] + m_scale * 30 + lines * lineHeight, 400, 34, 0xffff, 0xf81f, 0, 255, 255, m_scale, 0);
    strcpy(text, ppStr.rows[279]);
    lines += TextDrawSentence(text, x + RelPos.values[0] + m_scale * 10, y + RelPos.values[1] + m_scale * 30 + lines * lineHeight, 400, 34, 0xffff, 0xf81f, 0, 255, 255, m_scale, 0);
    sprintf(text, "%s%s", ppStr.rows[280], ppStr1.rows[280]);
    TextDrawSentence(text, x + RelPos.values[0] + m_scale * 10, y + RelPos.values[1] + m_scale * 30 + lines * lineHeight, 400, 34, 0xffff, 0xf81f, 0, 255, 255, m_scale, 0);
    DrawSelectBox(x + m_scale * 25 + PopupState.values[0] % 2 * 96 * m_scale, y + height - m_scale * 40, m_scale * 73, m_scale * 30, 0, 32, 255);
    DrawUIBox24(&I_Default24[8], x + m_scale * 25 + (1 - PopupState.values[0] % 2) * 96 * m_scale, y + height - m_scale * 40, m_scale * 73, m_scale * 30, 0);
    WINESetCursorTarget(x + m_scale * 61 + PopupState.values[0] % 2 * 96 * m_scale, y + height - m_scale * 20, 170);
    TextDraw_F(ppStr.rows[203], x + m_scale * 61 + RelPos.values[0], y + height - m_scale * 31 + RelPos.values[1], 1, 10, m_scale, 1);
    TextDraw_F(ppStr1.rows[203], x + m_scale * 158 + RelPos.values[0], y + height - m_scale * 31 + RelPos.values[1], 1, 10, m_scale, 1);
    SetTouchArea(x + m_scale * 25, y + height - m_scale * 40, m_scale * 73, m_scale * 30, 5, 0);
    /* the second button sits one 96-pixel step to the right of the first */
    SetTouchArea(x + m_scale * 25 + m_scale * 96, y + height - m_scale * 40, m_scale * 73, m_scale * 30, 5, 1);
}
