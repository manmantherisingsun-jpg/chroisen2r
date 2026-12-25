#include "../include/graphics-globals.h"
#include "../include/image.h"
#include "../include/frame-buffer.h"
/* DrawSendPresent (0x5efec), called by the present inventory panel. */

extern int GetPopup(void), GetHScreenSizeX(void), GetHScreenSizeY(void);
extern void DrawMainBase(int), DrawInven(int, int);
extern void WINE_DrawImage24Fastest(void *, int, int, void *);
extern void WINE_DrawImage24(void *, int, int, int, int, int, int, int, int, void *);
/* DrawSendPresent 0x5efec, 220 bytes */
void DrawSendPresent(void) {
    int popup = GetPopup();
    if (popup == 0) {
        int x, y;
        int width;
        short height;
        void *screen;
        short visible_height;
        int source_y;
        DrawMainBase(0);
        x = GetHScreenSizeX() - m_scale * 40;
        y = GetHScreenSizeY() - m_scale * 117;
        screen = getOffScreen();
        WINE_DrawImage24Fastest(&I_Default24[88], x, y, screen);
        x = GetHScreenSizeX() - m_scale * 27;
        y = GetHScreenSizeY() - m_scale * 106;
        width = I_MainUI24[63].width;
        height = I_MainUI24[63].height;
        screen = getOffScreen();
        visible_height = height / 6;
        source_y = height * 5 / 6;
        WINE_DrawImage24(&I_MainUI24[63], x, y, width, visible_height,
                         popup, source_y, 0, 32, screen);
        DrawInven(2, 2);
    }
}
