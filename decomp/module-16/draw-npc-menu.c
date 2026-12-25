#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/wine-drawing.h"
#include "../include/primitive.h"
#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/graphics-globals.h"
#include "../include/graphics-state.h"
#include "../include/image.h"
#include "../include/player.h"
#include "../include/entity.h"
#include "../include/event.h"
#include "../include/frame-buffer.h"

enum {
    NPC_MENU_COUNT = 25    /* one bit per menu in the NPC's dialogue mask */
};

extern unsigned char Ani12[];

extern int GetHScreenSizeX(void), GetHScreenSizeY(void), GetMenuStateDepth(void), GetMenuStateVal(int);
extern int getSelectedNpcMenu(int, int);
#ifndef C2R_PORT
extern char *strcpy(char *, const char *);
#endif
extern void DrawSmallBase(int, int, int);
extern void DrawNpcMenuTitle(int, int);
extern void DrawMainBase(int);
extern void DrawUIBox24Width(Image24 *, int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);
extern void TextDrawSentence(const char *, int, int, int, int, int, int, int, int, int, int, int);
extern void WINESetCursorTarget(int, int, int);

extern void DrawNPCQuestList(void), DrawMart(void), DrawETCMart(void), DrawSell(void), DrawExInven(void);
extern void DrawAuction(void), DrawHairStyle(void), DrawTelePortList(void), DrawHarbor(void);
extern void DrawEnemyTownItem(void), DrawDungeonDescript(void), DrawEnemyTownTelePortList(void);
extern void DrawDungeonTelePortList(void), DrawArenaMenu(void), DrawMakeRebirthSet(int);

/* DrawNPCMenu 0x74890, 1684 bytes: the NPC's menu buttons (depth 1) or the selected menu's screen. */
void DrawNPCMenu(void)
{
    int x = GetHScreenSizeX() - m_scale * 120;
    int y = GetHScreenSizeY() - m_scale * 120;
    int menus = gEntity.entities[Xion.record.npc].dialogue;
    int i;
    int slot;
    int count;
    int height;
    int offset;
    char label[NPC_MENU_COUNT][1000];

    strcpy(label[0], ppStr.text + 560000);
    strcpy(label[1], ppStr1.text + 560000);
    strcpy(label[2], ppStr2.text + 560000);
    strcpy(label[3], ppStr3.text + 560000);
    strcpy(label[4], ppStr1.text + 559000);
    strcpy(label[5], ppStr2.text + 559000);
    strcpy(label[6], ppStr3.text + 559000);
    strcpy(label[7], ppStr1.text + 558000);
    strcpy(label[8], ppStr2.text + 558000);
    strcpy(label[9], ppStr3.text + 558000);
    strcpy(label[10], ppStr.text + 561000);
    strcpy(label[11], ppStr1.text + 561000);
    strcpy(label[12], ppStr2.text + 561000);
    strcpy(label[13], ppStr3.text + 561000);
    strcpy(label[14], ppStr1.text + 562000);
    strcpy(label[15], ppStr2.text + 562000);
    strcpy(label[16], ppStr3.text + 562000);
    strcpy(label[17], ppStr1.text + 563000);
    strcpy(label[18], ppStr2.text + 563000);
    strcpy(label[19], ppStr3.text + 563000);
    strcpy(label[20], ppStr.text + 562000);
    strcpy(label[21], ppStr1.text + 564000);
    strcpy(label[22], ppStr2.text + 564000);
    strcpy(label[23], ppStr3.text + 564000);
    strcpy(label[24], ppStr1.text + 565000);

    /* Either pending-menu flag blocks the menu; the compiler merges these two
       adjacent byte loads into the single halfword read the original makes. */
    if (DESet.record.strenthenOpen != 0 || DESet.record.magicGiveOpen != 0)
        return;

    if (GetMenuStateDepth() == 1) {
        count = 0;
        for (i = 0; i < NPC_MENU_COUNT; i++)
            if ((menus >> i) & 1)
                count++;
        height = ((count + 1) >> 1) * 45 + 60;
        DrawSmallBase(0, height, 0);
        offset = height / 2 - 120;
        DrawNpcMenuTitle(1, -(offset + 5) * m_scale);
        slot = 0;
        for (i = 0; i < NPC_MENU_COUNT; i++) {
            if ((menus >> i) & 1) {
                if (GetMenuStateVal(1) == slot && GetMenuStateDepth() == 1)
                    DrawUIBox24Width(&I_MainUI24[123], x + m_scale * 26 + (slot & 1) * 105 * m_scale,
                                     y + m_scale * 53 + (slot >> 1) * 45 * m_scale - offset * m_scale, m_scale * 85);
                else
                    DrawUIBox24Width(&I_Default24[9], x + m_scale * 28 + (slot & 1) * 105 * m_scale,
                                     y + m_scale * 55 + (slot >> 1) * 45 * m_scale - offset * m_scale, m_scale * 81);
                SetTouchArea(x + m_scale * 31 + (slot & 1) * 105 * m_scale, y + m_scale * 55 + (slot >> 1) * 45 * m_scale - offset * m_scale,
                             m_scale * 75, I_Default24[9].height, m_scale * 7, slot);
                if (GetMenuStateVal(1) == slot && GetMenuStateDepth() == 1) {
                    TextDrawSentence(label[i], x + m_scale * 69 + (slot & 1) * 105 * m_scale + RelPos.values[0],
                                     y + m_scale * 72 + (slot >> 1) * 45 * m_scale + RelPos.values[1] - offset * m_scale,
                                     150, 22, 15, 10, 0, 255, 255, m_scale, 1);
                    WINESetCursorTarget(x + m_scale * 68 + (slot & 1) * 105 * m_scale,
                                        y + m_scale * 78 + (slot >> 1) * 45 * m_scale - offset * m_scale, 170);
                } else {
                    TextDrawSentence(label[i], x + m_scale * 69 + (slot & 1) * 105 * m_scale + RelPos.values[0],
                                     y + m_scale * 72 + (slot >> 1) * 45 * m_scale + RelPos.values[1] - offset * m_scale,
                                     150, 22, 1, 10, 0, 255, 255, m_scale, 1);
                }
                if (i == 1 && gEntity.entities[Xion.record.npc].subQuestCount != 0)
                    WINE_DrawImage24alpha(&I_Default24[98],
                                          x + m_scale * 45 + (slot & 1) * 105 * m_scale - I_Default24[98].width / 2,
                                          y + m_scale * 74 + (slot >> 1) * 45 * m_scale - offset * m_scale - I_Default24[98].height / 2,
                                          I_Default24[98].width, I_Default24[98].height, 0, 0, 0, 32,
                                          ((Ani12[(subframe >> 1) % 12] >> 1) + 15) * 8, getOffScreen());
                slot++;
            }
        }
        return;
    }

    switch (getSelectedNpcMenu(gEntity.entities[Xion.record.npc].dialogue, GetMenuStateVal(1))) {
    case 1:
        DrawMainBase(0);
        DrawNpcMenuTitle(2, 0);
        DrawNPCQuestList();
        break;
    case 3:
        DrawMainBase(0);
        DrawMart();
        break;
    case 5:
        DrawMainBase(0);
        DrawETCMart();
        break;
    case 6:
        DrawMainBase(0);
        DrawSell();
        break;
    case 7:
        DrawExInven();
        break;
    case 8:
        DrawAuction();
        break;
    case 11:
        DrawTelePortList();
        break;
    case 10:
        DrawHairStyle();
        break;
    case 13:
        DrawSmallBase(0, 140, 0);
        DrawHarbor();
        break;
    case 15:
        DrawEnemyTownItem();
        break;
    case 17:
        DrawDungeonDescript();
        break;
    case 18:
        DrawEnemyTownTelePortList();
        break;
    case 20:
        DrawArenaMenu();
        break;
    case 19:
        DrawDungeonTelePortList();
        break;
    case 21:
        DrawMainBase(5);
        DrawMakeRebirthSet(0);
        break;
    case 22:
        DrawMainBase(0);
        DrawMakeRebirthSet(1);
        break;
    }
}
