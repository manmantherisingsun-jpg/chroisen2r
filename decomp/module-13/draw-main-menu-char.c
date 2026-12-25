#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/wine-drawing.h"
#include "../include/primitive.h"
#include "../include/comparison.h"
#include "../include/entity.h"
#include "../include/geometry.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"
#include "../include/player.h"
#include "../include/runtime-globals.h"
#include "../include/text.h"
#include "../include/frame-buffer.h"

/* .dynsym sizes: I_Default24 is 1600 bytes (100 images), I_MainUI24 2224 bytes (139 images).
   include/image.h declares both without a bound; the bounded declarations give the loads a
   known object, which retail's scheduling needs.
   */
extern Image24 I_Default24[100];
extern Image24 I_MainUI24[139];

#define MIN(a, b) ((a) < (b) ? (a) : (b))

enum {
    STAT_COUNT = 5,
    STAT_NAME_LENGTH = 1000
};

extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern int GetMenuStateDepth(void), GetMenuStateVal(int);
extern void DrawTitleName(void);
extern void DrawMainBase(int);
extern void DrawXion(int, int, int);
extern void DrawMainMenuIcon(int);
extern int DrawDigit24(Image24 *, int, int, int, int, int, int, int);
extern void DrawJobName(int, int, int, int, int);
extern void DrawUIBox24Width(Image24 *, int, int, int);
extern void DrawUIBox24WidthAlpha2(Image24 *, int, int, int, int, int, int);
extern void DrawUIBox24(Image24 *, int, int, int, int, int);
extern void DrawSelectedTitleName(int, int, int, int);
extern void Draw2NDStat(int, int);
extern int WINE_DIV_I(int, int);


extern void SetTouchArea(int, int, int, int, int, int);
extern void WINESetCursorTarget(int, int, int);
extern void TextDraw_F(const char *, int, int, int, int, int, int);
#ifndef C2R_PORT
extern int sprintf(char *, const char *, ...);
extern char *strcpy(char *, const char *);
#endif

/* DrawMainMenuChar 0x5ff24, 3232 bytes: the character tab of the main menu */
void DrawMainMenuChar(void)
{
    int x = GetHScreenSizeX() - m_scale * 120;
    int y = GetHScreenSizeY() - m_scale * 120;
    int width;
    int i;
    char statNames[STAT_COUNT][STAT_NAME_LENGTH];
    char text[256];

    strcpy(statNames[0], ppStr.rows[674]);
    strcpy(statNames[1], ppStr1.rows[674]);
    strcpy(statNames[2], ppStr2.rows[674]);
    strcpy(statNames[3], ppStr3.rows[674]);
    strcpy(statNames[4], ppStr.rows[675]);

    if (GetMenuStateDepth() == 3) {
        DrawTitleName();
        return;
    }

    DrawMainBase(1);
    DrawXion(x + m_scale * 45, y + m_scale * 114, m_scale);
    DrawMainMenuIcon(0);

    width = DrawDigit24(&I_MainUI24[15], x + m_scale * 223, y + m_scale * 40, gEntity.entities[0].level, m_scale * 7, 10, 0, 2);
    WINE_DrawImage24Fastest(&I_MainUI24[14], x + m_scale * 206 - width, y + m_scale * 41, getOffScreen());
    DrawJobName(Xion.record.job, Xion.record.jobAdvancement, x + m_scale * 223, y + m_scale * 51, 2);
    if (Xion.record.extreme)
        WINE_DrawImage24Fastest(&I_Default24[70], x + m_scale * 100, y + m_scale * 39, getOffScreen());
    else if (Xion.record.rebirth)
        WINE_DrawImage24Fastest(&I_Default24[69], x + m_scale * 100, y + m_scale * 39, getOffScreen());

    if (m_scale > 0) {
        WINE_DrawImage24Fastest(&I_MainUI24[18], x + m_scale * 116, y + m_scale * 69, getOffScreen());
        DrawUIBox24Width(&I_MainUI24[21], x + m_scale * 140, y + m_scale * 70 - 1, m_scale * 90 - 1);
        DrawUIBox24Width(&I_Default24[17], x + m_scale * 142 - 1, y + m_scale * 72 - 1,
                         WINE_DIV_I(gEntity.entities[0].health * (m_scale * 86 + 1), gEntity.entities[0].maximumHealth));
        width = DrawDigit24(&I_Default24[28], x + m_scale * 225, y + m_scale * 69, gEntity.entities[0].maximumHealth, m_scale * 5, 10, 0, 2);
        WINE_DrawImage24(&I_Default24[29], x + m_scale * 221 - width, y + m_scale * 69, m_scale * 4, I_Default24[29].height, 18, 0, 0, 32, getOffScreen());
        DrawDigit24(&I_Default24[28], x + m_scale * 220 - width, y + m_scale * 69, gEntity.entities[0].health, m_scale * 5, 10, 0, 2);

        WINE_DrawImage24Fastest(&I_MainUI24[19], x + m_scale * 116, y + m_scale * 83, getOffScreen());
        DrawUIBox24Width(&I_MainUI24[21], x + m_scale * 140, y + m_scale * 84, m_scale * 90 - 1);
        DrawUIBox24Width(&I_Default24[19], x + m_scale * 142 - 1, y + m_scale * 86 - 1,
                         WINE_DIV_I(Xion.record.mana * (m_scale * 86 + 1), Xion.record.maxMana));
        width = DrawDigit24(&I_Default24[28], x + m_scale * 225, y + m_scale * 83, Xion.record.maxMana, m_scale * 5, 10, 0, 2);
        WINE_DrawImage24(&I_Default24[29], x + m_scale * 221 - width, y + m_scale * 83, m_scale * 4, I_Default24[29].height, 18, 0, 0, 32, getOffScreen());
        DrawDigit24(&I_Default24[28], x + m_scale * 220 - width, y + m_scale * 83, Xion.record.mana, m_scale * 5, 10, 0, 2);

        WINE_DrawImage24Fastest(&I_MainUI24[20], x + m_scale * 109, y + m_scale * 97, getOffScreen());
        DrawUIBox24Width(&I_MainUI24[21], x + m_scale * 140, y + m_scale * 98, m_scale * 90 - 1);
        DrawUIBox24Width(&I_Default24[18], x + m_scale * 142 - 1, y + m_scale * 100 - 1,
                         MIN(m_scale * 86 + 1, WINE_DIV_I(Xion.record.levelExperience * (m_scale * 86 - 1), Xion.record.nextLevelExperience)));
        WINE_DrawImage24(&I_Default24[29], x + m_scale * 214, y + m_scale * 97, 17, I_Default24[29].height, 0, 0, 0, 32, getOffScreen());
    } else {
        WINE_DrawImage24Fastest(&I_MainUI24[18], x + 116, y + 65, getOffScreen());
        DrawUIBox24Width(&I_MainUI24[21], x + 140, y + 66, 90);
        DrawUIBox24Width(&I_Default24[17], x + 143, y + 68, WINE_DIV_I(gEntity.entities[0].health * 84, gEntity.entities[0].maximumHealth));
        width = DrawDigit24(&I_Default24[28], x + 225, y + 65, gEntity.entities[0].maximumHealth, 5, 10, 0, 2);
        WINE_DrawImage24(&I_Default24[29], x + 221 - width, y + 65, 4, 7, 11, 0, 0, 32, getOffScreen());
        DrawDigit24(&I_Default24[28], x + 220 - width, y + 65, gEntity.entities[0].health, 5, 10, 0, 2);

        WINE_DrawImage24Fastest(&I_MainUI24[19], x + 116, y + 79, getOffScreen());
        DrawUIBox24Width(&I_MainUI24[21], x + 140, y + 80, 90);
        DrawUIBox24Width(&I_Default24[19], x + 143, y + 82, WINE_DIV_I(Xion.record.mana * 84, Xion.record.maxMana));
        width = DrawDigit24(&I_Default24[28], x + 225, y + 79, Xion.record.maxMana, 5, 10, 0, 2);
        WINE_DrawImage24(&I_Default24[29], x + 221 - width, y + 79, 4, 7, 11, 0, 0, 32, getOffScreen());
        DrawDigit24(&I_Default24[28], x + 220 - width, y + 79, Xion.record.mana, 5, 10, 0, 2);

        WINE_DrawImage24Fastest(&I_MainUI24[20], x + 109, y + 93, getOffScreen());
        DrawUIBox24Width(&I_MainUI24[21], x + 140, y + 94, 90);
        DrawUIBox24Width(&I_Default24[18], x + 143, y + 96, WINE_DIV_I(Xion.record.levelExperience * 84, Xion.record.nextLevelExperience));
        WINE_DrawImage24(&I_Default24[29], x + 214, y + 93, 11, 7, 0, 0, 0, 32, getOffScreen());
    }

    if (debugmode == 1) {
        width = DrawDigit24(&I_Default24[28], x + 225, y + 97, Xion.record.nextLevelExperience, 5, 10, 0, 2);
        WINE_DrawImage24(&I_Default24[29], x + 221 - width, y + 97, 4, 7, 11, 0, 0, 32, getOffScreen());
        DrawDigit24(&I_Default24[28], x + 220 - width, y + 97, Xion.record.levelExperience, 5, 10, 0, 2);
    } else {
        DrawDigit24(&I_Default24[28], x + m_scale * 214, y + m_scale * 97,
                    MIN(100, WINE_DIV_I(Xion.record.levelExperience * 100, Xion.record.nextLevelExperience)), m_scale * 5, 10, 0, 2);
    }

    DrawUIBox24WidthAlpha2(&I_MainUI24[22], x - m_scale * 3, y + m_scale * 115, m_scale * 244, 10, 255, 0);
    DrawSelectedTitleName(x + m_scale * 107, y + m_scale * 118, 1, 0);
    WINE_DrawImage24Fastest(&I_MainUI24[82], x + m_scale * 219, y + m_scale * 115, getOffScreen());
    SetTouchArea(x + m_scale * 2, y + m_scale * 118, m_scale * 235, I_MainUI24[30].height, m_scale * 5, 7);
    DrawUIBox24(&I_Default24[52], x - m_scale * 4, y + m_scale * 139, m_scale * 246, m_scale * 97, 2);

    for (i = 0; i < STAT_COUNT; i++) {
        if (i == GetMenuStateVal(2) - 1 && GetMenuStateDepth() == 2) {
            DrawUIBox24(&I_Default24[10], x - m_scale + i % 2 * 60 * m_scale, y + m_scale * 142 + i / 2 * 31 * m_scale, 80, 58, 0);
            DrawUIBox24(&I_MainUI24[124], x - m_scale * 2 + i % 2 * 60 * m_scale, y + m_scale * 140 + i / 2 * 31 * m_scale, 86, 64, 0);
        } else {
            DrawUIBox24(&I_Default24[10], x - m_scale + i % 2 * 60 * m_scale, y + m_scale * 142 + i / 2 * 31 * m_scale, 80, 58, 2);
        }
        WINE_DrawImage24Fastest(&I_MainUI24[30], x + m_scale * 39 + i % 2 * 60 * m_scale, y + m_scale * 147 + i / 2 * 31 * m_scale, getOffScreen());
        TextDraw_F(statNames[i], x + m_scale * 2 + i % 2 * 60 * m_scale + RelPos.values[0], y + m_scale * 144 + i / 2 * 31 * m_scale + RelPos.values[1], 1, 9, m_scale, 0);
        sprintf(text, "%d", CompareXion.baseStats[i] + CompareXion.bonusStats[i]);
        TextDraw_F(text, x + m_scale * 35 + i % 2 * 60 * m_scale + RelPos.values[0], y + m_scale * 157 + i / 2 * 31 * m_scale + RelPos.values[1], 1, 9, m_scale, 2);
        SetTouchArea(x + m_scale * 8 + i % 2 * 60 * m_scale, y + m_scale * 149 + i / 2 * 31 * m_scale, m_scale * 39, I_MainUI24[30].height, m_scale * 10, i + 8);
    }

    DrawUIBox24(&I_Default24[10], x + m_scale * 59, y + m_scale * 140 + m_scale * 72, m_scale * 53, m_scale * 21, 2);
    WINE_DrawImage24Fastest(&I_MainUI24[33], x + m_scale * 62, y + m_scale * 136 + m_scale * 72, getOffScreen());
    sprintf(text, "%d", CompareXion.statPoints);
    TextDraw_F(text, x + m_scale * 106 + RelPos.values[0], y + m_scale * 146 + m_scale * 72 + RelPos.values[1], 1, 9, m_scale, 2);
    Draw2NDStat(x - m_scale * 4, y + m_scale * 110);

    if (GetMenuStateDepth() == 2) {
        switch (GetMenuStateVal(2)) {
        case 0:
            WINESetCursorTarget(x + m_scale * 221 + m_scale * 9, y + m_scale * 119 + m_scale * 9, 170);
            break;
        case 1:
            WINESetCursorTarget(x + m_scale * 39 + m_scale * 9, y + m_scale * 147 + m_scale * 9, 170);
            break;
        case 2:
            WINESetCursorTarget(x + m_scale * 99 + m_scale * 9, y + m_scale * 147 + m_scale * 9, 170);
            break;
        case 3:
            WINESetCursorTarget(x + m_scale * 39 + m_scale * 9, y + m_scale * 178 + m_scale * 9, 170);
            break;
        case 4:
            WINESetCursorTarget(x + m_scale * 99 + m_scale * 9, y + m_scale * 178 + m_scale * 9, 170);
            break;
        case 5:
            WINESetCursorTarget(x + m_scale * 39 + m_scale * 9, y + m_scale * 209 + m_scale * 9, 170);
            break;
        }
    }
}
