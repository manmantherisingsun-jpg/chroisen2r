#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/primitive.h"
#include "../include/geometry.h"
#include "../include/graphics-globals.h"
#include "../include/default-images.h"
#include "../include/image.h"
#include "../include/network-state.h"
#include "../include/text.h"

enum {
    DUNGEON_COUNT = 16,     /* rows of the dungeon picker */
    RECORD_KINDS = 2,       /* the two record modes shown under a dungeon name */
    VISIBLE_ENTRIES = 8,    /* 2 columns x 4 rows on screen */
    LOCKED_FROM = 26,       /* entries >= 26 with an even index have no record mode */
    RANK_COUNT = 10,
    RANK_NAME_SIZE = 13,
    NO_RECORD_TIME = 719999,
    TEXT_SIZE = 1000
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

extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern int GetMenuStateDepth(void), GetMenuStateVal(int), GetMenuStateVal2(int);
extern void DrawScrollBar(int, int, int, int, int, int);
extern void DrawUIBox24Width(Image24 *, int, int, int);
extern void DrawUIBox24alpha(Image24 *, int, int, int, int, int, int);
extern void DrawUIBox24WidthAlpha2(Image24 *, int, int, int, int, int, int);
extern void DrawDigitTimer(int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);
extern void WINESetCursor(int, int, int);
extern void WINESetCursorTarget(int, int, int);
extern void TextDraw_F(const char *, int, int, int, int, int, int);
extern int TextDrawSentence(const char *, int, int, int, int, int, int, int, int, int, int, int);
#ifndef C2R_PORT
extern int sprintf(char *, const char *, ...);
extern char *strcpy(char *, const char *);
#endif

/* DrawDungeonRecordSearch 0x694f8, 2852 bytes */
void DrawDungeonRecordSearch(void)
{
    char text[TEXT_SIZE];
    char names[DUNGEON_COUNT][TEXT_SIZE];
    char kinds[RECORD_KINDS][TEXT_SIZE];
    int x = GetHScreenSizeX() - m_scale * 120;
    int y = GetHScreenSizeY() - m_scale * 120;
    int scroll;
    int selected;
    int row;
    int margin;
    int rowHeight;
    int color;
    int i;

    if (GetMenuStateDepth() == 3) {
        scroll = GetMenuStateVal2(3);
        strcpy(names[0], ppStr.rows[517]);
        strcpy(names[1], ppStr1.rows[517]);
        strcpy(names[2], ppStr2.rows[517]);
        strcpy(names[3], ppStr3.rows[517]);
        strcpy(names[4], ppStr1.rows[519]);
        strcpy(names[5], ppStr2.rows[519]);
        strcpy(names[6], ppStr3.rows[519]);
        strcpy(names[7], ppStr1.rows[520]);
        strcpy(names[8], ppStr2.rows[520]);
        strcpy(names[9], ppStr3.rows[520]);
        strcpy(names[10], ppStr1.rows[521]);
        strcpy(names[11], ppStr2.rows[521]);
        strcpy(names[12], ppStr3.rows[521]);
        strcpy(names[13], ppStr1.rows[522]);
        strcpy(names[14], ppStr2.rows[522]);
        strcpy(names[15], ppStr3.rows[522]);
        strcpy(kinds[0], ppStr.rows[518]);
        strcpy(kinds[1], ppStr1.rows[518]);
        DrawScrollBar(x + m_scale * 218, y + m_scale * 44, m_scale * 185, 16, 4, scroll);

        for (i = 0; i < VISIBLE_ENTRIES; i++) {
            SetTouchArea(x + m_scale * 31 + i % 2 * 105 * m_scale, y + m_scale * 44 + i / 2 * 50 * m_scale, m_scale * 75,
                         I_Default24[9].height, m_scale * 5, i);
            selected = GetMenuStateVal(3) - GetMenuStateVal2(3) * 2;
            row = i / 2 + scroll;
            if (selected == i) {
                DrawUIBox24Width(&I_MainUI24[123], x + m_scale * 22 + i % 2 * 105 * m_scale,
                                 y + m_scale * 42 + i / 2 * 50 * m_scale - 1, m_scale * 91);
                if (GetMenuStateVal2(3) * 2 + i >= LOCKED_FROM && ((GetMenuStateVal2(3) * 2 + i) & 1) == 0) {
                    TextDrawSentence(names[row], x + m_scale * 68 + i % 2 * 105 * m_scale + RelPos.values[0],
                                     y + m_scale * 61 + i / 2 * 50 * m_scale + RelPos.values[1], 160, 21, 16, 10, 2, 255,
                                     255, m_scale, 1);
                } else {
                    sprintf(text, "%s/n|15%s|", names[row], kinds[selected % 2]);
                    TextDrawSentence(text, x + m_scale * 68 + i % 2 * 105 * m_scale + RelPos.values[0],
                                     y + m_scale * 61 + i / 2 * 50 * m_scale + RelPos.values[1], 160, 21, 14, 10, 2, 255,
                                     255, m_scale, 1);
                }
                WINESetCursorTarget(x + m_scale * 68 + i % 2 * 105 * m_scale, y + m_scale * 64 + i / 2 * 50 * m_scale, 170);
            } else {
                DrawUIBox24Width(&I_Default24[9], x + m_scale * 24 + i % 2 * 105 * m_scale,
                                 y + m_scale * 44 + i / 2 * 50 * m_scale, m_scale * 87);
                if (GetMenuStateVal2(3) * 2 + i >= LOCKED_FROM && ((GetMenuStateVal2(3) * 2 + i) & 1) == 0)
                    TextDrawSentence(names[row], x + m_scale * 68 + i % 2 * 105 * m_scale + RelPos.values[0],
                                     y + m_scale * 61 + i / 2 * 50 * m_scale + RelPos.values[1], 150, 21, 16, 10, 2, 255,
                                     255, m_scale, 1);
                else
                    TextDrawSentence(names[row], x + m_scale * 68 + i % 2 * 105 * m_scale + RelPos.values[0],
                                     y + m_scale * 61 + i / 2 * 50 * m_scale + RelPos.values[1], 150, 21, 1, 10, 2, 255,
                                     255, m_scale, 1);
            }
        }
    } else {
        if (RankingKind == 0) {
            rowHeight = m_scale * 13;
            margin = m_scale * 30;
        } else {
            rowHeight = m_scale * 14 + 1;
            margin = m_scale * 30;
        }
        x += margin;
        y += margin;
        DrawUIBox24alpha(&I_Default24[10], GetHScreenSizeX() - m_scale * 90, GetHScreenSizeY() - m_scale * 78, m_scale * 180,
                         m_scale * 161, 225, 0);

        for (i = 0; i < RANK_COUNT; i++) {
            if (i == 0)
                color = 4;
            else
                color = 1;
            if (RankingKind == 1 && i == 0)
                strcpy(TEMPchar.text, "LOAD");
            else
                sprintf(TEMPchar.text, "%d", i + 1);
            TextDraw_F(TEMPchar.text, x + RelPos.values[0] + m_scale * 20, y + RelPos.values[1] + i * rowHeight + m_scale * 20,
                       color, 8, m_scale, 1);
            if (DungeonRanking.times[i] != NO_RECORD_TIME) {
                strcpy(TEMPchar.text, DungeonRanking.names[i]);
                TextDraw_F(TEMPchar.text, x + RelPos.values[0] + m_scale * 95, y + RelPos.values[1] + i * rowHeight + m_scale * 20,
                           color, 8, m_scale, 2);
                DrawDigitTimer(DungeonRanking.times[i], x + m_scale * 107, y + i * rowHeight + m_scale * 20);
            } else {
                strcpy(TEMPchar.text, "-");
                TextDraw_F(TEMPchar.text, x + RelPos.values[0] + m_scale * 95, y + RelPos.values[1] + i * rowHeight + m_scale * 20,
                           color, 8, m_scale, 2);
            }
        }

        /*
         * Retry/close buttons. Retail keeps each position as two scale products
         * (x - 13m ... + 109m, y - 6m + 156m, y - m + 155m, y + 2m + 162m, y - 2m + 29m);
         * the folded single products give different code, so the pairs are kept as written.
         * The margin is added to y a second time here (retail).
         */
        if (GetMenuStateVal(4) == 0) {
            DrawUIBox24WidthAlpha2(&I_MainUI24[104], x + m_scale * 3 - 1, y - m_scale * 6 + m_scale * 156 + margin - 1,
                                   m_scale * 84, 20, 255, 0);
            DrawUIBox24WidthAlpha2(&I_MainUI24[104], x - m_scale * 13 - 1 + m_scale * 109,
                                   y - m_scale * 6 + m_scale * 156 + margin - 1, m_scale * 84, 20, 255, 0);
            TextDraw_F(ppStr.rows[205], x + RelPos.values[0] + m_scale * 39 + m_scale * 5,
                       y - m_scale + RelPos.values[1] + m_scale * 155 + margin, 15, 8, m_scale, 1);
            if (RankingKind == 0)
                TextDraw_F(ppStr.rows[519], x + RelPos.values[0] + m_scale * 139 - m_scale * 2,
                           y - m_scale + RelPos.values[1] + m_scale * 155 + margin, 1, 8, m_scale, 1);
            else
                TextDraw_F(ppStr.rows[520], x + RelPos.values[0] + m_scale * 139 - m_scale * 2,
                           y - m_scale + RelPos.values[1] + m_scale * 155 + margin, 1, 8, m_scale, 1);
        } else {
            DrawUIBox24WidthAlpha2(&I_MainUI24[104], x + m_scale * 3 - 1, y - m_scale * 6 + m_scale * 156 + margin - 1,
                                   m_scale * 84, 20, 255, 0);
            DrawUIBox24WidthAlpha2(&I_MainUI24[104], x - m_scale * 13 - 1 + m_scale * 109,
                                   y - m_scale * 6 + m_scale * 156 + margin - 1, m_scale * 84, 20, 255, 0);
            TextDraw_F(ppStr.rows[205], x + RelPos.values[0] + m_scale * 39 + m_scale * 5,
                       y - m_scale + RelPos.values[1] + m_scale * 155 + margin, 1, 8, m_scale, 1);
            if (RankingKind == 0)
                TextDraw_F(ppStr.rows[519], x + RelPos.values[0] + m_scale * 139 - m_scale * 2,
                           y - m_scale + RelPos.values[1] + m_scale * 155 + margin, 15, 8, m_scale, 1);
            else
                TextDraw_F(ppStr.rows[520], x + RelPos.values[0] + m_scale * 139 - m_scale * 2,
                           y - m_scale + RelPos.values[1] + m_scale * 155 + margin, 15, 8, m_scale, 1);
        }

        SetTouchArea(x + m_scale * 5, y + rowHeight * 10 + m_scale * 14 + margin, m_scale * 75, m_scale * 30, m_scale * 17, 0);
        SetTouchArea(x + m_scale * 100, y + rowHeight * 10 + m_scale * 14 + margin, m_scale * 75, m_scale * 30, m_scale * 17, 1);
        WINESetCursor(x + m_scale * 45 + m_scale * 93 * GetMenuStateVal(4), y + m_scale * 2 + m_scale * 162 + margin, 200);

        if (RankingKind == 0) {
            DrawUIBox24WidthAlpha2(&I_MainUI24[22], x, y + rowHeight * 10 + m_scale * 22, m_scale * 180, 10, 255, 0);
            TextDraw_F(ppStr.rows[521], x + RelPos.values[0] + m_scale * 34,
                       y - m_scale * 2 + RelPos.values[1] + rowHeight * 10 + m_scale * 29, 6, 8, m_scale, 1);
            if (DungeonRanking.myTime != NO_RECORD_TIME) {
                DrawDigitTimer(DungeonRanking.myTime, x + m_scale * 105, y - m_scale * 2 + rowHeight * 10 + m_scale * 29);
                sprintf(TEMPchar.text, "%lu", (unsigned long)DungeonRanking.myRank);
            } else {
                strcpy(TEMPchar.text, "-");
            }
            TextDraw_F(TEMPchar.text, x + RelPos.values[0] + m_scale * 100,
                       y - m_scale * 2 + RelPos.values[1] + rowHeight * 10 + m_scale * 29, color, 8, m_scale, 2);
        }
    }
}
