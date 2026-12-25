#include "../include/frame-buffer.h"

extern int GetScreenSizeX(void), GetScreenSizeY(void);
/* DrawBlurAll 0x15f1c, 168 bytes */
void DrawBlurAll(void) {
    unsigned short *pixels = *(unsigned short **)((char *)offScreenBuffer.pointer + 16);
    int y, x;
    for (y = 1; y < GetScreenSizeY() - 2; y++) {
        unsigned short *row = pixels + GetScreenSizeX() * y;
        unsigned short *above = row - GetScreenSizeX();
        unsigned short *below = row + GetScreenSizeX();
        for (x = 1; x < GetScreenSizeX() - 2; x++) {
            int b = row[2], d = below[x - 1], a = row[0], c = above[x - 1];
            int mixed = (((b << 16 | b) & 0x07e0f81f) + ((a << 16 | a) & 0x07e0f81f)
                + ((d << 16 | d) & 0x07e0f81f) + ((c << 16 | c) & 0x07e0f81f)) >> 2;
            *row++ = ((mixed & 0x07e00000) >> 16) | (mixed & 0xfffff81f);
        }
    }
}
extern int GetMenuStateDepth(void), GetMenuStateVal(int);
extern void SetMenuStateVal(int, int), KeyAuction(int);
extern void TouchSellAuction(int), TouchMyAuction(int), TouchAutionSearchResult(int);
extern unsigned char gNetData[];
/* TouchAuction 0x70ae0, 252 bytes */
void TouchAuction(int touch) {
    int depth = GetMenuStateDepth();
    if (depth == 2) {
        if (touch != GetMenuStateVal(2)) SetMenuStateVal(touch, 2);
        else KeyAuction(-5);
    } else if (GetMenuStateDepth() == 3) {
        switch (GetMenuStateVal(2)) {
        case 0:
            if (touch == 10) {
                SetMenuStateVal(5, 3); KeyAuction(-5);
            } else if ((unsigned)(touch - 11) < 4) {
                int low = gNetData[227], high = gNetData[228];
                if ((unsigned)(touch - 11) <= 1) {
                    SetMenuStateVal(0, 3);
                    if (touch == 11) { low -= 10; if (low <= 0) low = 200; }
                    else { low += 10; if (low > 200) low = 1; }
                } else {
                    SetMenuStateVal(1, 3);
                    if (touch == 13) { high -= 10; if (high <= 0) high = 200; if (low > high) low = high; }
                    else { high += 10; if (high > 200) high = 1; }
                }
                gNetData[227] = low; gNetData[228] = high;
            } else {
                SetMenuStateVal(touch / 2, 3);
                if (touch & 1) KeyAuction(-4); else KeyAuction(-3);
            }
            break;
        case 1: TouchSellAuction(touch); break;
        case 2: TouchMyAuction(touch); break;
        }
    } else if (GetMenuStateDepth() == 4) TouchAutionSearchResult(touch);
}
