#include "../include/wine-drawing.h"
/* Dungeon UI unit: GetDungeonGold (0x2a6e8) and DrawDungeonUI (0x2a7c4).
   Both read automatic tables initialised from one .rodata block: retail's
   DrawDungeonUI table sits at GetDungeonGold's section anchor + 64, so the
   two functions were compiled in one file, in this order. */
#include "../include/options.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"

#include "../include/dungeon.h"
extern Image24 I_Dungeon24[];


extern void DrawUIBox24(Image24 *, int, int, int, int, int);

extern int DrawDigit24(Image24 *, int, int, unsigned, int, int, int, int);
extern void DrawDigitTimer(int, int, int);
extern void DrawDungeonClear(int, int);

/* GetDungeonGold 0x2a6e8, 40 bytes */
int GetDungeonGold(int level, int index)
{
    int table[16] = {
        500, 1000, 1500, 3000, 4000, 5000, 6000, 7000, 8000, 10000, 15000, 30000,
        100000, 150000, 200000, 300000,
    };

    return table[index] * (level + 1);
}

/* DrawDungeonUI 0x2a7c4, 500 bytes: the dungeon timer panel. It slides in
   over frames 10..22 and out over clear frames 31..43; returns the panel's
   bottom edge, or 0 while it is hidden. */
int DrawDungeonUI(void)
{
    short x = MyOption.record.touchPositions[5][0];
    short y = MyOption.record.touchPositions[5][1];
    int slide[13] = {2, 6, 12, 20, 26, 30, 32, 34, 32, 30, 28, 30, 31};
    int offset;

    if (MyDungeon.timer > 9) {
        offset = 0;
        if (MyDungeon.timer < 23)
            offset = 60 - m_scale * slide[MyDungeon.timer - 10];
        if (MyDungeon.clearTimer < 44) {
            if (MyDungeon.clearTimer > 30)
                offset = 60 - m_scale * slide[43 - MyDungeon.clearTimer];
            DrawUIBox24(&I_Default24[44], x, y + m_scale * -5 - offset, m_scale * 120, m_scale * 35, 0);
            WINE_DrawImage24Fastest(&I_Dungeon24[5], x + m_scale * 7, y + m_scale * 3 - offset,
                                    getOffScreen());
            if (MyDungeon.mode) {
                WINE_DrawImage24Fastest(&I_Dungeon24[6], x + m_scale * 33, y - offset, getOffScreen());
                DrawDigit24(&I_Dungeon24[3], x + m_scale * 75, y + m_scale - offset,
                            MyDungeon.unk_48, m_scale * 8, 10, 4, 0);
                DrawUIBox24(&I_Default24[85], x + m_scale * 31, y + m_scale * 11 - offset, m_scale * 80,
                            m_scale * 16, 0);
                DrawDigitTimer(MyDungeon.timer, x + m_scale * 37, y + m_scale * 13 - offset);
            } else {
                DrawUIBox24(&I_Default24[85], x + m_scale * 31, y + m_scale * 6 - offset, m_scale * 80,
                            m_scale * 16, 0);
                DrawDigitTimer(MyDungeon.timer, x + m_scale * 37, y + m_scale * 8 - offset);
            }
            if (MyDungeon.clearTimer < 100)
                DrawDungeonClear(1, MyDungeon.clearTimer);
            return m_scale * 30 - offset;
        }
    }
    return 0;
}
