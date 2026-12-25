#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/wine-drawing.h"
#include "../include/primitive.h"
#include "../include/geometry.h"
#include "../include/image.h"
#include "../include/item.h"
#include "../include/item-globals.h"
#include "../include/item-icon-state.h"
#include "../include/item-tables.h"
#include "../include/player.h"
#include "../include/runtime-globals.h"
#include "../include/skill.h"
#include "../include/text.h"
#include "../include/frame-buffer.h"

/* .dynsym sizes: I_Default24 is 1600 bytes (100 images), I_MainUI24 2224 bytes (139 images).
   include/image.h declares both without a bound; the bounded declarations give the loads a
   known object, which retail's scheduling needs.
   */
extern Image24 I_Default24[100];
extern Image24 I_MainUI24[139];

/* include/graphics-globals.h declares I_Alice as a byte array; retail reads its width and
   height (+8, +10), so this unit declares the globals it needs with their image type.
   */
extern int m_scale;
extern Image24 I_Alice;
extern Image24 I_AliceBuffItem[4];
extern Item AliceItem[4];
extern int alicebufftime;

#define MIN(a, b) ((a) < (b) ? (a) : (b))

enum {
    EQUIP_SLOTS = 11,
    ALICE_SLOT = 10,       /* the Alice companion slot, shown from main quest 12 on */
    NO_EQUIPMENT = 255,
    LIST_COLUMNS = 5,
    BUFF_TIME_HOUR = 720,  /* alicebufftime counts 12 ticks per minute (invented reading) */
    BUFF_TIME_MINUTE = 12
};

extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern int GetMenuStateDepth(void), GetMenuStateVal(int), GetMenuStateVal2(int);
extern void DrawMainBase(int);
extern void DrawXion(int, int, int);
extern void DrawMainMenuIcon(int);
extern void Draw2NDStat(int, int);
extern void DrawUIBox24alpha(Image24 *, int, int, int, int, int, int);
extern void DrawItemIcon(Image24 *, int, int, int);
extern void DrawItemDescript(Item *, int, int, int, int);
extern void DrawHScrollBar(int, int, int, int, int, int);
extern int IsEquipedItem(int);
extern void getItemOptionval(int, char *, int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);
extern void WINESetCursorTarget(int, int, int);





extern int str_width(const void *input, int scale);
extern void TextDraw_F(const char *, int, int, int, int, int, int);
extern void TextDrawBold(const char *, int, int, int, int, int);
extern int TextDrawSentence(const char *, int, int, int, int, int, int, int, int, int, int, int);
#ifndef C2R_PORT
extern int sprintf(char *, const char *, ...);
extern char *strcpy(char *, const char *);
#endif

enum {
    SKILL_COLUMNS = 5,
    JOB_TIERS = 3          /* each job line has three ranks */
};

extern int GetPopup(void);
extern int GetSkillLevel(int group, int index);
extern void DrawUIBox24(Image24 *, int, int, int, int, int);
extern void DrawUIBox24Width(Image24 *, int, int, int);
extern void DrawDigit24(Image24 *, int, int, int, int, int, int, int);
extern void DrawJobName(int, int, int, int, int);
extern void DrawSkillDescrib(int, int, int, int, int, int);
extern void DrawDescript(int, int);

/* DrawMainMenuEquip and DrawMainMenuSkill share one translation unit in retail: Skill's
   job-name width table is addressed through the unit's .rodata section anchor at +88,
   right after Equip's 88-byte cell table. DrawMainMenuEquip is repeated here unchanged
    so that this unit lays out .rodata as retail. */

/* DrawMainMenuEquip 0x590d4, 4076 bytes: the equipment tab of the main menu */
void DrawMainMenuEquip(void)
{
    int x = GetHScreenSizeX() - m_scale * 120;
    int y = GetHScreenSizeY() - m_scale * 120;
    int cells[EQUIP_SLOTS][2] = {
        {40, 0}, {80, 0}, {120, 0},
        {40, 38}, {80, 38}, {120, 38},
        {40, 76}, {80, 76}, {120, 76},
        {0, 0}, {0, 76}
    };
    char labels[EQUIP_SLOTS][1000];
    int lift;
    int sel;
    int listTop;
    int first;
    int i;

    strcpy(labels[0], ppStr.rows[425]);
    strcpy(labels[1], ppStr1.rows[425]);
    strcpy(labels[2], ppStr2.rows[425]);
    strcpy(labels[3], ppStr3.rows[425]);
    strcpy(labels[4], ppStr1.rows[432]);
    strcpy(labels[5], ppStr2.rows[432]);
    strcpy(labels[6], ppStr3.rows[432]);
    strcpy(labels[7], ppStr1.rows[433]);
    strcpy(labels[8], ppStr2.rows[433]);
    strcpy(labels[9], ppStr3.rows[433]);
    strcpy(labels[10], ppStr1.rows[434]);

    if (GetMenuStateDepth() <= 2) {
        if (GetMenuStateVal(2) != ALICE_SLOT)
            lift = 0;
        else
            lift = 18;
        DrawMainBase(3);
        DrawXion(x + m_scale * 50, y + m_scale * 120, m_scale);
        DrawMainMenuIcon(2);

        for (i = 0; i < EQUIP_SLOTS; i++) {
            if (Xion.record.mainQuest < 12 && i == ALICE_SLOT)
                continue;
            if (i == 9)
                continue;
            WINE_DrawImage24Fastest(&I_MainUI24[108], x + m_scale * 78 + cells[i][0] * m_scale - 1, y + m_scale * 40 + cells[i][1] * m_scale - 1 - lift, getOffScreen());
            if (Xion.record.weaponKind != 3 && i == 5)
                WINE_DrawImage24Fastest(&I_Default24[60], x + m_scale * 87 + 1 + cells[i][0] * m_scale, y + m_scale * 50 + cells[i][1] * m_scale - lift, getOffScreen());
            else if (i == ALICE_SLOT)
                /* retail adds the Alice cell's x unscaled; the cell's x is 0 */
                DrawItemIcon(&I_AliceBuffItem[0], x + m_scale * 88 + cells[i][0], y + m_scale * 50 + cells[i][1] * m_scale - lift, 1);
            else
                DrawItemIcon(&I_SelectedIcon[i], x + m_scale * 88 + cells[i][0] * m_scale, y + m_scale * 50 + cells[i][1] * m_scale - lift, 1);
            SetTouchArea(x + m_scale * 80 + cells[i][0] * m_scale, y + m_scale * 43 + cells[i][1] * m_scale - lift, I_MainUI24[108].width, I_MainUI24[108].height, m_scale * 2, i + 6);
        }

        if (GetMenuStateDepth() == 2) {
            sel = GetMenuStateVal(2);
            WINE_DrawImage24Fastest(&I_MainUI24[109], x + m_scale * 74 + cells[sel][0] * m_scale, y + m_scale * 36 + cells[sel][1] * m_scale - lift, getOffScreen());
            WINESetCursorTarget(x + m_scale * 100 + cells[sel][0] * m_scale, y + m_scale * 63 + cells[sel][1] * m_scale - lift, 170);
            if (str_width(labels[sel], m_scale) > 120)
                DrawUIBox24alpha(&I_Default24[10], x + m_scale * 46 - (str_width(labels[sel], m_scale) + 30) / 2, y + m_scale * 39, str_width(labels[sel], m_scale) + 30, m_scale * 20, 168, 0);
            else
                DrawUIBox24alpha(&I_Default24[10], x + m_scale * 15, y + m_scale * 39, m_scale * 62, m_scale * 20, 168, 0);
            TextDraw_F(labels[sel], x + m_scale * 46 + RelPos.values[0], y + m_scale * 43 + RelPos.values[1], 1, 9, m_scale, 1);
        }

        if (GetMenuStateVal(2) == ALICE_SLOT) {
            WINE_DrawImage24(&I_Alice, x - m_scale * 11, y + m_scale * 140, MIN(m_scale * 100, I_Alice.width), MIN(I_Alice.height, m_scale * 100), 0, 0, 4, 32, getOffScreen());
            WINE_DrawRectFix(x + m_scale * 87, y + m_scale * 143, m_scale * 145, m_scale * 40, 0xffff, 255, getOffScreen());
            WINE_FillRect(x + m_scale * 88, y + m_scale * 144, m_scale * 143, m_scale * 38, 0, 70, getOffScreen());
            if (AliceItem[0].kind != 0) {
                WINE_DrawImage24Fastest(&I_Default24[58], x + m_scale * 93, y + m_scale * 147, getOffScreen());
                DrawItemIcon(&I_AliceBuffItem[0], x + m_scale * 100, y + m_scale * 154, 0);
                WINE_DrawImage24Fastest(&I_Default24[59], x + m_scale * 93, y + m_scale * 147, getOffScreen());
                getItemOptionval(0, TEMPchar.text, AliceItem[0].stats.values[ITEM_STAT_PRIMARY], AliceItem[0].stats.values[ITEM_STAT_SECONDARY], 0);
                TextDraw_F(TEMPchar.text, x + m_scale * 131 + RelPos.values[0], y + m_scale * 147 + RelPos.values[1], 2, 17, m_scale, 0);
                sprintf(TEMPchar.text, "%s%d%s %d%s", ppStr.rows[426], alicebufftime / BUFF_TIME_HOUR, ppStr1.rows[426],
                        alicebufftime % BUFF_TIME_HOUR / BUFF_TIME_MINUTE, ppStr2.rows[426]);
                TextDrawSentence(TEMPchar.text, x + m_scale * 131 + RelPos.values[0], y + m_scale * 160 + RelPos.values[1], 190, 22, 1, 17, 2, 255, 255, m_scale, 0);
            } else {
                TextDrawBold(ppStr.rows[427], x + m_scale * 159 + RelPos.values[0], y + m_scale * 156 + RelPos.values[1], 0xffff, m_scale, 1);
            }
            for (i = 0; i < 3; i++) {
                WINE_DrawRectFix(x + m_scale * 87 + i * 50 * m_scale, y + m_scale * 186, m_scale * 45, m_scale * 51, 0xffff, 255, getOffScreen());
                WINE_FillRect(x + m_scale * 88 + i * 50 * m_scale, y + m_scale * 187, m_scale * 43, m_scale * 49, 0, 70, getOffScreen());
                sprintf(TEMPchar.text, "%s%d", ppStr.rows[428], i + 1);
                TextDraw_F(TEMPchar.text, x + m_scale * 109 + i * 50 * m_scale + RelPos.values[0], y + m_scale * 189 + RelPos.values[1], 1, 17, m_scale, 1);
                WINE_DrawImage24Fastest(&I_Default24[58], x + m_scale * 93 + i * 50 * m_scale, y + m_scale * 202, getOffScreen());
                if (AliceItem[i + 1].kind == 0)
                    WINE_DrawImage24Fastest(&I_Default24[60], x + m_scale * 100 + i * 50 * m_scale, y + m_scale * 209, getOffScreen());
                else
                    DrawItemIcon(&I_AliceBuffItem[i + 1], x + m_scale * 100 + i * 50 * m_scale, y + m_scale * 209, 0);
                WINE_DrawImage24Fastest(&I_Default24[59], x + m_scale * 93 + i * 50 * m_scale, y + m_scale * 202, getOffScreen());
            }
        } else {
            DrawUIBox24alpha(&I_Default24[10], x - m_scale * 4, y + m_scale * 164, m_scale * 246, m_scale * 72, 120, 0);
            if (Xion.record.equipment[GetMenuStateVal(2)] != NO_EQUIPMENT)
                DrawItemDescript(&Xion.record.items[Xion.record.equipment[GetMenuStateVal(2)]], x + m_scale * 3, y + m_scale * 152, 1, 0);
            else
                TextDrawBold(ppStr.rows[429], x + m_scale * 120 + RelPos.values[0], y + RelPos.values[1] + m_scale * 175, 0xffff, m_scale, 1);
        }
    } else if (GetMenuStateDepth() == 3) {
        DrawMainBase(3);
        DrawXion(x + m_scale * 50, y + m_scale * 120, m_scale);
        DrawMainMenuIcon(2);
        if (str_width(labels[GetMenuStateVal(2)], m_scale) > 120)
            DrawUIBox24alpha(&I_Default24[10], x + m_scale * 40 - (str_width(labels[GetMenuStateVal(2)], m_scale) + 30) / 2, y + m_scale * 39, str_width(labels[GetMenuStateVal(2)], m_scale) + 30, m_scale * 20, 168, 0);
        else
            DrawUIBox24alpha(&I_Default24[10], x + m_scale * 9, y + m_scale * 39, m_scale * 62, m_scale * 20, 168, 0);
        TextDraw_F(labels[GetMenuStateVal(2)], x + m_scale * 40 + RelPos.values[0], y + m_scale * 43 + RelPos.values[1], 1, 9, m_scale, 1);
        WINE_DrawImage24alpha(&I_MainUI24[84], x + m_scale * 81, y + m_scale * 37 - 1, 42, 77, 0, 0, 0, 32, 108, getOffScreen());
        WINE_DrawImage24alpha(&I_MainUI24[84], x + m_scale * 81 + 42, y + m_scale * 37 - 1, 9, 77, 33, 0, 0, 32, 108, getOffScreen());
        WINE_DrawImage24alpha(&I_MainUI24[84], x + m_scale * 81 + 51, y + m_scale * 37 - 1, 9, 77, 33, 0, 0, 32, 108, getOffScreen());
        WINE_DrawImage24alpha(&I_MainUI24[84], x + m_scale * 81 + 60, y + m_scale * 37 - 1, 9, 77, 33, 0, 0, 32, 108, getOffScreen());
        WINE_DrawImage24alpha(&I_MainUI24[84], x + m_scale * 81 + 69, y + m_scale * 37 - 1, 9, 77, 33, 0, 0, 32, 108, getOffScreen());
        WINE_DrawImage24Fastest(&I_MainUI24[108], x + m_scale * 82 - 1, y + m_scale * 37 - 1, getOffScreen());
        if (GetMenuStateVal(2) == ALICE_SLOT)
            DrawItemIcon(&I_AliceBuffItem[0], x + m_scale * 92, y + m_scale * 46, 1);
        else
            DrawItemIcon(&I_SelectedIcon[GetMenuStateVal(2)], x + m_scale * 92, y + m_scale * 46, 1);
        SetTouchArea(x + m_scale * 83, y + m_scale * 37, I_MainUI24[108].width, I_MainUI24[108].height, m_scale * 3, 6);
        DrawUIBox24alpha(&I_Default24[10], x + m_scale * 120 - 1, y + m_scale * 32, m_scale * 122, m_scale * 93, 108, 0);
        Draw2NDStat(x, y);
    }

    listTop = m_scale * 62;
    if (GetMenuStateDepth() > 2) {
        first = GetMenuStateVal2(3);
        DrawUIBox24alpha(&I_Default24[10], x - m_scale * 4, y + m_scale * 167, m_scale * 246, m_scale * 70, 120, 0);
        DrawUIBox24alpha(&I_Default24[10], x - m_scale * 4, y + m_scale * 63 + listTop, m_scale * 246, m_scale * 42, 120, 0);
        for (i = 0; i < MIN(LoadItemCount, LIST_COLUMNS); i++) {
            WINE_DrawImage24Fastest(&I_MainUI24[108], x + m_scale * 21 + i * 40 * m_scale + (LIST_COLUMNS - MIN(LoadItemCount, LIST_COLUMNS)) * 20 * m_scale - 1, y + m_scale * 65 + listTop - 1, getOffScreen());
            SetTouchArea(x + m_scale * 22 + i * 40 * m_scale + (LIST_COLUMNS - MIN(LoadItemCount, LIST_COLUMNS)) * 20 * m_scale, y + m_scale * 66 + listTop, I_MainUI24[108].width, I_MainUI24[108].height, m_scale * 3, i + 7);
            if (GetMenuStateDepth() == 3 && i == GetMenuStateVal(3) - first) {
                WINE_DrawImage24Fastest(&I_MainUI24[109], x + m_scale * 17 + i * 40 * m_scale + (LIST_COLUMNS - MIN(LoadItemCount, LIST_COLUMNS)) * 20 * m_scale, y + m_scale * 60 + listTop, getOffScreen());
                if (InverseState[2] == 0)
                    WINESetCursorTarget(x + m_scale * 42 + i * 40 * m_scale + (LIST_COLUMNS - MIN(LoadItemCount, LIST_COLUMNS)) * 20 * m_scale, y + m_scale * 86 + listTop, 170);
                else
                    WINESetCursorTarget(x + m_scale * 100 + cells[GetMenuStateVal(2)][0] * m_scale, y + m_scale * 87 + cells[GetMenuStateVal(2)][1] * m_scale, 170);
                DrawItemDescript(&Xion.record.items[TargetItemNumber[i]], x + m_scale * 7, y + m_scale * 154, 1, 0);
            }
            DrawItemIcon(&I_Icon[i], x + m_scale * 31 + i * 40 * m_scale + (LIST_COLUMNS - MIN(LoadItemCount, LIST_COLUMNS)) * 20 * m_scale, y + m_scale * 74 + listTop, 1);
            if (IsEquipedItem(TargetItemNumber[i]))
                WINE_DrawImage24Fastest(&I_Default24[40], x + m_scale * 25 + 1 + i * 40 * m_scale + (LIST_COLUMNS - MIN(LoadItemCount, LIST_COLUMNS)) * 20 * m_scale, y + m_scale * 69 + listTop, getOffScreen());
        }
        if (LoadItemCount > LIST_COLUMNS)
            DrawHScrollBar(x + m_scale * 20, y + m_scale * 163, m_scale * 200, LoadItemCount * 40, 200, first * 40);
    }
}

/* DrawMainMenuSkill 0x5b8f8, 4232 bytes: the skill tab of the main menu */
void DrawMainMenuSkill(void)
{
    int x = GetHScreenSizeX() - m_scale * 120;
    int y = GetHScreenSizeY() - m_scale * 120;
    /* width of each job name, by job line and rank */
    int jobNameWidths[12] = {59, 75, 61, 65, 65, 65, 55, 73, 65, 56, 79, 59};
    char groupNames[4][1000];
    int tabStep;
    int groupCount;
    int i;
    int offset;
    int entry;

    strcpy(groupNames[0], ppStr.rows[430]);
    strcpy(groupNames[1], ppStr1.rows[430]);
    strcpy(groupNames[2], ppStr2.rows[430]);
    strcpy(groupNames[3], " ");
    if (Xion.record.extreme != 1) {
        tabStep = m_scale * 43;
        groupCount = 3;
    } else {
        tabStep = m_scale * 40;
        groupCount = 4;
    }

    /* popups 232 and 233 replace this tab */
    if (GetPopup() == 232)
        return;
    if (GetPopup() == 233)
        return;

    DrawMainBase(3);
    DrawMainMenuIcon(3);

    for (i = 0; i < groupCount; i++) {
        if (GetMenuStateVal(2) == i && GetMenuStateDepth() > 1) {
            WINE_DrawImage24Fastest(&I_MainUI24[105], x - m_scale * 10 - 1, y + m_scale * 33 + tabStep * i, getOffScreen());
            TextDrawSentence(groupNames[i], x + m_scale * 12 + RelPos.values[0], y + m_scale * 56 + tabStep * i + RelPos.values[1], 80, 25, 15, 10, 0, 255, 255, m_scale, 1);
        } else {
            WINE_DrawImage24Fastest(&I_MainUI24[106], x - m_scale * 7, y + m_scale * 37 + tabStep * i, getOffScreen());
            TextDrawSentence(groupNames[i], x + m_scale * 12 + RelPos.values[0], y + m_scale * 56 + tabStep * i + RelPos.values[1], 80, 25, 1, 10, 0, 255, 255, m_scale, 1);
        }
        if (GetMenuStateVal(2) == i && GetMenuStateDepth() == 2)
            WINESetCursorTarget(x + m_scale * 19, y + m_scale * 62 + tabStep * i, 170);
        SetTouchArea(x - m_scale * 7, y + m_scale * 34 + tabStep * i, I_MainUI24[105].width, I_MainUI24[45].height + m_scale * 12, 0, i + 6);
    }

    if (Xion.record.extreme == 1)
        WINE_DrawImage24Fastest(&I_Default24[70], x + m_scale, y + m_scale * 165, getOffScreen());
    DrawUIBox24Width(&I_MainUI24[131], x - m_scale * 7, y + m_scale * 198, m_scale * 39);
    WINE_DrawImage24Fastest(&I_MainUI24[46], x + m_scale * 12, y + m_scale * 203, getOffScreen());
    DrawDigit24(&I_Default24[63], x + m_scale * 27, y + m_scale * 221, Xion.record.skillPoints, m_scale * 9 - 2, 13, 0, 2);

    if (GetMenuStateVal(2) == 3 && Xion.record.extremePoints != 0) {
        DrawUIBox24(&I_Default24[10], x + m_scale * 47, y + m_scale * 21 + m_scale * 102, m_scale * 190, m_scale * 105, 0);
        sprintf(TEMPchar.text, "%s%d%s", ppStr.rows[431], Xion.record.extremePoints, ppStr1.rows[431]);
        TextDraw_F(TEMPchar.text, x + m_scale * 141 + RelPos.values[0], y + m_scale * 145 + RelPos.values[1], 1, 10, m_scale, 1);
        DrawUIBox24(&I_Default24[8], x + m_scale * 107, y + m_scale * 180, m_scale * 73, m_scale * 30, 0);
        TextDraw_F(ppStr.rows[432], x + m_scale * 143 + RelPos.values[0], y + m_scale * 188 + RelPos.values[1], 1, 10, m_scale, 1);
        SetTouchArea(x + m_scale * 107, y + m_scale * 180, m_scale * 73, m_scale * 30, 5, 20);
    }

    if (gSkillCount[GetMenuStateVal(2)] != 0) {
        for (i = 0; i < gSkillCount[GetMenuStateVal(2)]; i++) {
            if (GetMenuStateVal(3) == i) {
                WINE_DrawImage24Fastest(&I_MainUI24[135], x + m_scale * 35 + i % SKILL_COLUMNS * 42 * m_scale, y + m_scale * 36 + i / SKILL_COLUMNS * 40 * m_scale, getOffScreen());
                WINE_DrawImage24Fastest(&I_MainUI24[136], x + m_scale * 32 + i % SKILL_COLUMNS * 42 * m_scale - 1, y + m_scale * 33 + i / SKILL_COLUMNS * 40 * m_scale, getOffScreen());
            } else {
                WINE_DrawImage24Fastest(&I_MainUI24[135], x + m_scale * 35 + i % SKILL_COLUMNS * 42 * m_scale, y + m_scale * 36 + i / SKILL_COLUMNS * 40 * m_scale, getOffScreen());
            }
            DrawItemIcon(&I_Icon[i], x + m_scale * 46 + i % SKILL_COLUMNS * 42 * m_scale, y + m_scale * 47 + i / SKILL_COLUMNS * 40 * m_scale, 0);
            if (GetSkillLevel(GetMenuStateVal(2), i) == 0)
                WINE_FillRect(x + m_scale * 46 + i % SKILL_COLUMNS * 42 * m_scale, y + m_scale * 47 + i / SKILL_COLUMNS * 40 * m_scale, m_scale * 20, m_scale * 20, 0, 128, getOffScreen());
            DrawDigit24(&I_Default24[28], x + m_scale * 68 + i % SKILL_COLUMNS * 42 * m_scale, y + m_scale * 64 + i / SKILL_COLUMNS * 40 * m_scale, GetSkillLevel(GetMenuStateVal(2), i), m_scale * 6, 10, 0, 2);
            if (GetMenuStateVal(3) == i && GetMenuStateDepth() == 3)
                WINESetCursorTarget(x + m_scale * 56 + i % SKILL_COLUMNS * 42 * m_scale, y + m_scale * 57 + i / SKILL_COLUMNS * 40 * m_scale + GetMenuStateVal2(3) * 35 * m_scale, 170);
            SetTouchArea(x + m_scale * 40 + i % SKILL_COLUMNS * 42 * m_scale, y + m_scale * 41 + i / SKILL_COLUMNS * 40 * m_scale, m_scale * 32, m_scale * 32, m_scale * 4, i + 10);
        }

        if (GetMenuStateDepth() == 3 && GetPopup() == 0) {
            DrawUIBox24alpha(&I_Default24[10], x + m_scale * 36, y + m_scale * 18 + m_scale * 100, m_scale * 208, m_scale * 118, 120, 0);
            DrawSkillDescrib(GetMenuStateVal(2), GetMenuStateVal(3), GetMenuStateVal2(3), x + m_scale * 42, y + m_scale * 19 + m_scale * 102, 0);
        }
        if (GetMenuStateDepth() != 4)
            return;

        DrawUIBox24alpha(&I_Default24[10], x + m_scale * 47, y + m_scale * 82, m_scale * 190, m_scale * 103, 200, 0);
        WINE_DrawImage24Fastest(&I_MainUI24[135], x + m_scale * 53, y + m_scale * 89, getOffScreen());
        DrawItemIcon(&I_Icon[GetMenuStateVal(3)], x + m_scale * 64, y + m_scale * 100, 0);
        entry = GetMenuStateVal(3);
        TextDrawBold(pSkill.groups[GetMenuStateVal(2)][entry].name, x + m_scale * 100 + RelPos.values[0], y + m_scale * 105 + RelPos.values[1], 0xffdf, m_scale, 0);
        if (pSkill.groups[GetMenuStateVal(2)][entry].unk_1a[0] == 2 || pSkill.groups[GetMenuStateVal(2)][entry].unk_1a[0] == 4) {
            DrawUIBox24Width(&I_Default24[9], x + m_scale * 57, y + m_scale * 135, m_scale * 75);
            DrawUIBox24Width(&I_Default24[9], x + m_scale * 152, y + m_scale * 135, m_scale * 75);
            TextDrawSentence(ppStr.rows[433], x + m_scale * 95 + RelPos.values[0], y + m_scale * 152 + RelPos.values[1], 150, 22, 2 - GetMenuStateVal(4), 10, 2, 255, 255, m_scale, 1);
            TextDrawSentence(ppStr.rows[434], x + m_scale * 190 + RelPos.values[0], y + m_scale * 152 + RelPos.values[1], 150, 22, GetMenuStateVal(4) + 1, 10, 2, 255, 255, m_scale, 1);
            WINESetCursorTarget(x + m_scale * 95 + GetMenuStateVal(4) * 95 * m_scale, y + m_scale * 155, 170);
            SetTouchArea(x + m_scale * 57, y + m_scale * 135, m_scale * 75, I_Default24[9].height, m_scale * 5, 6);
            SetTouchArea(x + m_scale * 152, y + m_scale * 135, m_scale * 75, I_Default24[9].height, m_scale * 5, 7);
        } else {
            DrawUIBox24Width(&I_Default24[9], x + m_scale * 57 + m_scale * 47, y + m_scale * 135, m_scale * 75);
            TextDrawSentence(ppStr.rows[435], x + m_scale * 95 + RelPos.values[0] + m_scale * 47, y + m_scale * 152 + RelPos.values[1], 150, 22, 2, 10, 2, 255, 255, m_scale, 1);
            WINESetCursorTarget(x + m_scale * 95 + m_scale * 47, y + m_scale * 155, 170);
            SetTouchArea(x + m_scale * 57 + m_scale * 47, y + m_scale * 135, m_scale * 75, I_Default24[9].height, m_scale * 5, 6);
        }
    } else if (GetMenuStateVal(2) == 1) {
        if (GetMenuStateDepth() <= 2) {
            offset = 0;
            for (i = 0; i < JOB_TIERS; i++) {
                DrawUIBox24Width(&I_Default24[9], x + m_scale * 40 + offset * m_scale, y + m_scale * 37, (jobNameWidths[Xion.record.job / 3 * 3 + i] + 2) * m_scale);
                DrawJobName(i + Xion.record.job / 3 * 3, GetMenuStateVal(2), x + m_scale * 40 + offset * m_scale + (jobNameWidths[i + Xion.record.job / 3 * 3] / 2 + 2) * m_scale, y + m_scale * 49, 11);
                SetTouchArea(x + m_scale * 40 + offset * m_scale, y + m_scale * 37, (jobNameWidths[Xion.record.job / 3 * 3 + i] + 2) * m_scale, I_Default24[9].height, 0, i + 10);
                offset += jobNameWidths[Xion.record.job / 3 * 3 + i] + 2;
            }
            DrawDescript(0, 4);
        } else {
            offset = 0;
            for (i = 0; i < JOB_TIERS; i++) {
                if (i == GetMenuStateVal(3)) {
                    DrawUIBox24Width(&I_MainUI24[138], x + m_scale * 40 + offset * m_scale, y + m_scale * 37 + 1, (jobNameWidths[Xion.record.job / 3 * 3 + i] + 2) * m_scale);
                    DrawJobName(i + Xion.record.job / 3 * 3, GetMenuStateVal(2), x + m_scale * 40 + offset * m_scale + (jobNameWidths[i + Xion.record.job / 3 * 3] / 2 + 2) * m_scale, y + m_scale * 49, 11);
                    WINESetCursorTarget(x + m_scale * 40 + jobNameWidths[Xion.record.job / 3 * 3 + i] / 2 * m_scale + offset * m_scale, y + m_scale * 54, 170);
                } else {
                    DrawUIBox24Width(&I_Default24[9], x + m_scale * 40 + offset * m_scale, y + m_scale * 37, (jobNameWidths[Xion.record.job / 3 * 3 + i] + 2) * m_scale);
                    DrawJobName(i + Xion.record.job / 3 * 3, GetMenuStateVal(2), x + m_scale * 40 + offset * m_scale + (jobNameWidths[i + Xion.record.job / 3 * 3] / 2 + 2) * m_scale, y + m_scale * 49, 11);
                }
                SetTouchArea(x + m_scale * 40 + offset * m_scale, y + m_scale * 37, (jobNameWidths[Xion.record.job / 3 * 3 + i] + 2) * m_scale, I_Default24[9].height, 0, i + 10);
                offset += jobNameWidths[Xion.record.job / 3 * 3 + i] + 2;
            }
            DrawDescript(1, 1);
        }
    } else if (GetMenuStateVal(2) == 2) {
        if (Xion.record.jobAdvancement == 0) {
            DrawUIBox24alpha(&I_Default24[10], x + m_scale * 71, y + m_scale * 60, m_scale * 140, m_scale * 22, 120, 2);
            TextDraw_F(ppStr.rows[437], x + m_scale * 141 + RelPos.values[0], y + m_scale * 64 + RelPos.values[1], 15, 10, m_scale, 1);
            DrawUIBox24Width(&I_Default24[9], x + m_scale * 66, y + m_scale * 88, m_scale * 150);
            TextDrawSentence(ppStr.rows[438], x + m_scale * 141 + RelPos.values[0], y + m_scale * 105 + RelPos.values[1], 270, 24, 1, 10, 2, 255, 255, m_scale, 1);
        } else if (GetMenuStateDepth() <= 2) {
            DrawUIBox24Width(&I_Default24[9], x + m_scale * 70, y + m_scale * 37, m_scale * 142);
            DrawJobName(Xion.record.job, GetMenuStateVal(2), x + m_scale * 140, y + m_scale * 49, 1);
            DrawDescript(0, 4);
        } else {
            DrawUIBox24Width(&I_MainUI24[138], x + m_scale * 80, y + m_scale * 37 + 1, m_scale * 122);
            DrawJobName(Xion.record.job, GetMenuStateVal(2), x + m_scale * 140, y + m_scale * 49, 1);
            WINESetCursorTarget(x + m_scale * 140, y + m_scale * 60, 170);
            DrawDescript(1, 1);
        }
    }
}
