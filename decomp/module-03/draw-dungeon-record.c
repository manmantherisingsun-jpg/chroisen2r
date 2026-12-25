#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/wine-drawing.h"
#include "../include/primitive.h"
#include "../include/geometry.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"
#include "../include/dungeon.h"
#include "../include/language.h"
#include "../include/text.h"
#include "../include/frame-buffer.h"

enum {
    RANK_COUNT = 10,
    RANK_NAME_SIZE = 13,
    NO_RECORD_TIME = 719999
};

/* DungeonRanking (0x4c6904, 180 bytes): the downloaded ranking page. */
typedef struct DungeonRankingTable {
    int times[RANK_COUNT];                     /* 0x00: clear time per rank */
    int myTime;                                /* 0x28: the player's own time */
    char names[RANK_COUNT][RANK_NAME_SIZE];    /* 0x2c */
    unsigned char unk_ae[2];
    unsigned int myRank;                       /* 0xb0 */
} DungeonRankingTable;

extern DungeonRankingTable DungeonRanking;
extern Image24 I_Default24[100];

extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern void DrawUIBox24(Image24 *, int, int, int, int, int);
extern void DrawUIBox24alpha(Image24 *, int, int, int, int, int, int);
extern void DrawDigitTimer(int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);
extern void WINESetCursor(int, int, int);


extern void TextDraw_F(const char *, int, int, int, int, int, int);
#ifndef C2R_PORT
extern int sprintf(char *, const char *, ...);
extern char *strcpy(char *, const char *);
#endif

/* DrawDungeonRecord 0x2baa0, 1308 bytes: the dungeon result box (time trial) or the ranking list. */
void DrawDungeonRecord(void)
{
    int width = m_scale * 174;
    int height = m_scale * 198;
    int x = GetHScreenSizeX() - width / 2;
    int y = GetHScreenSizeY() - height / 2;
    int rowHeight = m_scale * 13;
    int color;
    int i;

    if (MyDungeon.mode == 0) {
        height = m_scale * 68;
        y = GetHScreenSizeY() - height / 2;
    }
    DrawUIBox24alpha(&I_Default24[10], x, y, width, height, 200, 0);
    WINE_DrawImage24Fastest(&I_Default24[88], x - m_scale * 30, y - m_scale * 14, getOffScreen());
    WINE_DrawImage24Fastest(&I_Default24[48], x - m_scale * 20, y - m_scale * 4, getOffScreen());

    if (MyDungeon.mode == 0) {
        y -= m_scale * 130;
        DrawUIBox24(&I_Default24[32], x + m_scale * 6, y + m_scale * 144, m_scale * 162, m_scale * 27, 2);
        WINE_DrawImage24Fastest(&I_Default24[33], x + m_scale * 66, y + m_scale * 173, getOffScreen());
        WINE_DrawImage24(&I_Default24[37], x + m_scale * 77, y + m_scale * 179, I_Default24[37].width / 2, I_Default24[37].height,
                         I_Default24[37].width / 2, 0, 0, 32, getOffScreen());
        WINESetCursor(x + m_scale * 85, y + m_scale * 184, 200);
        SetTouchArea(x + m_scale * 77, y + m_scale * 179, I_Default24[37].width / 2, I_Default24[37].height, m_scale * 13, 0);
        DrawDigitTimer(MyDungeon.timer, x + m_scale * 50, y + m_scale * 151);
    } else {
        DrawUIBox24(&I_Default24[32], x + m_scale * 6, y + m_scale * 144, m_scale * 162, m_scale * 27, 2);
        WINE_DrawImage24Fastest(&I_Default24[33], x + m_scale * 66, y + m_scale * 173, getOffScreen());
        WINE_DrawImage24(&I_Default24[37], x + m_scale * 77, y + m_scale * 179, I_Default24[37].width / 2, I_Default24[37].height,
                         I_Default24[37].width / 2, 0, 0, 32, getOffScreen());
        WINESetCursor(x + m_scale * 85, y + m_scale * 184, 200);
        SetTouchArea(x + m_scale * 77, y + m_scale * 179, I_Default24[37].width / 2, I_Default24[37].height, m_scale * 13, 0);

        for (i = 0; i < RANK_COUNT; i++) {
            if (i == 0)
                color = 4;
            else
                color = 1;
            /* Retail tests the language although both arms print the same "%d%s" (two pool entries). */
            if (nLanguage == 0)
                sprintf(TEMPchar.text, "%d%s", i + 1, ppStr.rows[304]);
            else
                sprintf(TEMPchar.text, "%d%s", i + 1, ppStr.rows[304]);
            TextDraw_F(TEMPchar.text, x + RelPos.values[0] + m_scale * 20, y + RelPos.values[1] + i * rowHeight + m_scale * 10,
                       color, 8, m_scale, 2);
            if (DungeonRanking.times[i] != NO_RECORD_TIME) {
                strcpy(TEMPchar.text, DungeonRanking.names[i]);
                TextDraw_F(TEMPchar.text, x + RelPos.values[0] + m_scale * 85, y + RelPos.values[1] + i * rowHeight + m_scale * 10,
                           color, 8, m_scale, 2);
                DrawDigitTimer(DungeonRanking.times[i], x + m_scale * 97, y + i * rowHeight + m_scale * 10);
            } else {
                strcpy(TEMPchar.text, "-");
                TextDraw_F(TEMPchar.text, x + RelPos.values[0] + m_scale * 85, y + RelPos.values[1] + i * rowHeight + m_scale * 10,
                           color, 8, m_scale, 2);
            }
        }

        TextDraw_F(ppStr.rows[305], x + RelPos.values[0] + m_scale * 35, y + RelPos.values[1] + rowHeight * 10 + m_scale * 21, 6, 8,
                   m_scale, 1);
        sprintf(TEMPchar.text, "%lu%s", (unsigned long)DungeonRanking.myRank, ppStr.rows[304]);
        TextDraw_F(TEMPchar.text, x + RelPos.values[0] + m_scale * 100, y + RelPos.values[1] + rowHeight * 10 + m_scale * 21, color, 8,
                   m_scale, 2);
        DrawDigitTimer(DungeonRanking.myTime, x + m_scale * 100, y + rowHeight * 10 + m_scale * 21);
    }
}
