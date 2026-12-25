#include "../include/wine-drawing.h"
#include "../include/frame-buffer.h"
#include "../include/graphics-globals.h"
#include "../include/default-images.h"
#ifndef C2R_PORT
_Static_assert(sizeof(int) == 4 && sizeof(long) == 4 && sizeof(void *) == 4, "ARM32 matching widths");
#endif

struct Notice {
    int scroll;
    int unk_4;
    unsigned char visible;
    unsigned char unk_9[3];
};
_Static_assert(sizeof(struct Notice) == 12, "notice state extent");
_Static_assert(__builtin_offsetof(struct Notice, visible) == 8, "notice visibility");

extern struct Notice NetNotice;

extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern void WINESetCursor(int, int, int), DrawDescript(int, int);

extern void SetTouchArea(int, int, int, int, int, int);

/* GetImageHalfWidth: inferred accessor for the repeated centered-image calculations. */
static int GetImageHalfWidth(const struct Image24 *image)
{
    return image->width / 2;
}

/* DrawNetNotice */
void DrawNetNotice(void)
{
    int x;
    int y;
    int width;
    int height;
    short stripHeight;
    ScreenImage *screen;
    if (NetNotice.visible != 1)
        return;
    WINESetCursor(0, 0, 0);
    DrawDescript(1, 3);
    x = GetHScreenSizeX() - m_scale * 40;
    y = GetHScreenSizeY() - m_scale * 117;
    screen = getOffScreen();
    WINE_DrawImage24Fastest(&I_Default24[88], x, y, screen);
    x = GetHScreenSizeX() - m_scale * 27;
    y = GetHScreenSizeY() - m_scale * 106;
    width = I_MainUI24[63].width;
    stripHeight = I_MainUI24[63].height;
    screen = getOffScreen();
    WINE_DrawImage24(&I_MainUI24[63], x, y, width, (short)(stripHeight / 6), 0, 5 * stripHeight / 6, 0, 32, screen);
    x = GetHScreenSizeX() - GetImageHalfWidth(&I_Default24[33]);
    y = GetHScreenSizeY() + m_scale * 95;
    WINE_DrawImage24Fastest(&I_Default24[33], x, y, getOffScreen());
    x = GetHScreenSizeX() - I_Default24[37].width / 4;
    y = GetHScreenSizeY() + m_scale * 101;
    height = I_Default24[37].height;
    width = GetImageHalfWidth(&I_Default24[37]);
    screen = getOffScreen();
    WINE_DrawImage24(&I_Default24[37], x, y, width, height, width, 0, 0, 32, screen);
    x = GetHScreenSizeX() - GetImageHalfWidth(&I_Default24[33]);
    y = GetHScreenSizeY() + m_scale * 95;
    SetTouchArea(x, y, I_Default24[33].width, I_Default24[33].height, m_scale * 10, 0);
}
