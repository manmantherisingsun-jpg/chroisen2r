#ifdef C2R_PORT
#include <stdio.h>
#endif

#include "../include/wine-drawing.h"
#include "../include/skill.h"
#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/language.h"
#include "../include/graphics-globals.h"
#include "../include/popup.h"
#include "../include/image.h"
#include "../include/item-icon-state.h"
#include "../include/frame-buffer.h"

extern int GetHScreenSizeX(void), GetHScreenSizeY(void), getBottomletter(char *);
extern void DrawUIBox24(Image24 *, int, int, int, int, int);
extern void DrawSelectBox(int x, int y, int width, int height, signed char border, unsigned char shade, unsigned char alpha);
extern void DrawItemIcon(Image24 *, int, int, int);

extern void TextDraw_F(char *, int, int, int, int, int, int);
extern void WINESetCursorTarget(int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);
#ifndef C2R_PORT
extern int sprintf(char *, const char *, ...);
#endif

/* DrawExtreamSkillSelect2: confirm popup for an extreme skill (icon, "<skill> ..." question, two buttons). */
void DrawExtreamSkillSelect2(void) {
    int height = m_scale * 120;
    int width = m_scale * 220;
    int x = GetHScreenSizeX() - (width >> 1);
    int y = GetHScreenSizeY() - (height >> 1);

    DrawUIBox24(&I_Default24[10], x, y, width, height, 0);
    WINE_DrawImage24Fastest(&I_MainUI24[36], x + m_scale * 18, y + m_scale * 20, getOffScreen());
    DrawItemIcon(&I_Icon[PopupState.unsignedValues[1] & 15], x + m_scale * 24, y + m_scale * 27, 0);
    if (getBottomletter(pSkill.groups[4][PopupState.unsignedValues[1] & 15].name) == 1) {
        if (nLanguage == 0)
            sprintf(TEMPchar.text, "%s%s", ppStr.text + 671000,
                    pSkill.groups[4][PopupState.unsignedValues[1] & 15].name);
        else
            sprintf(TEMPchar.text, "%s%s", pSkill.groups[4][PopupState.unsignedValues[1] & 15].name,
                    ppStr.text + 671000);
    } else {
        if (nLanguage == 0)
            sprintf(TEMPchar.text, "%s%s", ppStr.text + 672000,
                    pSkill.groups[4][PopupState.unsignedValues[1] & 15].name);
        else
            sprintf(TEMPchar.text, "%s%s", pSkill.groups[4][PopupState.unsignedValues[1] & 15].name,
                    ppStr.text + 672000);
    }
    TextDraw_F(TEMPchar.text, x + m_scale * 130 + RelPos.values[0], y + m_scale * 30 + RelPos.values[1], 1, 10,
               m_scale, 1);
    DrawSelectBox(GetHScreenSizeX() - m_scale * 85 + PopupState.values[0] % 2 * 96 * m_scale, y + height - m_scale * 50,
                  m_scale * 73, m_scale * 30, 0, 32, 255);
    DrawUIBox24(&I_Default24[8], GetHScreenSizeX() - m_scale * 85 + (1 - PopupState.values[0] % 2) * 96 * m_scale,
                y + height - m_scale * 50, m_scale * 73, m_scale * 30, 0);
    WINESetCursorTarget(GetHScreenSizeX() - m_scale * 49 + PopupState.values[0] % 2 * 96 * m_scale,
                        y + height - m_scale * 30, 170);
    TextDraw_F(ppStr.text + 203000, GetHScreenSizeX() - m_scale * 49 + RelPos.values[0],
               y + height - m_scale * 41 + RelPos.values[1], 1, 10, m_scale, 1);
    TextDraw_F(ppStr1.text + 203000, GetHScreenSizeX() + m_scale * 48 + RelPos.values[0],
               y + height - m_scale * 41 + RelPos.values[1], 1, 10, m_scale, 1);
    SetTouchArea(GetHScreenSizeX() - m_scale * 85, y + height - m_scale * 50, m_scale * 73, m_scale * 30, 5, 0);
    /* the second button sits one 96-pixel step to the right of the first */
    SetTouchArea(GetHScreenSizeX() - m_scale * 85 + m_scale * 96, y + height - m_scale * 50, m_scale * 73, m_scale * 30, 5, 1);
}
