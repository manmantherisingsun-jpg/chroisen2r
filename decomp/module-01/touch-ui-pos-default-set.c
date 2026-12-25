#include "../include/options.h"
#include "../include/graphics-globals.h"

extern int GetScreenSizeX(void), GetScreenSizeY(void), GetHScreenSizeX(void);

/*
 * TouchUIPosDefaultSet 0x18efc, 1436 bytes: resets the on-screen touch control positions
 * (MyOption.record.touchPositions) for a UI layout and side, as TouchUIEdit passes
 * MyOption.record.uiLayout and uiSide. Offsets are in m_scale units, some scaled by tenths.
 */
void TouchUIPosDefaultSet(int layout, int side)
{
    int size;       /* tenths: 10 or 12 (invented name) */
    int spacing;    /* tenths: 10 or 11 (invented name) */

    if (side == 0) {
        spacing = 10;
        size = 10;
    } else {
        spacing = 11;
        size = 12;
    }
    MyOption.record.touchPositions[6][0] = m_scale * 52 * size / 10;
    MyOption.record.touchPositions[6][1] = GetScreenSizeY() - m_scale * 52 * size / 10;
    MyOption.record.touchPositions[7][0] = m_scale * 40;
    MyOption.record.touchPositions[7][1] = GetScreenSizeY() - m_scale * 52;
    MyOption.record.touchPositions[9][0] = GetScreenSizeX() - m_scale * 17;
    MyOption.record.touchPositions[9][1] = m_scale * 17;
    MyOption.record.touchPositions[12][0] = GetScreenSizeX() - m_scale * 60;
    MyOption.record.touchPositions[12][1] = m_scale * 17;
    MyOption.record.touchPositions[18][0] = GetScreenSizeX() - m_scale * 102;
    MyOption.record.touchPositions[18][1] = m_scale * 17;
    MyOption.record.touchPositions[15][0] = m_scale * 17;
    MyOption.record.touchPositions[15][1] = m_scale * 17;
    MyOption.record.touchPositions[19][0] = MyOption.record.touchPositions[6][0];
    MyOption.record.touchPositions[19][1] = MyOption.record.touchPositions[6][1];
    /* Retail copies [8] here before setting it below, and copies it again at the end. */
    MyOption.record.touchPositions[20][0] = MyOption.record.touchPositions[8][0];
    MyOption.record.touchPositions[20][1] = MyOption.record.touchPositions[8][1];
    MyOption.record.touchPositions[21][0] = MyOption.record.touchPositions[9][0];
    MyOption.record.touchPositions[21][1] = MyOption.record.touchPositions[9][1];
    MyOption.record.touchPositions[17][0] = MyOption.record.touchPositions[9][0];
    MyOption.record.touchPositions[17][1] = MyOption.record.touchPositions[9][1];
    if (layout == 0) {
        MyOption.record.touchPositions[8][0] = GetScreenSizeX() - m_scale * 35 * size / 10;
        MyOption.record.touchPositions[8][1] = GetScreenSizeY() - m_scale * 35 * size / 10;
        MyOption.record.touchPositions[0][0] = GetScreenSizeX() - m_scale * 105 * size / 10;
        MyOption.record.touchPositions[0][1] = GetScreenSizeY() - m_scale * 20 * size / 10;
        MyOption.record.touchPositions[1][0] = GetScreenSizeX() - m_scale * 99 * size / 10;
        MyOption.record.touchPositions[1][1] = GetScreenSizeY() - (m_scale * 39 * spacing / 10 + m_scale * 20 * size / 10);
        MyOption.record.touchPositions[2][0] = GetScreenSizeX() - m_scale * 80 * size / 10;
        MyOption.record.touchPositions[2][1] = GetScreenSizeY() - (m_scale * 72 * spacing / 10 + m_scale * 20 * size / 10);
        MyOption.record.touchPositions[3][0] = GetScreenSizeX() - m_scale * 53 * size / 10;
        MyOption.record.touchPositions[3][1] = GetScreenSizeY() - (m_scale * 94 * spacing / 10 + m_scale * 20 * size / 10);
        MyOption.record.touchPositions[4][0] = GetScreenSizeX() - m_scale * 20 * size / 10;
        MyOption.record.touchPositions[4][1] = GetScreenSizeY() - (m_scale * 102 * spacing / 10 + m_scale * 20 * size / 10);
        MyOption.record.touchPositions[11][0] = GetScreenSizeX() - m_scale * 17;
        MyOption.record.touchPositions[11][1] = GetScreenSizeY() - (m_scale * 102 * spacing / 10 + m_scale * 55 * size / 10);
        MyOption.record.touchPositions[14][0] = m_scale * 17;
        MyOption.record.touchPositions[14][1] = m_scale * 65;
        MyOption.record.touchPositions[16][0] = m_scale * 140;
        MyOption.record.touchPositions[16][1] = m_scale * 14;
        MyOption.record.touchPositions[10][0] = 0;
        MyOption.record.touchPositions[10][1] = 0;
        MyOption.record.touchPositions[13][0] = GetHScreenSizeX() - m_scale * 55;
        MyOption.record.touchPositions[13][1] = GetScreenSizeY() - m_scale * 90;
        MyOption.record.touchPositions[5][0] = m_scale * 158;
        MyOption.record.touchPositions[5][1] = m_scale;
    } else {
        MyOption.record.touchPositions[8][0] = GetScreenSizeX() - m_scale * 30 * size / 10;
        MyOption.record.touchPositions[8][1] = GetScreenSizeY() - m_scale * 30 * size / 10;
        MyOption.record.touchPositions[0][0] = GetScreenSizeX() - m_scale * 117 * spacing / 10;
        MyOption.record.touchPositions[0][1] = GetScreenSizeY() - m_scale * 20 * size / 10;
        MyOption.record.touchPositions[1][0] = GetScreenSizeX() - m_scale * 85 * spacing / 10;
        MyOption.record.touchPositions[1][1] = GetScreenSizeY() - m_scale * 46 * size / 10;
        MyOption.record.touchPositions[2][0] = GetScreenSizeX() - m_scale * 57 * spacing / 10;
        MyOption.record.touchPositions[2][1] = GetScreenSizeY() - m_scale * 76 * size / 10;
        MyOption.record.touchPositions[3][0] = GetScreenSizeX() - m_scale * 36 * spacing / 10;
        MyOption.record.touchPositions[3][1] = GetScreenSizeY() - m_scale * 109 * size / 10;
        MyOption.record.touchPositions[4][0] = GetScreenSizeX() - m_scale * 19 * spacing / 10;
        MyOption.record.touchPositions[4][1] = GetScreenSizeY() - m_scale * 142 * size / 10;
        if (side == 0) {
            MyOption.record.touchPositions[11][0] = GetScreenSizeX() - m_scale * 21;
            MyOption.record.touchPositions[11][1] = GetScreenSizeY() - m_scale * 181;
            MyOption.record.touchPositions[10][0] = GetHScreenSizeX() - m_scale * 64;
            MyOption.record.touchPositions[10][1] = GetScreenSizeY() - m_scale * 47;
        } else {
            MyOption.record.touchPositions[11][0] = GetScreenSizeX() - m_scale * 21;
            MyOption.record.touchPositions[11][1] = GetScreenSizeY() - m_scale * 91;
            MyOption.record.touchPositions[10][0] = GetHScreenSizeX() - m_scale * 70;
            MyOption.record.touchPositions[10][1] = GetScreenSizeY() - m_scale * 47;
        }
        MyOption.record.touchPositions[14][0] = m_scale * 21;
        MyOption.record.touchPositions[14][1] = m_scale * 21;
        MyOption.record.touchPositions[16][0] = GetScreenSizeX() - m_scale * 140;
        MyOption.record.touchPositions[16][1] = m_scale * 19;
        MyOption.record.touchPositions[13][0] = 0;
        MyOption.record.touchPositions[13][1] = GetScreenSizeY() - m_scale * 196;
        MyOption.record.touchPositions[5][0] = GetScreenSizeX() - m_scale * 278;
        MyOption.record.touchPositions[5][1] = m_scale;
    }
    MyOption.record.touchPositions[20][0] = MyOption.record.touchPositions[8][0];
    MyOption.record.touchPositions[20][1] = MyOption.record.touchPositions[8][1];
}
