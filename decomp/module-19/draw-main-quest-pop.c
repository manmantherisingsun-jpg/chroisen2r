#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/default-images.h"
#include "../include/quest.h"
#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/graphics-globals.h"
/* PrevQuest (0x4c79d0, 64 B in .dynsym): the reward record of the quest just
 * completed. gold/exp from the reward code (AddGold(+0), GetExp(+4)); name at
 * +10 is printed here; prize bytes at +60..62 (kind, number, grade). */
typedef struct PrevQuestRecord {
    int gold;
    int exp;
    short unk_8;
    char name[50];
    unsigned char prize[4];
} PrevQuestRecord;
extern PrevQuestRecord PrevQuest;
#ifndef C2R_PORT
typedef unsigned int size_t;
#endif
extern void DrawUIBox24(Image24 *,int,int,int,int,int);
extern int GetHScreenSizeX(void),GetHScreenSizeY(void);
extern void SetTouchArea(int,int,int,int,int,int);
extern void TextDraw_F(char *,int,int,int,int,int,int);
extern void WINESetCursorTarget(int,int,int);
#ifndef C2R_PORT
extern int sprintf(char *,const char *,...);
#endif
extern int str_width(const void *input, int scale);
#ifndef C2R_PORT
extern size_t strlen(const char *);
#endif

/* DrawMainQuestPop 0x7f010, 752 bytes: the quest-complete popup with the
 * finished quest's name, the next main quest's title and an OK button. */
void DrawMainQuestPop(void)
{
    int height;
    int line;
    int scale = m_scale;
    int width = scale * 200;
    int margin = scale * 10;
    int textWidth = 0;

    if (PrevQuest.name[0]) {
        sprintf(TEMPchar.text, "%s: %s", ppStr.rows[642], PrevQuest.name);
        textWidth = str_width(TEMPchar.text, m_scale);
    }
    if (strlen(Quest.records[0].name) > 1) {
        int w;

        sprintf(TEMPchar.text, "%s: %s", ppStr.rows[643], Quest.records[0].name);
        w = str_width(TEMPchar.text, m_scale);
        if (textWidth < w)
            textWidth = w;
    }
    if (textWidth + 29 >= width)
        width = textWidth + 30;
    if (PrevQuest.name[0])
        height = scale * 100;
    else
        height = m_scale * 80;
    if (strlen(Quest.records[0].name) < 2)
        height = m_scale * 80;
    DrawUIBox24(&I_Default24[10], GetHScreenSizeX() - width / 2, GetHScreenSizeY() - height / 2, width, height, 2);
    line = 0;
    if (PrevQuest.name[0]) {
        sprintf(TEMPchar.text, "%s: %s", ppStr.rows[642], PrevQuest.name);
        TextDraw_F(TEMPchar.text, GetHScreenSizeX() + RelPos.values[0],
                   GetHScreenSizeY() - height / 2 + 5 + margin + RelPos.values[1], 1, 9, m_scale, 1);
        line = 1;
    }
    if (strlen(Quest.records[0].name) > 1) {
        sprintf(TEMPchar.text, "%s: %s", ppStr.rows[643], Quest.records[0].name);
        TextDraw_F(TEMPchar.text, GetHScreenSizeX() + RelPos.values[0],
                   GetHScreenSizeY() - height / 2 + 5 + line * 20 * m_scale + margin + RelPos.values[1], 6, 9,
                   m_scale, 1);
    }
    DrawUIBox24(&I_Default24[8], GetHScreenSizeX() - m_scale * 36, GetHScreenSizeY() + height / 2 - m_scale * 30 - margin,
                m_scale * 73, m_scale * 30, 0);
    TextDraw_F(ppStr.rows[205], GetHScreenSizeX() + RelPos.values[0],
               GetHScreenSizeY() + height / 2 - m_scale * 21 - margin + RelPos.values[1], 1, 9, m_scale, 1);
    SetTouchArea(GetHScreenSizeX() - m_scale * 36, GetHScreenSizeY() + height / 2 - m_scale * 30 - margin,
                 m_scale * 73, m_scale * 30, 5, 0);
    WINESetCursorTarget(GetHScreenSizeX(), GetHScreenSizeY() + height / 2 - m_scale * 10 - margin, 170);
}
