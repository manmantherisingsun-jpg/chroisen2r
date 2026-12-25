#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/wine-drawing.h"
#include "../include/primitive.h"
#include "../include/geometry.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"
#include "../include/menu-state.h"
#include "../include/text.h"
#include "../include/entity.h"
#include "../include/player.h"
#include "../include/comparison.h"
#include "../include/frame-buffer.h"

enum {
    STAT_ROWS = 6,
    LABEL_SIZE = 1000
};

extern Image24 I_MainUI[10];    /* 0x4c6c6c, 160 bytes */

#ifndef C2R_PORT
extern char *strcpy(char *, const char *);
extern int sprintf(char *, const char *, ...);
#endif
extern void TextDraw_F(const char *, int, int, int, int, int, int);


/*
 * Draw2NDStat 0x58624, 2736 bytes: the secondary stat column of the character page. Each row shows
 * the current value, or the current and the compared (CompareXion) value with an up/down arrow.
 */
void Draw2NDStat(int x, int y)
{
    char labels[STAT_ROWS][LABEL_SIZE];
    char text[256];
    int i;

    strcpy(labels[0], ppStr.rows[705]);
    strcpy(labels[1], ppStr.rows[706]);
    strcpy(labels[2], ppStr.rows[707]);
    strcpy(labels[3], ppStr.rows[708]);
    strcpy(labels[4], ppStr.rows[709]);
    strcpy(labels[5], ppStr.rows[710]);
    for (i = 0; i < STAT_ROWS; i++)
        TextDraw_F(labels[i], x + m_scale * 123 + RelPos.values[0], y + m_scale * 35 + i * 15 * m_scale + RelPos.values[1], 1, 10, m_scale, 0);

    /* Retail compares the stats signed; the shared headers still type these fields unsigned. */
    if (gEntity.entities[0].signedUnk28 == CompareXion.physicalAttackMax) {
        sprintf(text, "%d", gEntity.entities[0].signedUnk28);
        TextDraw_F(text, x + m_scale * 200 + RelPos.values[0], y + m_scale * 35 + RelPos.values[1], 1, 9, m_scale, 1);
    } else {
        sprintf(text, "%d", gEntity.entities[0].signedUnk28);
        TextDraw_F(text, x + m_scale * 183 + RelPos.values[0], y + m_scale * 35 + RelPos.values[1], 1, 9, m_scale, 1);
        sprintf(text, "%d", CompareXion.physicalAttackMax);
        TextDraw_F(text, x + m_scale * 223 + RelPos.values[0], y + m_scale * 35 + RelPos.values[1], 1, 9, m_scale, 1);
        if (gEntity.entities[0].signedUnk28 > (int)CompareXion.physicalAttackMax)
            WINE_DrawImageFaster(&I_MainUI[4], x + m_scale * 202, y + m_scale * 38, m_scale * 5, m_scale * 7, 0, 0, 0, ClearVal, getOffScreen());
        else
            WINE_DrawImageFaster(&I_MainUI[4], x + m_scale * 202, y + m_scale * 38, m_scale * 5, m_scale * 7, m_scale * 5, 0, 0, ClearVal, getOffScreen());
    }

    if (Xion.record.magicalAttackMax == CompareXion.magicalAttackMax) {
        sprintf(text, "%d", Xion.record.magicalAttackMax);
        TextDraw_F(text, x + m_scale * 200 + RelPos.values[0], y + m_scale * 35 + m_scale * 15 + RelPos.values[1], 1, 9, m_scale, 1);
    } else {
        sprintf(text, "%d", Xion.record.magicalAttackMax);
        TextDraw_F(text, x + m_scale * 183 + RelPos.values[0], y + m_scale * 35 + m_scale * 15 + RelPos.values[1], 1, 9, m_scale, 1);
        sprintf(text, "%d", CompareXion.magicalAttackMax);
        TextDraw_F(text, x + m_scale * 223 + RelPos.values[0], y + m_scale * 35 + m_scale * 15 + RelPos.values[1], 1, 9, m_scale, 1);
        if ((int)Xion.record.magicalAttackMax > (int)CompareXion.magicalAttackMax)
            WINE_DrawImageFaster(&I_MainUI[4], x + m_scale * 202, y + m_scale * 37 + m_scale * 15, m_scale * 5, m_scale * 7, 0, 0, 0, ClearVal, getOffScreen());
        else
            WINE_DrawImageFaster(&I_MainUI[4], x + m_scale * 202, y + m_scale * 37 + m_scale * 15, m_scale * 5, m_scale * 7, m_scale * 5, 0, 0, ClearVal, getOffScreen());
    }

    if (gEntity.entities[0].signedUnk2c == CompareXion.defense) {
        sprintf(text, "%d", gEntity.entities[0].signedUnk2c);
        TextDraw_F(text, x + m_scale * 200 + RelPos.values[0], y + m_scale * 35 + m_scale * 30 + RelPos.values[1], 1, 9, m_scale, 1);
    } else {
        sprintf(text, "%d", gEntity.entities[0].signedUnk2c);
        TextDraw_F(text, x + m_scale * 183 + RelPos.values[0], y + m_scale * 35 + m_scale * 30 + RelPos.values[1], 1, 9, m_scale, 1);
        sprintf(text, "%d", CompareXion.defense);
        TextDraw_F(text, x + m_scale * 223 + RelPos.values[0], y + m_scale * 35 + m_scale * 30 + RelPos.values[1], 1, 9, m_scale, 1);
        if (gEntity.entities[0].signedUnk2c > (int)CompareXion.defense)
            WINE_DrawImageFaster(&I_MainUI[4], x + m_scale * 202, y + m_scale * 37 + m_scale * 30, m_scale * 5, m_scale * 7, 0, 0, 0, ClearVal, getOffScreen());
        else
            WINE_DrawImageFaster(&I_MainUI[4], x + m_scale * 202, y + m_scale * 37 + m_scale * 30, m_scale * 5, m_scale * 7, m_scale * 5, 0, 0, ClearVal, getOffScreen());
    }

    if (Xion.record.evasion == CompareXion.evasion) {
        sprintf(text, "%d", Xion.record.evasion);
        TextDraw_F(text, x + m_scale * 200 + RelPos.values[0], y + m_scale * 35 + m_scale * 45 + RelPos.values[1], 1, 9, m_scale, 1);
    } else {
        sprintf(text, "%d", Xion.record.evasion);
        TextDraw_F(text, x + m_scale * 183 + RelPos.values[0], y + m_scale * 35 + m_scale * 45 + RelPos.values[1], 1, 9, m_scale, 1);
        sprintf(text, "%d", CompareXion.evasion);
        TextDraw_F(text, x + m_scale * 223 + RelPos.values[0], y + m_scale * 35 + m_scale * 45 + RelPos.values[1], 1, 9, m_scale, 1);
        if ((int)Xion.record.evasion > (int)CompareXion.evasion)
            WINE_DrawImageFaster(&I_MainUI[4], x + m_scale * 202, y + m_scale * 37 + m_scale * 45, m_scale * 5, m_scale * 7, 0, 0, 0, ClearVal, getOffScreen());
        else
            WINE_DrawImageFaster(&I_MainUI[4], x + m_scale * 202, y + m_scale * 37 + m_scale * 45, m_scale * 5, m_scale * 7, m_scale * 5, 0, 0, ClearVal, getOffScreen());
    }

    if (Xion.record.hitRate == CompareXion.hitRate) {
        sprintf(text, "%d", Xion.record.hitRate - 1000);
        TextDraw_F(text, x + m_scale * 200 + RelPos.values[0], y + m_scale * 35 + m_scale * 60 + RelPos.values[1], 1, 9, m_scale, 1);
    } else {
        sprintf(text, "%d", Xion.record.hitRate - 1000);
        TextDraw_F(text, x + m_scale * 183 + RelPos.values[0], y + m_scale * 35 + m_scale * 60 + RelPos.values[1], 1, 9, m_scale, 1);
        sprintf(text, "%d", CompareXion.hitRate - 1000);
        TextDraw_F(text, x + m_scale * 223 + RelPos.values[0], y + m_scale * 35 + m_scale * 60 + RelPos.values[1], 1, 9, m_scale, 1);
        if ((int)Xion.record.hitRate > (int)CompareXion.hitRate)
            WINE_DrawImageFaster(&I_MainUI[4], x + m_scale * 202, y + m_scale * 37 + m_scale * 60, m_scale * 5, m_scale * 7, 0, 0, 0, ClearVal, getOffScreen());
        else
            WINE_DrawImageFaster(&I_MainUI[4], x + m_scale * 202, y + m_scale * 37 + m_scale * 60, m_scale * 5, m_scale * 7, m_scale * 5, 0, 0, ClearVal, getOffScreen());
    }

    if (Xion.record.criticalRate == CompareXion.criticalRate) {
        sprintf(text, "%d", Xion.record.criticalRate);
        TextDraw_F(text, x + m_scale * 200 + RelPos.values[0], y + m_scale * 35 + m_scale * 75 + RelPos.values[1], 1, 9, m_scale, 1);
    } else {
        sprintf(text, "%d", Xion.record.criticalRate);
        TextDraw_F(text, x + m_scale * 183 + RelPos.values[0], y + m_scale * 35 + m_scale * 75 + RelPos.values[1], 1, 9, m_scale, 1);
        sprintf(text, "%d", CompareXion.criticalRate);
        TextDraw_F(text, x + m_scale * 223 + RelPos.values[0], y + m_scale * 35 + m_scale * 75 + RelPos.values[1], 1, 9, m_scale, 1);
        if ((int)Xion.record.criticalRate > (int)CompareXion.criticalRate)
            WINE_DrawImageFaster(&I_MainUI[4], x + m_scale * 202, y + m_scale * 37 + m_scale * 75, m_scale * 5, m_scale * 7, 0, 0, 0, ClearVal, getOffScreen());
        else
            WINE_DrawImageFaster(&I_MainUI[4], x + m_scale * 202, y + m_scale * 37 + m_scale * 75, m_scale * 5, m_scale * 7, m_scale * 5, 0, 0, ClearVal, getOffScreen());
    }
}
