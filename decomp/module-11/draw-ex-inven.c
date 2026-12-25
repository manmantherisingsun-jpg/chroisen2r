#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/wine-drawing.h"
#include "../include/primitive.h"
#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/graphics-globals.h"
#include "../include/graphics-state.h"
#include "../include/menu-state.h"
#include "../include/image.h"
#include "../include/player.h"
#include "../include/entity.h"
#include "../include/frame-buffer.h"

extern unsigned char Ani12[];

extern int GetHScreenSizeX(void), GetHScreenSizeY(void), GetMenuStateDepth(void), GetMenuStateVal(int);
#ifndef C2R_PORT
extern char *strcpy(char *, const char *);
#endif
extern void DrawSmallBase(int, int, int);
extern void DrawNpcMenuTitle(int, int);
extern void DrawUIBox24Width(Image24 *, int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);
extern void TextDraw_F(const char *, int, int, int, int, int, int);
extern void WINESetCursorTarget(int, int, int);

extern void DrawMyInven(void), DrawExInven2(void);

/* DrawExInven 0x570c8, 868 bytes: the NPC storage menu. At depth 2 it draws the
   two-button chooser (own inventory / extra inventory) laid out like the NPC
   menu in DrawNPCMenu; at depths 3 and 4 it draws the chosen inventory. */
void DrawExInven(void)
{
    int x = GetHScreenSizeX() - m_scale * 120;
    int y = GetHScreenSizeY() - m_scale * 120;
    int height = 105;
    int offset = height / 2 - 120;
    int i;
    int slot;
    char label[2][10];

    strcpy(label[0], ppStr.text + 417000);
    strcpy(label[1], ppStr1.text + 417000);

    switch (GetMenuStateDepth()) {
    case 2:
        DrawSmallBase(0, height, 0);
        DrawNpcMenuTitle(1, -(offset + 5) * m_scale);
        slot = 0;
        for (i = 0; i < 2; i++) {
            if (GetMenuStateVal(2) == slot && GetMenuStateDepth() == 2) {
                DrawUIBox24Width(&I_MainUI24[123], x + m_scale * 29 + (slot % 2) * 105 * m_scale,
                                 y + m_scale * 53 - offset * m_scale, m_scale * 79);
                TextDraw_F(label[i], x + m_scale * 68 + (slot % 2) * 105 * m_scale + RelPos.values[0],
                           y + m_scale * 67 + RelPos.values[1] - offset * m_scale, 15, 10, m_scale, 1);
                WINESetCursorTarget(x + m_scale * 68 + (slot % 2) * 105 * m_scale,
                                    y + m_scale * 80 - offset * m_scale, 170);
            } else {
                DrawUIBox24Width(&I_Default24[9], x + m_scale * 31 + (slot % 2) * 105 * m_scale,
                                 y + m_scale * 55 - offset * m_scale, m_scale * 75);
                TextDraw_F(label[i], x + m_scale * 68 + (slot % 2) * 105 * m_scale + RelPos.values[0],
                           y + m_scale * 67 + RelPos.values[1] - offset * m_scale, 1, 10, m_scale, 1);
            }
            if (i == 1 && gEntity.entities[Xion.record.npc].subQuestCount != 0)
                WINE_DrawImage(&I_Default[7], x + m_scale * 45 + (slot % 2) * 105 * m_scale - I_Default[7].width / 2,
                               y + m_scale * 74 - offset * m_scale - I_Default[7].height / 2,
                               I_Default[7].width, I_Default[7].height, 0, 0, 0, 255,
                               (Ani12[(subframe >> 1) % 12] >> 1) + 15, ClearVal, getOffScreen());
            SetTouchArea(x + m_scale * 31 + (slot % 2) * 105 * m_scale, y + m_scale * 55 - offset * m_scale,
                         m_scale * 75, I_Default24[9].height, m_scale * 7, slot);
            slot++;
        }
        break;
    case 3:
    case 4:
        if (GetMenuStateVal(2) == 0)
            DrawMyInven();
        else
            DrawExInven2();
        break;
    }
}
