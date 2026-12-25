#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/wine-drawing.h"
#include "../include/primitive.h"
#include "../include/geometry.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"
#include "../include/player.h"
#include "../include/skill.h"
#include "../include/text.h"
#include "../include/frame-buffer.h"

enum {
    SKILL_OPTIONS = 3,     /* SkillRecord.kinds/equations/parameters/values */
    NO_PARAMETER = 255,    /* unk_28[1] == 255: the effect is a plain percentage */
    MONTH_TICKS = 12       /* invented name: duration values are stored in twelfths */
};

extern Image24 I_MainUI[10];   /* 0x4c6c6c, 160 bytes */

extern int GetSkillLevel(int group, int index);
extern int getSkillIndexInAll(int, int);
extern int getFormalEquationVal(int level, int power, int base, int scale);
extern void getItemOptionval(int, char *, int, int, int);
extern void TextDrawBold(const char *, int, int, int, int, int);
extern void TextDraw_F(const char *, int, int, int, int, int, int);
extern int TextDrawSentence(const char *, int, int, int, int, int, int, int, int, int, int, int);
extern int str_width(const void *input, int scale);
extern void DrawSkillType(int, int, int, int);
extern void setAlpha(int value);


#ifndef C2R_PORT
extern int sprintf(char *, const char *, ...);
extern char *strcpy(char *, const char *);
#endif

/* DrawSkillDescrib 0x5b038, 2240 bytes */
void DrawSkillDescrib(int group, int index, int unused, int x, int y, int noLevel)
{
    int lineHeight = m_scale * 14;
    int color;
    int lines;
    int value;
    int slot;
    int i;
    int count;

    if (pSkill.groups[group][index].unk_1a[0] == 2)
        color = 0x7df;
    else if (pSkill.groups[group][index].unk_1a[0] == 1)
        color = 0x1755;
    else if (pSkill.groups[group][index].unk_1a[0] != 4)
        color = 0xffff;
    else
        color = 0xff80;
    TextDrawBold(pSkill.groups[group][index].name, x + RelPos.values[0], y + RelPos.values[1], color, 3, 0);

    if (noLevel == 0) {
        if (Xion.record.learnedLevelBonus != 0 && pSkill.groups[group][index].level != 0) {
            sprintf(TEMPchar.text, "LV %d|05+%d| / MAX %d", pSkill.groups[group][index].level,
                    Xion.record.learnedLevelBonus, pSkill.groups[group][index].unk_1a[3]);
            TextDraw_F(TEMPchar.text, x + RelPos.values[0] + m_scale * 196, y + RelPos.values[1] + m_scale - 1, 1, 10, 3, 2);
        } else {
            sprintf(TEMPchar.text, "LV %d / MAX %d", GetSkillLevel(group, index), pSkill.groups[group][index].unk_1a[3]);
            TextDraw_F(TEMPchar.text, x + RelPos.values[0] + m_scale * 196, y + RelPos.values[1] + m_scale - 1, 1, 10, 3, 2);
        }
        setAlpha(255);
    }

    DrawSkillType(pSkill.groups[group][index].unk_1a[0], x + str_width(pSkill.groups[group][index].name, 3), y, color);
    value = 0;
    lines = TextDrawSentence(pSkill.groups[group][index].description, x + RelPos.values[0] - m_scale * 2,
                             y + RelPos.values[1] + m_scale * 15, m_scale * 200, lineHeight, 0xe612, 0xf81f, 0, 255, 255, 3, 0);

    if (pSkill.groups[group][index].unk_1a[2] != 0 && GetSkillLevel(group, index) == 0) {
        /* Retail keeps value, the packed prerequisite index and its group in one register (r5), so
           the original reuses value here; the first getItemOptionval(2, ...) below sees it. */
        value = getSkillIndexInAll(pSkill.groups[group][index].unk_1a[1], 0);
        if (value >= 0) {
            slot = value & 0xffff;
            value >>= 16;
            sprintf(TEMPchar.text, "%s%sLv%d", ppStr.rows[443], pSkill.groups[value][slot].name,
                    pSkill.groups[group][index].unk_1a[2]);
            if (GetSkillLevel(value, slot) >= pSkill.groups[group][index].unk_1a[2])
                TextDraw_F(TEMPchar.text, x + RelPos.values[0] - m_scale * 2,
                           y + RelPos.values[1] + m_scale * 15 + lines * lineHeight, 1, 17, 3, 0);
            else
                TextDraw_F(TEMPchar.text, x + RelPos.values[0] - m_scale * 2,
                           y + RelPos.values[1] + m_scale * 15 + lines * lineHeight, 7, 17, 3, 0);
        }
        lines++;
    }

    count = 0;
    for (i = 0; i < SKILL_OPTIONS; i++) {
        if (pSkill.groups[group][index].kinds[i] != 0) {
            getItemOptionval(2, TEMPchar.text, pSkill.groups[group][index].kinds[i], value, 19);
            TextDraw_F(TEMPchar.text, x + RelPos.values[0] - m_scale * 2,
                       y + RelPos.values[1] + m_scale * 15 + (lines + count) * lineHeight, 1, 17, 3, 0);
            if (GetSkillLevel(group, index) == 0)
                strcpy(TEMPchar.text, "-");
            else {
                value = getFormalEquationVal(GetSkillLevel(group, index), pSkill.groups[group][index].equations[i],
                                             pSkill.groups[group][index].values[i], pSkill.groups[group][index].parameters[i]);
                getItemOptionval(3, TEMPchar.text, pSkill.groups[group][index].kinds[i], value, 19);
            }
            TextDraw_F(TEMPchar.text, x + RelPos.values[0] + m_scale * 135,
                       y + RelPos.values[1] + m_scale * 15 + (lines + count) * lineHeight, 1, 17, 3, 2);
            value = getFormalEquationVal(GetSkillLevel(group, index) + 1, pSkill.groups[group][index].equations[i],
                                         pSkill.groups[group][index].values[i], pSkill.groups[group][index].parameters[i]);
            getItemOptionval(3, TEMPchar.text, pSkill.groups[group][index].kinds[i], value, 19);
            TextDraw_F(TEMPchar.text, x + RelPos.values[0] + m_scale * 196,
                       y + RelPos.values[1] + m_scale * 15 + (lines + count) * lineHeight, 1, 17, 3, 2);
            count++;
        }
    }

    if (pSkill.groups[group][index].unk_1a[0] == 2 || pSkill.groups[group][index].unk_1a[0] == 4) {
        TextDraw_F(ppStr.rows[444], x + RelPos.values[0] - m_scale * 2,
                   y + RelPos.values[1] + m_scale * 15 + (lines + count) * lineHeight, 1, 17, 3, 0);
        if (pSkill.groups[group][index].unk_28[1] != NO_PARAMETER) {
            value = getFormalEquationVal(GetSkillLevel(group, index), pSkill.groups[group][index].unk_28[0],
                                         pSkill.groups[group][index].unk_28[1], pSkill.groups[group][index].unk_28[2]);
            if (GetSkillLevel(group, index) == 0)
                strcpy(TEMPchar.text, "-");
            else
                sprintf(TEMPchar.text, "%d", value);
            TextDraw_F(TEMPchar.text, x + RelPos.values[0] + m_scale * 135,
                       y + RelPos.values[1] + m_scale * 15 + (lines + count) * lineHeight, 1, 17, 3, 2);
            value = getFormalEquationVal(GetSkillLevel(group, index) + 1, pSkill.groups[group][index].unk_28[0],
                                         pSkill.groups[group][index].unk_28[1], pSkill.groups[group][index].unk_28[2]);
            sprintf(TEMPchar.text, "%d", value);
            TextDraw_F(TEMPchar.text, x + RelPos.values[0] + m_scale * 196,
                       y + RelPos.values[1] + m_scale * 15 + (lines + count) * lineHeight, 1, 17, 3, 2);
        } else {
            if (GetSkillLevel(group, index) == 0)
                strcpy(TEMPchar.text, "-");
            else
                sprintf(TEMPchar.text, "%d%%", pSkill.groups[group][index].unk_28[2]);
            TextDraw_F(TEMPchar.text, x + RelPos.values[0] + m_scale * 135,
                       y + RelPos.values[1] + m_scale * 15 + (lines + count) * lineHeight, 1, 17, 3, 2);
            sprintf(TEMPchar.text, "%d%%", pSkill.groups[group][index].unk_28[2]);
            TextDraw_F(TEMPchar.text, x + RelPos.values[0] + m_scale * 196,
                       y + RelPos.values[1] + m_scale * 15 + (lines + count) * lineHeight, 1, 17, 3, 2);
        }

        TextDraw_F(ppStr.rows[445], x + RelPos.values[0] - m_scale * 2,
                   y + RelPos.values[1] + m_scale * 15 + (lines + (count + 1)) * lineHeight, 1, 17, 3, 0);
        value = getFormalEquationVal(GetSkillLevel(group, index), 0, pSkill.groups[group][index].baseCooldown * MONTH_TICKS,
                                     pSkill.groups[group][index].unk_28[3]);
        if (GetSkillLevel(group, index) == 0)
            strcpy(TEMPchar.text, "-");
        else
            sprintf(TEMPchar.text, "%d%s", value / MONTH_TICKS, ppStr.rows[390]);
        TextDraw_F(TEMPchar.text, x + RelPos.values[0] + m_scale * 135,
                   y + RelPos.values[1] + m_scale * 15 + (lines + (count + 1)) * lineHeight, 1, 17, 3, 2);
        value = getFormalEquationVal(GetSkillLevel(group, index) + 1, 0, pSkill.groups[group][index].baseCooldown * MONTH_TICKS,
                                     pSkill.groups[group][index].unk_28[3]);
        sprintf(TEMPchar.text, "%d%s", value / MONTH_TICKS, ppStr.rows[390]);
        TextDraw_F(TEMPchar.text, x + RelPos.values[0] + m_scale * 196,
                   y + RelPos.values[1] + m_scale * 15 + (lines + (count + 1)) * lineHeight, 1, 17, 3, 2);
        count += 2;
    }

    WINE_DrawImage24(&I_MainUI24[23], x + m_scale * 140,
                     y + m_scale * 6 + lines * 15 * m_scale + (count * 15 >> 1) * m_scale, m_scale * 25,
                     I_MainUI24[23].height, m_scale * 36, 0, 0, 32, getOffScreen());
    WINE_DrawImage(&I_MainUI[5], x + m_scale * 137,
                   y + m_scale * 15 + lines * 15 * m_scale + (count * 15 >> 1) * m_scale, I_MainUI[5].width,
                   I_MainUI[5].height, 0, 0, 0, 255, 32, 0xf81f, getOffScreen());
}
