#include "../include/wine-drawing.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"

extern Image24 I_Chroshop24[8];
extern char Blend[];

extern int GetHScreenSizeX(void);
extern int GetHScreenSizeY(void);

extern int GetMenuStateDepth(void);




extern void SetTouchArea(int x, int y, int width, int height, int kind, int id);
extern void WINESetCursorTarget(int x, int y, int width);

/* Draw the five chro-shop tabs, 48 * m_scale apart. The selected tab draws
   image 0, frame i of the five-frame horizontal strip in image 1 and frame i
   of the five-frame vertical strip in image 2; the other tabs draw image 0
   through the colour-effect blitter and their frame of image 1. Every tab
   registers a touch area; in menu depth 1 the cursor targets the selected tab. */
void DrawChroShopTap(int selected)
{
    int x = GetHScreenSizeX() + m_scale * -120;
    int y = GetHScreenSizeY() + m_scale * -120;
    int i;

    for (i = 0; i < 5; i++) {
        ScreenImage *screen; int dx, dy;
        short stripWidth, stripHeight;
        int width, height;

        if (i == selected) {
            dx = x + i * 48 * m_scale + m_scale * 12;
            dy = y + m_scale;
            screen = getOffScreen();
            WINE_DrawImage24Fastest(&I_Chroshop24[0], dx, dy, screen);

            stripWidth = I_Chroshop24[1].width;
            dx = x + i * 48 * m_scale + m_scale * 18;
            dy = y + m_scale * 7;
            height = I_Chroshop24[1].height;
            screen = getOffScreen();
            WINE_DrawImage24Effect(&I_Chroshop24[1], dx, dy, (short)(stripWidth / 5), height, i * stripWidth / 5,
                                   0, 0, 32, (unsigned char *)Blend + 9216, screen);

            stripHeight = I_Chroshop24[2].height;
            dx = x + i * 48 * m_scale + m_scale * 25;
            dy = y + m_scale * 19;
            width = I_Chroshop24[2].width;
            screen = getOffScreen();
            WINE_DrawImage24(&I_Chroshop24[2], dx, dy, width, (short)(stripHeight / 5), 0,
                             i * stripHeight / 5, 0, 32, screen);
        } else {
            dx = x + i * 48 * m_scale + m_scale * 12;
            dy = y + m_scale;
            width = I_Chroshop24[0].width;
            height = I_Chroshop24[0].height;
            screen = getOffScreen();
            WINE_DrawImage24coloralpha(&I_Chroshop24[0], dx, dy, width, height, 0, 0, 0, 15, 16, 255, screen);

            stripWidth = I_Chroshop24[1].width;
            dx = x + i * 48 * m_scale + m_scale * 18;
            dy = y + m_scale * 7;
            height = I_Chroshop24[1].height;
            screen = getOffScreen();
            WINE_DrawImage24Effect(&I_Chroshop24[1], dx, dy, (short)(stripWidth / 5), height, i * stripWidth / 5,
                                   0, 0, 32, (unsigned char *)Blend + 9216, screen);
        }
        SetTouchArea(x + i * 48 * m_scale, y, m_scale * 48, m_scale << 5, 0, i);
    }
    if (GetMenuStateDepth() == 1)
        WINESetCursorTarget(GetHScreenSizeX() + m_scale * -97 + selected * 48 * m_scale, y + m_scale * 20, 170);
}
