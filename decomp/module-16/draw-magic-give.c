#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/wine-drawing.h"
#include "../include/primitive.h"
#include "../include/geometry.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"
#include "../include/default-images.h"
#include "../include/item.h"
#include "../include/item-banks.h"
#include "../include/item-globals.h"
#include "../include/menu.h"
#include "../include/menu-state.h"
#include "../include/selected-items.h"
#include "../include/text.h"
#include "../include/frame-buffer.h"

enum {
    MAGIC_SLOTS = 5,
    SLOT_SIZE = 40,
    OPTION_SIZE = 70,
    STONE_SLOTS = 4,
    CURSOR_ARROW = 170,
    STATE_MAGIC_SHOP = 9,      /* PrevStateTag of the magic shop: one fixed price */
    OPTION_TEXT_SIZE = 256
};

extern Image24 I_Icon[30];

extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern int GetMenuStateDepth(void);
extern int GetMenuStateVal(int), GetMenuStateVal2(int);
extern void DrawUIBox24(Image24 *, int, int, int, int, int);
extern void DrawUIBox24alpha(Image24 *, int, int, int, int, int, int);
extern void DrawItemSimpleBox(Item *, Image24 *, int, int, int);
extern void TextDraw_F(const char *, int, int, int, int, int, int);
extern void TextDrawSentence(const char *, int, int, int, int, int, int, int, int, int, int, int);



extern void DrawItemIcon(Image24 *, int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);
extern void WINESetCursorTarget(int, int, int);
extern void DrawHScrollBar(int, int, int, int, int, int);
extern void DrawDigit24(Image24 *, int, int, int, int, int, int, int);
extern int GetGold(void);
extern void UseGold(int);
extern int GetItemCount(int, int);
extern int GetMagicGiveCount(Item *);
extern int GetMagicGiveGold(Item *, int);
extern void GiveMagic(Item *, int, int);
extern void getItemOptionval(int, char *, int, int, int);
extern void TrashItemKind(unsigned kind, unsigned index, int count);
extern void CheckTitleName(unsigned kind, unsigned variant, int amount);
extern void QuestValCheck_ETC(int);
extern int SaveData(int slot);
#ifndef C2R_PORT
extern int sprintf(char *, const char *, ...);
extern char *strcpy(char *, const char *);
#endif

/* DrawMagicGive 0x760f8, 4416 bytes */
void DrawMagicGive(void)
{
    int x = GetHScreenSizeX() - m_scale * 120;
    int y = GetHScreenSizeY() - m_scale * 120;
    int i;
    int start;
    int selected;
    char optionName[OPTION_TEXT_SIZE];
    char optionValue[OPTION_TEXT_SIZE];

    DrawUIBox24(&I_Default24[10], x + m_scale * 5, y, m_scale * 230, m_scale * 240, 2);
    DrawUIBox24alpha(&I_Default24[10], x + m_scale * 10, y + m_scale * 50, m_scale * 220, m_scale * 95, 125, 0);
    DrawItemSimpleBox(pSelectedItem.items[0], I_SelectedIcon, x + m_scale * 20, y + m_scale * 57, 0);
    for (i = 0; i < MAGIC_SLOTS; i++) {
        WINE_DrawImage24Fastest(&I_MainUI24[108], x + m_scale * 23 + i * SLOT_SIZE * m_scale, y + m_scale * 2, getOffScreen());
        DrawItemIcon(&I_Icon[i], x + m_scale * 33 + i * SLOT_SIZE * m_scale, y + m_scale * 12, 1);
        SetTouchArea(x + m_scale * 26 + i * SLOT_SIZE * m_scale, y + m_scale * 4, I_Default24[52].width + 10, I_Default24[52].height + 10, m_scale * 2, i);
        if (i == GetMenuStateVal(1) - GetMenuStateVal2(1))
            WINESetCursorTarget(x + m_scale * 40 + i * SLOT_SIZE * m_scale, y + m_scale * 20, CURSOR_ARROW);
    }
    if (LoadItemCount > MAGIC_SLOTS) {
        start = GetMenuStateVal2(1);
        DrawHScrollBar(x + m_scale * 24, y + m_scale * 40, m_scale * 200, LoadItemCount * SLOT_SIZE, 200, start * SLOT_SIZE);
    }

    for (i = 0; i < GetMagicGiveCount(pSelectedItem.items[0]); i++) {
        if (pSelectedItem.items[0]->options[i] == 0) {
            DrawUIBox24(&I_Default24[32], x + m_scale * 18 + i * OPTION_SIZE * m_scale, y + m_scale * 100, m_scale * 65, m_scale * 40, 2);
            if (GetMenuStateVal(2) == i && GetMenuStateDepth() > 1) {
                TextDraw_F(ppStr.rows[587], x + m_scale * 50 + i * OPTION_SIZE * m_scale + RelPos.values[0], y + m_scale * 105 + RelPos.values[1], 3, 17, m_scale, 1);
                TextDraw_F(ppStr.rows[588], x + m_scale * 50 + i * OPTION_SIZE * m_scale + RelPos.values[0], y + m_scale * 122 + RelPos.values[1], 3, 17, m_scale, 1);
            } else {
                TextDraw_F(ppStr.rows[589], x + m_scale * 50 + i * OPTION_SIZE * m_scale + RelPos.values[0], y + m_scale * 105 + RelPos.values[1], 1, 17, m_scale, 1);
                TextDraw_F(ppStr.rows[590], x + m_scale * 50 + i * OPTION_SIZE * m_scale + RelPos.values[0], y + m_scale * 122 + RelPos.values[1], 1, 17, m_scale, 1);
            }
        } else {
            DrawUIBox24(&I_Default24[14], x + m_scale * 18 + i * OPTION_SIZE * m_scale, y + m_scale * 100, m_scale * 65, m_scale * 40, 2);
            getItemOptionval(1, TEMPchar.text, pSelectedItem.items[0]->options[i], pSelectedItem.items[0]->values[i], 0);
            strcpy(optionName, TEMPchar.text);
            /* retail formats the value the same way whether or not the option is selected */
            selected = GetMenuStateVal(2);
            if (selected == i && GetMenuStateDepth() > 1) {
                getItemOptionval(3, TEMPchar.text, pSelectedItem.items[0]->options[selected], pSelectedItem.items[0]->values[selected], 0);
                strcpy(optionValue, TEMPchar.text);
            } else {
                getItemOptionval(3, TEMPchar.text, pSelectedItem.items[0]->options[i], pSelectedItem.items[0]->values[i], 0);
                strcpy(optionValue, TEMPchar.text);
            }
            sprintf(TEMPchar.text, "%s %s", optionName, optionValue);
            TextDrawSentence(TEMPchar.text, x + m_scale * 50 + i * OPTION_SIZE * m_scale + RelPos.values[0], y + m_scale * 120 + RelPos.values[1], 130, 22, 3, 17, 2, 255, 255, m_scale, 1);
        }
        SetTouchArea(x + m_scale * 18 + i * OPTION_SIZE * m_scale, y + m_scale * 100, m_scale * 65, m_scale * 40, m_scale * 2, i + 5);
    }

    if (GetMenuStateDepth() == 1) {
        DrawUIBox24(&I_Default24[23], x + m_scale * 20, y + m_scale * 152, m_scale * 200, m_scale * 22, 2);
        if (PrevStateTag == STATE_MAGIC_SHOP) {
            sprintf(TEMPchar.text, "%s%d Gold", ppStr.rows[591], GetMagicGiveGold(pSelectedItem.items[0], 3));
            if (GetMagicGiveGold(pSelectedItem.items[0], 3) > GetGold())
                TextDraw_F(TEMPchar.text, x + m_scale * 120 + RelPos.values[0], y + m_scale * 157 + RelPos.values[1], 7, 17, m_scale, 1);
            else
                TextDraw_F(TEMPchar.text, x + m_scale * 120 + RelPos.values[0], y + m_scale * 157 + RelPos.values[1], 5, 17, m_scale, 1);
        } else {
            sprintf(TEMPchar.text, "%s%d~%d Gold", ppStr.rows[591], GetMagicGiveGold(pSelectedItem.items[0], 0), GetMagicGiveGold(pSelectedItem.items[0], 3));
            TextDraw_F(TEMPchar.text, x + m_scale * 120 + RelPos.values[0], y + m_scale * 157 + RelPos.values[1], 5, 17, m_scale, 1);
        }
        TextDraw_F(ppStr.rows[592], x + m_scale * 120 + RelPos.values[0], y + RelPos.values[1] + m_scale * 180, 1, 17, m_scale, 1);
        DrawUIBox24(&I_MainUI24[129], x + m_scale * 107, y + m_scale * 205, m_scale * 128, m_scale * 20, 2);
        WINE_DrawImage24Fastest(&I_MainUI24[41], x + m_scale * 111, y + m_scale * 209, getOffScreen());
        DrawDigit24(&I_Default24[63], x + m_scale * 230, y + m_scale * 208, GetGold(), m_scale * 9 - 2, 13, 0, 2);
        return;
    }
    if (GetMenuStateDepth() == 2) {
        DrawUIBox24(&I_Default24[23], x + m_scale * 20, y + m_scale * 152, m_scale * 200, m_scale * 22, 2);
        if (PrevStateTag == STATE_MAGIC_SHOP) {
            sprintf(TEMPchar.text, "%s%d Gold", ppStr.rows[591], GetMagicGiveGold(pSelectedItem.items[0], 3));
            if (GetMagicGiveGold(pSelectedItem.items[0], 3) > GetGold())
                TextDraw_F(TEMPchar.text, x + m_scale * 120 + RelPos.values[0], y + m_scale * 157 + RelPos.values[1], 7, 17, m_scale, 1);
            else
                TextDraw_F(TEMPchar.text, x + m_scale * 120 + RelPos.values[0], y + m_scale * 157 + RelPos.values[1], 5, 17, m_scale, 1);
        } else {
            sprintf(TEMPchar.text, "%s%d~%d Gold", ppStr.rows[591], GetMagicGiveGold(pSelectedItem.items[0], 0), GetMagicGiveGold(pSelectedItem.items[0], 3));
            TextDraw_F(TEMPchar.text, x + m_scale * 120 + RelPos.values[0], y + m_scale * 157 + RelPos.values[1], 5, 17, m_scale, 1);
        }
        WINESetCursorTarget(x + m_scale * 50 + GetMenuStateVal(2) * OPTION_SIZE * m_scale, y + m_scale * 132, CURSOR_ARROW);
        TextDraw_F(ppStr.rows[593], x + m_scale * 120 + RelPos.values[0], y + RelPos.values[1] + m_scale * 180, 1, 17, m_scale, 1);
        DrawUIBox24(&I_MainUI24[129], x + m_scale * 107, y + m_scale * 205, m_scale * 128, m_scale * 20, 2);
        WINE_DrawImage24Fastest(&I_MainUI24[41], x + m_scale * 111, y + m_scale * 209, getOffScreen());
        DrawDigit24(&I_Default24[63], x + m_scale * 230, y + m_scale * 208, GetGold(), m_scale * 9 - 2, 13, 0, 2);
        return;
    }
    if (GetMenuStateDepth() == 3) {
        for (i = 0; i < STONE_SLOTS; i++) {
            WINE_DrawImage24Fastest(&I_MainUI24[108], x + m_scale * 41 + i * SLOT_SIZE * m_scale, y + m_scale * 147, getOffScreen());
            DrawItemIcon(&I_SelectedIcon[i + 1], x + m_scale * 51 + i * SLOT_SIZE * m_scale, y + m_scale * 156, 0);
            if (i == GetMenuStateVal(3))
                WINESetCursorTarget(x + m_scale * 60 + i * SLOT_SIZE * m_scale, y + m_scale * 169, CURSOR_ARROW);
            SetTouchArea(x + m_scale * 44 + i * SLOT_SIZE * m_scale, y + m_scale * 149, I_MainUI24[36].width, I_MainUI24[36].height, m_scale * 4, i + 8);
        }
        DrawUIBox24(&I_Default24[23], x + m_scale * 5, y + m_scale * 186, m_scale * 230, m_scale * 33, 2);
        sprintf(TEMPchar.text, "%s %d/1", SelectItem.records[GetMenuStateVal(3)].name,
                GetItemCount(SelectItem.records[GetMenuStateVal(3)].kind, SelectItem.records[GetMenuStateVal(3)].number));
        TextDraw_F(TEMPchar.text, x + m_scale * 120 + RelPos.values[0], y + m_scale * 188 + RelPos.values[1], SelectItem.records[GetMenuStateVal(3)].grade, 17, m_scale, 1);
        sprintf(TEMPchar.text, "%s%d Gold", ppStr.rows[594], GetMagicGiveGold(pSelectedItem.items[0], GetMenuStateVal(3)));
        if (GetMagicGiveGold(pSelectedItem.items[0], GetMenuStateVal(3)) > GetGold())
            TextDraw_F(TEMPchar.text, x + m_scale * 120 + RelPos.values[0], y + m_scale * 204 + RelPos.values[1], 7, 17, m_scale, 1);
        else
            TextDraw_F(TEMPchar.text, x + m_scale * 120 + RelPos.values[0], y + m_scale * 204 + RelPos.values[1], 5, 17, m_scale, 1);
        TextDraw_F(ppStr.rows[595], x + m_scale * 120 + RelPos.values[0], y + RelPos.values[1] + m_scale * 220, 1, 17, m_scale, 1);
        return;
    }
    if (GetMenuStateDepth() == 4) {
        WINE_DrawImage24Fastest(&I_MainUI24[108], x + m_scale * 21, y + m_scale * 152, getOffScreen());
        DrawItemIcon(&I_SelectedIcon[GetMenuStateVal(3) + 1], x + m_scale * 31, y + m_scale * 161, 0);
        DrawUIBox24(&I_Default24[23], x + m_scale * 70, y + m_scale * 152, m_scale * 155, m_scale * 37, 2);
        sprintf(TEMPchar.text, "%s %d/1", SelectItem.records[GetMenuStateVal(3)].name,
                GetItemCount(SelectItem.records[GetMenuStateVal(3)].kind, SelectItem.records[GetMenuStateVal(3)].number));
        TextDraw_F(TEMPchar.text, x + m_scale * 218 + RelPos.values[0], y + m_scale * 157 + RelPos.values[1], SelectItem.records[GetMenuStateVal(3)].grade, 17, m_scale, 2);
        sprintf(TEMPchar.text, "%s%d Gold", ppStr.rows[594], GetMagicGiveGold(pSelectedItem.items[0], GetMenuStateVal(3)));
        TextDraw_F(TEMPchar.text, x + m_scale * 218 + RelPos.values[0], y + m_scale * 172 + RelPos.values[1], 5, 17, m_scale, 2);
        TextDraw_F(ppStr.rows[596], x + m_scale * 70 + RelPos.values[0], y + RelPos.values[1] + m_scale * 202, 1, 17, m_scale, 1);
        TextDraw_F(ppStr.rows[597], x + m_scale * 70 + RelPos.values[0], y + RelPos.values[1] + m_scale * 217, 1, 17, m_scale, 1);
        WINE_DrawImage24Fastest(&I_Default24[33], x + m_scale * 140, y + m_scale * 204, getOffScreen());
        WINE_DrawImage24Fastest(&I_Default24[33], x + m_scale * 190, y + m_scale * 204, getOffScreen());
        SetTouchArea(x + m_scale * 140, y + m_scale * 204, I_Default24[33].width, I_Default24[33].height, m_scale * 5, 8);
        SetTouchArea(x + m_scale * 190, y + m_scale * 204, I_Default24[33].width, I_Default24[33].height, m_scale * 5, 9);
        if (GetMenuStateVal(4) == 0) {
            WINE_DrawImage24Fastest(&I_Default24[34], x + m_scale * 148, y + m_scale * 210, getOffScreen());
            WINE_DrawImage24(&I_Default24[37], x + m_scale * 202, y + m_scale * 210, I_Default24[37].width / 2, I_Default24[37].height, 0, 0, 0, 32, getOffScreen());
        } else {
            WINE_DrawImage24Fastest(&I_Default24[35], x + m_scale * 148, y + m_scale * 210, getOffScreen());
            WINE_DrawImage24(&I_Default24[36], x + m_scale * 202, y + m_scale * 210, I_Default24[36].width / 2, I_Default24[36].height, 0, 0, 0, 32, getOffScreen());
        }
        WINESetCursorTarget(x + m_scale * 157 + GetMenuStateVal(4) * 50 * m_scale, y + m_scale * 215, CURSOR_ARROW);
        return;
    }
    if (GetMenuStateDepth() == 5) {
        if (MenuState.records[5].frame > 10) {
            TextDraw_F(ppStr.rows[598], x + m_scale * 120 + RelPos.values[0], y + RelPos.values[1] + m_scale * 160, 1, 17, m_scale, 1);
            WINE_DrawImage24Fastest(&I_Default24[33], x + m_scale * 100, y + m_scale * 204, getOffScreen());
            WINE_DrawImage24(&I_Default24[36], x + m_scale * 111, y + m_scale * 210, I_Default24[36].width / 2, I_Default24[36].height, I_Default24[36].width / 2, 0, 0, 32, getOffScreen());
            WINESetCursorTarget(x + m_scale * 117, y + m_scale * 215, CURSOR_ARROW);
            SetTouchArea(x + m_scale * 100, y + m_scale * 204, I_Default24[33].width, I_Default24[33].height, m_scale * 5, 8);
        } else {
            /* retail leaves this cursor position unscaled */
            WINESetCursorTarget(x + 157 + GetMenuStateVal(3) * 50, y + 215, 0);
        }
        if (MenuState.records[5].frame < 10) {
            WINE_FillRect(x + m_scale * 18 + GetMenuStateVal(2) * OPTION_SIZE * m_scale, y + m_scale * 100, m_scale * 65, m_scale * 40, 0xffff, MenuState.records[5].frame * 25, getOffScreen());
        } else if (MenuState.records[5].frame == 10) {
            WINE_FillRect(x + m_scale * 18 + GetMenuStateVal(2) * OPTION_SIZE * m_scale, y + m_scale * 100, m_scale * 65, m_scale * 40, 0xffff, 255, getOffScreen());
            UseGold(GetMagicGiveGold(pSelectedItem.items[0], GetMenuStateVal(3)));
            TrashItemKind(SelectItem.records[GetMenuStateVal(3)].kind, SelectItem.records[GetMenuStateVal(3)].number, 1);
            GiveMagic(pSelectedItem.items[0], GetMenuStateVal(2), GetMenuStateVal(3));
            CheckTitleName(8, -1, 1);
            QuestValCheck_ETC(2);
            SaveData(SelectedSaveSlot);
        } else if (MenuState.records[5].frame <= 20) {
            WINE_FillRect(x + m_scale * 18 + GetMenuStateVal(2) * OPTION_SIZE * m_scale, y + m_scale * 100, m_scale * 65, m_scale * 40, 0xffff, (21 - MenuState.records[5].frame) * 25, getOffScreen());
        }
        if (MenuState.records[5].frame <= 20)
            MenuState.records[5].frame++;
    }
}
