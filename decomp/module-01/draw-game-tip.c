#include "../include/wine-drawing.h"
#include "../include/file.h"
#include "../include/world-state.h"
#include "../include/geometry.h"
#include "../include/graphics-globals.h"
#include "../include/menu-globals.h"
#include "../include/frame-buffer.h"


extern int GetScreenSizeX(void), GetScreenSizeY(void);
extern int TextDrawSentence(const char *,int,int,int,int,unsigned,int,int,int,int,int,int);
extern void setAlpha(int value);
/* DrawGameTip 0x1eb38, 404 bytes */
void DrawGameTip(void) {
    int lines;
    nMapFontFlag = 1;
    const char *text=(const char *)GameTip.data;
    lines = TextDrawSentence(text, RelPos.values[0] + m_scale * 2, RelPos.values[1] + m_scale * 3,
        GetScreenSizeX(), m_scale * 13, 0xffff, 0, 999, 14, 0, m_scale, 0);
    if (nTipTimer > 32) {
        WINE_FillRect(0, GetScreenSizeY() - lines * 26 - 20,
            GetScreenSizeX(), lines * 26 + 10, 0, 128, getOffScreen());
    } else {
        WINE_FillRect(0, GetScreenSizeY() - lines * 26 - 20,
            GetScreenSizeX(), lines * 26 + 10, 0, nTipTimer * 255 / 64, getOffScreen());
    }
    if (nTipTimer < 64) setAlpha(nTipTimer * 255 / 64);
    TextDrawSentence((const char *)GameTip.data, RelPos.values[0] + m_scale * 2,
        RelPos.values[1] + m_scale * 3 + (GetScreenSizeY() - lines * 26 - 20),
        GetScreenSizeX(), m_scale * 13, 0xffff, 0, 0, 14, 0, m_scale, 0);
    setAlpha(255);
    nMapFontFlag = 0;
}
