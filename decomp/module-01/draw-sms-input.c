#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/wine-drawing.h"
#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/language.h"
#include "../include/graphics-globals.h"
#include "../include/popup.h"
#include "../include/sms-info.h"

struct FrameBuffer;


extern int  frame;

extern int GetHScreenSizeX(void);
extern int GetHScreenSizeY(void);

extern void DrawUIBox24(Image24 *image, int x, int y, int width, int height, int flag);
extern void TextDraw_F(const char *text, int x, int y, int mode, int color, int scale, int flag);

extern void SetTouchArea(int x, int y, int width, int height, int padding, int index);
extern void WINESetCursor(int x, int y, int alpha);
#ifndef C2R_PORT
extern char *strcpy(char *destination, const char *source);
extern int sprintf(char *destination, const char *format, ...);
#endif

/* DrawSMSInput 0x16964, 1022 bytes */
void DrawSMSInput(void)
{
    char buttonText[50];
    int x, y;
    ScreenImage *buffer;
    strcpy(buttonText, ppStr.rows[205]);
    x = GetHScreenSizeX();
    y = GetHScreenSizeY();
    DrawUIBox24(&I_Default24[10], x - 75, y - 90, 150, 180, 0);
    x = GetHScreenSizeX();
    y = GetHScreenSizeY();
    TextDraw_F(ppStr.rows[206], x, y - 80, 1, 9, m_scale, 1);
    x = GetHScreenSizeX();
    y = GetHScreenSizeY();
    TextDraw_F(ppStr.rows[207], x - 65, y - 50, 1, 9, m_scale, 0);
    x = GetHScreenSizeX();
    y = GetHScreenSizeY();
    TextDraw_F(ppStr.rows[208], x - 25, y - 30, 1, 9, m_scale, 0);
    x = GetHScreenSizeX();
    y = GetHScreenSizeY();
    buffer = getOffScreen();
    WINE_DrawImage24Fastest(&I_Option24[4], x - 45, y - 30, buffer);
    x = GetHScreenSizeX();
    y = GetHScreenSizeY();
    buffer = getOffScreen();
    WINE_DrawImage24Fastest(&I_Option24[4], x - 3, y - 30, buffer);
    if (smsinfo.sex < 2) {
        x = GetHScreenSizeX() - 45 + smsinfo.sex * 42;
        y = GetHScreenSizeY();
        buffer = getOffScreen();
        WINE_DrawImage24Fastest(&I_Option24[3], x, y - 33, buffer);
    }
    x = GetHScreenSizeX();
    y = GetHScreenSizeY();
    TextDraw_F(ppStr.rows[209], x - 65, y, 1, 9, m_scale, 0);
    if (nLanguage == 0) {
        sprintf(TEMPchar.text, "%s%04d %s%02d %s%02d", ppStr.rows[210], smsinfo.year,
            ppStr1.rows[210], smsinfo.month, ppStr2.rows[210], smsinfo.day);
    } else {
        sprintf(TEMPchar.text, "%04d%s %02d%s %02d%s", smsinfo.year, ppStr.rows[210],
            smsinfo.month, ppStr1.rows[210], smsinfo.day, ppStr2.rows[210]);
    }
    x = GetHScreenSizeX();
    y = GetHScreenSizeY();
    TextDraw_F(TEMPchar.text, x - 45, y + 20, 1, 9, m_scale, 0);
    if (frame % 4 < 2) {
        unsigned selection = PopupState.values[0];
        if (selection - 2 < 4) {
            x = GetHScreenSizeX() - 57 + PopupState.values[0] * 6;
            y = GetHScreenSizeY();
            TextDraw_F("_", x, y + 22, 2, 9, m_scale, 0);
        } else if (selection - 6 < 2) {
            x = GetHScreenSizeX() - 41 + PopupState.values[0] * 6;
            y = GetHScreenSizeY();
            TextDraw_F("_", x, y + 22, 2, 9, m_scale, 0);
        } else if (selection - 8 < 2) {
            x = GetHScreenSizeX() - 25 + PopupState.values[0] * 6;
            y = GetHScreenSizeY();
            TextDraw_F("_", x, y + 22, 2, 9, m_scale, 0);
        }
    }
    x = GetHScreenSizeX();
    y = GetHScreenSizeY();
    DrawUIBox24(&I_Default24[8], x - 36, y + 50, 73, 30, 0);
    x = GetHScreenSizeX() + RelPos.values[0];
    y = GetHScreenSizeY();
    TextDraw_F(buttonText, x, y + 59 + RelPos.values[1], 1, 9, m_scale, 1);
    x = GetHScreenSizeX();
    y = GetHScreenSizeY();
    SetTouchArea(x - 36, y + 50, 73, 30, 5, 0);
    switch (PopupState.values[0]) {
    case 0:
    case 1:
        x = GetHScreenSizeX() - 40 + PopupState.values[0] * 42;
        y = GetHScreenSizeY();
        WINESetCursor(x, y - 25, 170);
        break;
    case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9:
        WINESetCursor(0, 0, 0);
        break;
    case 10:
        x = GetHScreenSizeX() + RelPos.values[0];
        y = GetHScreenSizeY();
        WINESetCursor(x, y + 65 + RelPos.values[1], 170);
        break;
    }
}
