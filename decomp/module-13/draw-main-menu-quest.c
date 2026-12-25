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
#include "../include/frame-buffer.h"

/* Quest record (528 bytes). Local flat copy of include/quest.h's QuestRecord:
   retail addresses the reward bytes as (record + 0x20) + 0/1/2, which GCC emits only
   when they are direct members. The header's nested `fields` union at 0x14
   makes GCC split the offset into (record + 24) + 8/9/10. */
typedef struct QuestRecord {
    unsigned packedA;
    unsigned packedB;
    unsigned short primaryMap;
    unsigned short alternateMap;
    unsigned short id;
    unsigned short preceding;
    unsigned short nextQuest;
    unsigned short exitMap;
    Byte mainQuest;
    Byte repeatPolicy;
    Byte primaryType;
    Byte primaryA;
    Byte primaryB;
    Byte primaryC;
    Byte primaryD;
    Byte primaryE;
    Byte alternateType;
    Byte alternateA;
    Byte alternateB;
    Byte alternateC;
    Byte rewardKind;
    Byte rewardIndex;
    Byte rewardCount;
    Byte npc;
    Byte job;
    Byte alternateNpc;
    Byte alternateJob;
    Byte required;
    Byte alternateRequired;
    Byte current;
    char mapName[40];
    Byte unk_52[40];
    char targetName[40];
    char rewardName[60];
    char name[50];
    char description[256];
} QuestRecord;

_Static_assert(sizeof(QuestRecord) == 528, "quest record stride");
_Static_assert(__builtin_offsetof(QuestRecord, id) == 12, "quest identifier");
_Static_assert(__builtin_offsetof(QuestRecord, rewardKind) == 32, "quest reward kind");

typedef union QuestStorage {
    QuestRecord records[8];
    Byte bytes[4224];
} QuestStorage;

extern QuestStorage Quest;

enum {
    QUEST_SLOTS = 8,
    NO_QUEST = 0xffff,     /* QuestRecord.id of an empty slot */
    NO_NPC = 0xff
};

extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern int GetMenuStateDepth(void), GetMenuStateVal(int);
extern void DrawMainBase(int);
extern void DrawMainMenuIcon(int);
extern void DrawUIBox24WidthAlpha2(Image24 *, int, int, int, int, int, int);
extern void DrawUIBox24Width(Image24 *, int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);
extern void WINESetCursorTarget(int, int, int);


extern void TextDrawBold(const char *, int, int, int, int, int);
extern void TextDraw_F(const char *, int, int, int, int, int, int);
extern int TextDrawSentence(const char *, int, int, int, int, int, int, int, int, int, int, int);
extern int str_width(const void *input, int scale);
extern void getNPCName(char *, int, int);
extern void SystemOut(const char *, unsigned);
#ifndef C2R_PORT
extern int sprintf(char *, const char *, ...);
extern char *strcpy(char *, const char *);
extern unsigned strlen(const char *);
#endif

/* DrawMainMenuQuest 0x5c980, 3064 bytes: the quest tab of the main menu */
void DrawMainMenuQuest(void)
{
    int x = GetHScreenSizeX() - m_scale * 120;
    int y = GetHScreenSizeY() - m_scale * 120;
    int lineHeight = m_scale * 16;
    int i;
    int sel;
    char text[256];

    DrawMainBase(3);
    DrawMainMenuIcon(4);

    for (i = 0; i < QUEST_SLOTS; i++) {
        DrawUIBox24WidthAlpha2(&I_MainUI24[22], x - m_scale * 7, y + m_scale * 36 + i * 25 * m_scale, m_scale * 30, 10, 255, 0);
        if (GetMenuStateDepth() < 2)
            SetTouchArea(x - m_scale * 8, y + m_scale * 37 + i * 25 * m_scale, I_MainUI24[49].width + m_scale * 200, I_MainUI24[49].height, m_scale * 4, i + 6);
        else
            SetTouchArea(x - m_scale * 8, y + m_scale * 37 + i * 25 * m_scale, I_MainUI24[49].width, I_MainUI24[49].height, m_scale * 4, i + 6);
        if (GetMenuStateVal(2) == i && GetMenuStateDepth() == 2)
            WINESetCursorTarget(x + m_scale * 12, y + m_scale * 51 + i * 25 * m_scale, 170);
    }

    if (Quest.records[0].required == Quest.records[0].current) {
        WINE_DrawImage24Fastest(&I_MainUI24[53], x, y + m_scale * 42, getOffScreen());
        WINE_DrawImage24Fastest(&I_MainUI24[60], x + m_scale * 12, y + m_scale * 42, getOffScreen());
    } else {
        WINE_DrawImage24Fastest(&I_MainUI24[53], x + m_scale * 2, y + m_scale * 42, getOffScreen());
    }
    for (i = 1; i < QUEST_SLOTS; i++) {
        if (Quest.records[i].id != NO_QUEST) {
            if (Quest.records[i].required == Quest.records[i].current) {
                WINE_DrawImage24Fastest(&I_MainUI24[57], x + m_scale, y + m_scale * 42 + i * 25 * m_scale, getOffScreen());
                WINE_DrawImage24Fastest(&I_MainUI24[66], x + m_scale * 11, y + m_scale * 42 + i * 25 * m_scale, getOffScreen());
            } else {
                WINE_DrawImage24Fastest(&I_MainUI24[57], x + m_scale * 4, y + m_scale * 42 + i * 25 * m_scale, getOffScreen());
            }
        }
    }

    if (GetMenuStateDepth() < 2) {
        DrawUIBox24Width(&I_MainUI24[50], x + m_scale * 25, y + m_scale * 35, m_scale * 218);
        TextDrawBold(Quest.records[0].name, x + m_scale * 31 + RelPos.values[0], y + m_scale * 40 + RelPos.values[1], 0, m_scale, 0);
        sprintf(text, "~%s~", Quest.records[0].name);
        SystemOut(text, strlen(Quest.records[0].name));
        for (i = 1; i < QUEST_SLOTS; i++) {
            DrawUIBox24Width(&I_MainUI24[52], x + m_scale * 25, y + m_scale * 35 + i * 25 * m_scale, m_scale * 218);
            if (Quest.records[i].id != NO_QUEST)
                TextDrawBold(Quest.records[i].name, x + m_scale * 31 + RelPos.values[0], y + m_scale * 40 + i * 25 * m_scale + RelPos.values[1], 0, m_scale, 0);
        }
        return;
    }

    sel = GetMenuStateVal(2);
    if (sel == 0)
        lineHeight = m_scale * 18;
    DrawUIBox24Width(&I_MainUI24[133], x + m_scale * 23, y + m_scale * 35, m_scale * 224);
    if (Quest.records[GetMenuStateVal(2)].id == NO_QUEST)
        return;

    TextDraw_F(Quest.records[sel].name, x + m_scale * 37 + RelPos.values[0], y + m_scale * 43 + RelPos.values[1], 9, 11, m_scale, 0);
    TextDrawSentence(Quest.records[sel].description, x + m_scale * 37 + RelPos.values[0], y + m_scale * 63 + RelPos.values[1],
                     m_scale * 200, m_scale * 16, 0x6152, 0x9111, 0, 255, 255, m_scale, 0);

    if (Quest.records[sel].rewardKind != 0) {
        DrawUIBox24Width(&I_MainUI24[128], x + m_scale * 26 + 1, y + m_scale * 114 + m_scale * 21, m_scale * 217 + 1);
        sprintf(TEMPchar.text, "%s %d Gold, %d Exp", ppStr.rows[453], Quest.records[sel].packedA, Quest.records[sel].packedB);
        TextDrawBold(TEMPchar.text, x + m_scale * 35 + RelPos.values[0], y + m_scale * 140 + RelPos.values[1], 0xff80, m_scale, 0);
        TextDrawBold(Quest.records[sel].rewardName, x + m_scale * 45 + RelPos.values[0], y + m_scale * 140 + lineHeight + RelPos.values[1], 0xff80, m_scale, 0);
    } else {
        DrawUIBox24Width(&I_MainUI24[127], x + m_scale * 26 + 1, y + m_scale * 132 + m_scale * 21, m_scale * 217 + 1);
        sprintf(TEMPchar.text, "%s %d Gold, %d Exp", ppStr.rows[453], Quest.records[sel].packedA, Quest.records[sel].packedB);
        TextDrawBold(TEMPchar.text, x + m_scale * 35 + RelPos.values[0], y + m_scale * 140 + lineHeight + RelPos.values[1], 0xff80, m_scale, 0);
    }

    TextDraw_F(ppStr.rows[454], x + m_scale * 29 + RelPos.values[0], y + m_scale * 140 + lineHeight * 2 + RelPos.values[1], 1, 10, 3, 0);
    if (Quest.records[sel].alternateNpc != NO_NPC) {
        getNPCName(TEMPchar.text, Quest.records[sel].alternateNpc, Quest.records[sel].alternateJob);
        TextDrawBold(TEMPchar.text, x + m_scale * 34 + RelPos.values[0] + str_width(ppStr.rows[454], 3), y + m_scale * 140 + lineHeight * 2 + RelPos.values[1], 0x6f1e, 3, 0);
    } else {
        TextDrawBold(ppStr.rows[455], x + m_scale * 34 + RelPos.values[0] + str_width(ppStr.rows[454], 3), y + m_scale * 140 + lineHeight * 2 + RelPos.values[1], 0x6f1e, 3, 0);
    }

    TextDraw_F(ppStr.rows[456], x + m_scale * 29 + RelPos.values[0], y + m_scale * 140 + lineHeight * 3 + RelPos.values[1], 1, 10, 3, 0);
    TextDrawBold(Quest.records[sel].mapName, x + m_scale * 34 + RelPos.values[0] + str_width(ppStr.rows[456], 3), y + m_scale * 140 + lineHeight * 3 + RelPos.values[1], 0x6f1e, 3, 0);

    TextDraw_F(ppStr.rows[457], x + m_scale * 29 + RelPos.values[0], y + m_scale * 140 + lineHeight * 4 + RelPos.values[1], 1, 10, 3, 0);
    switch (Quest.records[sel].alternateType) {
    case 1:
        sprintf(TEMPchar.text, "%s %s %d/%d", Quest.records[sel].targetName, ppStr.rows[458], Quest.records[sel].current, Quest.records[sel].alternateRequired);
        break;
    case 2:
        sprintf(TEMPchar.text, "%s %s %d/%d", Quest.records[sel].targetName, ppStr.rows[459], Quest.records[sel].current, Quest.records[sel].alternateRequired);
        break;
    case 3:
        sprintf(TEMPchar.text, "%s %s %d/%d", Quest.records[sel].targetName, ppStr.rows[460], Quest.records[sel].current, Quest.records[sel].alternateRequired);
        break;
    case 4:
        sprintf(TEMPchar.text, "%s %d/%d", Quest.records[sel].targetName, Quest.records[sel].current, Quest.records[sel].alternateRequired);
        break;
    case 5:
        sprintf(TEMPchar.text, "%s %s %d/%d", Quest.records[sel].targetName, ppStr.rows[462], Quest.records[sel].current, Quest.records[sel].alternateRequired);
        break;
    case 6:
        sprintf(TEMPchar.text, "%s %s %d/%d", Quest.records[sel].targetName, ppStr.rows[463], Quest.records[sel].current, Quest.records[sel].alternateRequired);
        break;
    case 7:
        sprintf(TEMPchar.text, "%s %s %d/%d", Quest.records[sel].targetName, ppStr.rows[464], Quest.records[sel].current, Quest.records[sel].alternateRequired);
        break;
    case 8:
        switch (Quest.records[sel].primaryA) {
        case 1:
            sprintf(TEMPchar.text, "%s %d/%d", ppStr.rows[465], Quest.records[sel].current, Quest.records[sel].alternateRequired);
            break;
        case 2:
            sprintf(TEMPchar.text, "%s %d/%d", ppStr.rows[466], Quest.records[sel].current, Quest.records[sel].alternateRequired);
            break;
        case 4:
            sprintf(TEMPchar.text, "%s %d/%d", ppStr.rows[468], Quest.records[sel].current, Quest.records[sel].alternateRequired);
            break;
        case 5:
            sprintf(TEMPchar.text, "%s %d/%d", ppStr.rows[469], Quest.records[sel].current, Quest.records[sel].alternateRequired);
            break;
        case 6:
            sprintf(TEMPchar.text, "%s %d/%d", ppStr.rows[470], Quest.records[sel].current, Quest.records[sel].alternateRequired);
            break;
        case 7:
            sprintf(TEMPchar.text, "%s %d/%d", ppStr.rows[471], Quest.records[sel].current, Quest.records[sel].alternateRequired);
            break;
        case 8:
            sprintf(TEMPchar.text, "%s %d/%d", ppStr.rows[472], Quest.records[sel].current, Quest.records[sel].alternateRequired);
            break;
        case 9:
            sprintf(TEMPchar.text, "%s %d/%d", ppStr.rows[473], Quest.records[sel].current, Quest.records[sel].alternateRequired);
            break;
        case 11:
            sprintf(TEMPchar.text, "%s %d/%d", ppStr.rows[474], Quest.records[sel].current, Quest.records[sel].alternateRequired);
            break;
        }
        break;
    case 9:
        sprintf(TEMPchar.text, "%s %s %d/%d", Quest.records[sel].targetName, ppStr.rows[475], Quest.records[sel].current, Quest.records[sel].alternateRequired);
        break;
    case 10:
        sprintf(TEMPchar.text, "%s %s %d/%d", Quest.records[sel].targetName, ppStr.rows[476], Quest.records[sel].current, Quest.records[sel].alternateRequired);
        break;
    case 11:
        sprintf(TEMPchar.text, "%s %s %d/%d", Quest.records[sel].targetName, ppStr.rows[477], Quest.records[sel].current, Quest.records[sel].alternateRequired);
        break;
    default:
        strcpy(TEMPchar.text, "-");
        break;
    }
    TextDrawBold(TEMPchar.text, x + m_scale * 34 + RelPos.values[0] + str_width(ppStr.rows[457], 3), y + m_scale * 140 + lineHeight * 4 + RelPos.values[1], 0x6f1e, 3, 0);

    if (sel != 0) {
        WINE_DrawImageFaster(&I_Default[3], x + m_scale * 182, y + m_scale * 140 + lineHeight * 5, I_Default[3].width, I_Default[3].height / 3, 0, 2 * I_Default[3].height / 3, 0, ClearVal, getOffScreen());
        SetTouchArea(x + m_scale * 182, y + m_scale * 140 + lineHeight * 5, I_Default[3].width, I_Default[3].height / 3 + m_scale * 3, m_scale * 5, 14);
    }
}
