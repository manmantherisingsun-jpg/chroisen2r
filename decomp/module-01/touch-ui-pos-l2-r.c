#include "../include/options.h"
#include "../include/graphics-globals.h"
/* TouchUIPosL2R (0x19498), called when mirroring HUD touch positions. */


extern int GetScreenSizeX(void);

/* TouchUIPosL2R 0x19498, 272 bytes */
void TouchUIPosL2R(void) {
    MyOption.halves[12] = GetScreenSizeX() - MyOption.halves[12];
    MyOption.halves[14] = GetScreenSizeX() - MyOption.halves[14];
    MyOption.halves[16] = GetScreenSizeX() - MyOption.halves[16];
    MyOption.halves[18] = GetScreenSizeX() - MyOption.halves[18];
    MyOption.halves[0] = GetScreenSizeX() - MyOption.halves[0];
    MyOption.halves[2] = GetScreenSizeX() - MyOption.halves[2];
    MyOption.halves[4] = GetScreenSizeX() - MyOption.halves[4];
    MyOption.halves[6] = GetScreenSizeX() - MyOption.halves[6];
    MyOption.halves[8] = GetScreenSizeX() - MyOption.halves[8];
    MyOption.halves[22] = GetScreenSizeX() - MyOption.halves[22];
    MyOption.halves[24] = GetScreenSizeX() - MyOption.halves[24];
    MyOption.halves[28] = GetScreenSizeX() - MyOption.halves[28];
    MyOption.halves[36] = GetScreenSizeX() - MyOption.halves[36];
    MyOption.halves[20] = GetScreenSizeX() - 124 * m_scale - MyOption.halves[20];
    MyOption.halves[26] = GetScreenSizeX() - 100 * m_scale - MyOption.halves[26];
    MyOption.halves[10] = GetScreenSizeX() - 120 * m_scale - MyOption.halves[10];
    MyOption.halves[38] = GetScreenSizeX() - MyOption.halves[38];
    MyOption.halves[40] = GetScreenSizeX() - MyOption.halves[40];
    MyOption.halves[42] = GetScreenSizeX() - MyOption.halves[42];
    MyOption.halves[32] = GetScreenSizeX() - MyOption.halves[32];
}
