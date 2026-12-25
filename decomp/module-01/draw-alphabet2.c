#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/wine-drawing.h"
#include "../include/menu-state.h"


#ifndef C2R_PORT
extern void *memset(void *, int, unsigned);
#endif

/* DrawAlphabet2 0x1725c, 440 bytes */
int DrawAlphabet2(unsigned char glyph, int x, int y, int extra, int draw) {
    unsigned char positions[52] = {0,11,21,31,41,50,59,69,79,84,94,105,115,129,139,149,159,159,169,180,192,202,213,227,238,248};
    unsigned char widths[52] = {11,10,10,10,9,9,10,10,5,10,11,10,14,10,10,10,0,10,11,12,10,11,14,11,10,9};
    if ((unsigned char)(glyph - 97) < 26) {
        if (draw == 1) {
            int width = widths[glyph - 97];
            int height = I_Default[19].height;
            int source = positions[glyph - 97];
            int key = ClearVal;
            ScreenImage *buffer = getOffScreen();
            WINE_DrawImage(&I_Default[19], x, y, width, height, source, 0, 0, 255, 100, key, buffer);
        }
        return widths[glyph - 97] + extra;
    }
    if ((unsigned char)(glyph - 65) < 26) {
        if (draw == 1) {
            int width = widths[glyph - 65];
            int height = I_Default[19].height;
            int source = positions[glyph - 65];
            int key = ClearVal;
            ScreenImage *buffer = getOffScreen();
            WINE_DrawImage(&I_Default[19], x, y, width, height, source, 0, 0, 255, 100, key, buffer);
        }
        return widths[glyph - 65] + extra;
    }
    return 0;
}
