#include "../include/wine-drawing.h"
#include "../include/graphics-globals.h"
#include "../include/frame-buffer.h"
/* DrawMainMenuInven 0x584ec, 312 bytes. The main menu inventory overlay. m_scale
   is reread for every scaled coordinate, as in the original. */



extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern int GetPopup(void), GetMenuStateDepth(void);
extern void DrawItemPopup(void), DrawMainBase(int), DrawMainMenuIcon(int);
extern void DrawUIBox24(void *, int, int, int, int, int);

extern int GetGold(void);
extern void DrawDigit24(void *, int, int, int, int, int, int, int);
extern void DrawInven(int, int);

/* DrawMainMenuInven 0x584ec, 312 bytes */
void DrawMainMenuInven(void) {
    int x = GetHScreenSizeX();
    int scaleX = m_scale;
    int y = GetHScreenSizeY();
    int scaleY = m_scale;
    if (GetPopup() == 0x7c) return;
    if (GetPopup() == 0x7d) return;
    if (GetPopup() == 0x8d) return;
    if (GetPopup() == 0x90) return;
    if (GetPopup() == 0x8e) return;
    if (GetPopup() == 0x8f) return;
    if (GetPopup() == 0x86) return;
    if (GetMenuStateDepth() == 4) {
        DrawItemPopup();
        return;
    }
    x += scaleX * -0x78;
    y += scaleY * -0x78;
    DrawMainBase(3);
    DrawMainMenuIcon(1);
    DrawUIBox24(&I_MainUI24[129], x + m_scale * 0x69, y + m_scale * 0xdb,
                m_scale * 0x84, m_scale * 0x14, 2);
    WINE_DrawImage24Fastest(&I_MainUI24[41], x + m_scale * 0x6f, y + m_scale * 0xe0,
                            getOffScreen());
    DrawDigit24(&I_Default24[63], x + m_scale * 0xe6, y + m_scale * 0xde, GetGold(),
                m_scale * 9 - 2, 13, 0, 2);
    DrawInven(0, 2);
}
