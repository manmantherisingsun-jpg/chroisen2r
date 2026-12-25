#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"
/* DrawMyInven (0x55f04), DrawExInven2 (0x5701c): inventory panel rendering. */


extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern void DrawMainBase(int);
extern void DrawUIBox24WidthAlpha2(void *, int, int, int, int, int, int);
extern void TextDrawBold(const char *, int, int, int, int, int);
extern void DrawInven(int, int), DrawExInvenDeatil(int, int);
#ifdef EXTENDED_INVENTORY
/* DrawExInven2 0x5701c, 172 bytes */
void DrawExInven2(void) {
#else
/* DrawMyInven 0x55f04, 172 bytes */
void DrawMyInven(void) {
#endif
    int x = GetHScreenSizeX() - m_scale * 120;
    int y = GetHScreenSizeY() - m_scale * 120;
    int current;
    DrawMainBase(0);
    current = m_scale;
    DrawUIBox24WidthAlpha2(&I_MainUI24[137], x - current * 7,
                          y + current * 4, current * 252 + 1, 25, 255, 0);
    x = GetHScreenSizeX();
#ifdef EXTENDED_INVENTORY
    TextDrawBold(ppStr.text + 0x668a0,
#else
    TextDrawBold(ppStr.text + 0x660d0,
#endif
                 x + RelPos.values[0], y + RelPos.values[1] + m_scale * 14,
                 0, m_scale, 1);
#ifdef EXTENDED_INVENTORY
    DrawExInvenDeatil(1, 3);
#else
    DrawInven(1, 3);
#endif
}
