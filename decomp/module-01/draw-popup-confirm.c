#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/wine-drawing.h"
#include "../include/network-state.h"
#include "../include/geometry.h"
#include "../include/image.h"
#include "../include/frame-buffer.h"
#include "../include/text.h"
#include "../include/graphics-globals.h"
#include "../include/popup.h"

enum {
    POPUP_OK = 0x01,            /* one centred button */
    POPUP_YES_NO = 0x02,        /* two buttons, scaled */
    POPUP_YES_NO_FIXED = 0x04,  /* two buttons, unscaled */
    POPUP_WAIT = 0x40           /* the rotating wait icons */
};

struct Point {
    int x;
    int y;
};

extern Image24 I_Default[];
extern unsigned char Blend[];

extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
#ifndef C2R_PORT
extern char *strcpy(char *, const char *);
#endif
extern void DrawSelectBox(int x, int y, int width, int height, signed char border, unsigned char shade, unsigned char alpha);
extern void DrawUIBox24(Image24 *, int, int, int, int, int);
extern void TextDraw_F(const char *, int, int, int, int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);
extern void WINESetCursor(int, int, int);
extern void WINESetCursorTarget(int, int, int);
extern void RotatePos(int, int, int *, int *, int);


/* DrawPopupConfirm 0x1c520, 1700 bytes: the buttons of a popup box of the given height, `line` rows up. */
void DrawPopupConfirm(int type, int height, int line)
{
    if (type & POPUP_OK) {
        char text[50];

        strcpy(text, ppStr.text + 205000);
        DrawUIBox24(&I_Default24[8], GetHScreenSizeX() - m_scale * 36, GetHScreenSizeY() + height / 2 - m_scale * 30 - line * m_scale,
                    m_scale * 73, m_scale * 30, 2);
        TextDraw_F(text, GetHScreenSizeX() + RelPos.values[0], GetHScreenSizeY() + height / 2 - m_scale * 21 - line * m_scale + RelPos.values[1],
                   1, 9, m_scale, 1);
        SetTouchArea(GetHScreenSizeX() - m_scale * 36, GetHScreenSizeY() + height / 2 - m_scale * 30 - line * m_scale,
                     m_scale * 73, m_scale * 30, 5, 0);
        WINESetCursorTarget(GetHScreenSizeX(), GetHScreenSizeY() + height / 2 - m_scale * 10 - line * m_scale, 170);
    } else if (type & POPUP_YES_NO) {
        char text[2][50];

        strcpy(text[0], ppStr.text + 203000);
        strcpy(text[1], ppStr1.text + 203000);
        DrawSelectBox(GetHScreenSizeX() - m_scale * 85 + PopupState.values[0] % 2 * 96 * m_scale,
                      GetHScreenSizeY() + height / 2 - m_scale * 30 - line * m_scale, m_scale * 73, m_scale * 30, 0, 32, 255);
        DrawUIBox24(&I_Default24[8], GetHScreenSizeX() - m_scale * 85 + (1 - PopupState.values[0] % 2) * 96 * m_scale,
                    GetHScreenSizeY() + height / 2 - m_scale * 30 - line * m_scale, m_scale * 73, m_scale * 30, 2);
        WINESetCursorTarget(GetHScreenSizeX() - m_scale * 49 + PopupState.values[0] % 2 * 96 * m_scale,
                            GetHScreenSizeY() + height / 2 - m_scale * 10 - line * m_scale, 170);
        TextDraw_F(text[0], GetHScreenSizeX() - m_scale * 49 + RelPos.values[0],
                   GetHScreenSizeY() + height / 2 - m_scale * 21 - line * m_scale + RelPos.values[1], 1, 10, m_scale, 1);
        TextDraw_F(text[1], GetHScreenSizeX() + m_scale * 48 + RelPos.values[0],
                   GetHScreenSizeY() + height / 2 - m_scale * 21 - line * m_scale + RelPos.values[1], 1, 10, m_scale, 1);
        SetTouchArea(GetHScreenSizeX() - m_scale * 85, GetHScreenSizeY() + height / 2 - m_scale * 30 - line * m_scale,
                     m_scale * 73, m_scale * 30, 5, 0);
        SetTouchArea(GetHScreenSizeX() - m_scale * 85 + m_scale * 96, GetHScreenSizeY() + height / 2 - m_scale * 30 - line * m_scale,
                     m_scale * 73, m_scale * 30, 5, 1);
    } else if (type & POPUP_YES_NO_FIXED) {
        char text[2][50];

        strcpy(text[0], ppStr.text + 205000);
        strcpy(text[1], ppStr1.text + 205000);
        DrawSelectBox(GetHScreenSizeX() - 85 + PopupState.values[0] % 2 * 96, GetHScreenSizeY() + height / 2 - 30 - line, 73, 30, 0, 32, 255);
        DrawUIBox24(&I_Default24[8], GetHScreenSizeX() - 85 + (1 - PopupState.values[0] % 2) * 96, GetHScreenSizeY() + height / 2 - 30 - line,
                    73, 30, 0);
        TextDraw_F(text[0], GetHScreenSizeX() - 49 + RelPos.values[0], GetHScreenSizeY() + height / 2 - 21 - line + RelPos.values[1],
                   1, 9, m_scale, 1);
        TextDraw_F(text[1], GetHScreenSizeX() + 48 + RelPos.values[0], GetHScreenSizeY() + height / 2 - 21 - line + RelPos.values[1],
                   1, 9, m_scale, 1);
        SetTouchArea(GetHScreenSizeX() - 85, GetHScreenSizeY() + height / 2 - 30 - line, 73, 30, 5, 0);
        SetTouchArea(GetHScreenSizeX() - 85 + 96, GetHScreenSizeY() + height / 2 - 30 - line, 73, 30, 5, 1);
    }

    if (type & POPUP_WAIT) {
        int x = GetHScreenSizeX();
        int y = GetHScreenSizeY() + m_scale * 15;
        int i;

        netframe++;
        for (i = 0; i < 12; i++) {
            int frame = (i + netframe) % 12;
            Image24 *image;
            struct Point points[2];

            if (frame < 1)
                image = &I_Default[25];
            else if (frame == 1)
                image = &I_Default[26];
            else if (frame == 2)
                image = &I_Default[27];
            else
                image = &I_Default[28];
            points[0].x = 10;
            points[1].x = 20;
            points[0].y = 0;
            points[1].y = 0;
            /* As in DrawNetWait: both points are rotated, only the second one is drawn. */
            RotatePos(0, 0, &points[0].x, &points[0].y, i * 30);
            RotatePos(0, 0, &points[1].x, &points[1].y, i * 30);
            WINE_DrawImageEffect(image, x + points[1].x - image->width / 2, y + points[1].y - image->height / 2,
                                 image->width, image->height, 0, 0, 0, Blend + 3072, 32, 6, 0xf81f, getOffScreen());
        }
        WINESetCursor(0, 0, 0);
        SetTouchArea(0, 0, 1, 1, 1, 0);
    }
}
