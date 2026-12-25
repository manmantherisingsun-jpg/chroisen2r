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
#include "../include/selected-items.h"
#include "../include/text.h"
#include "../include/frame-buffer.h"

enum {
    STRENTHEN_SLOTS = 5,
    SLOT_SIZE = 40,
    MATERIAL_SLOTS = 4,
    MAX_STRENTHEN = 20,
    CURSOR_ARROW = 170
};

extern int frame;   /* global frame counter (0x4c8360, 4 bytes) */
extern Image24 I_Icon[30];

extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern int GetScreenSizeX(void), GetScreenSizeY(void);
extern int GetMenuStateDepth(void);
extern int GetMenuStateVal(int), GetMenuStateVal2(int);
extern void DrawStrenthening(void);
extern void DrawUIBox24(Image24 *, int, int, int, int, int);
extern void DrawUIBox24alpha(Image24 *, int, int, int, int, int, int);
extern void DrawItemSimpleBox(Item *, Image24 *, int, int, int);
extern void TextDrawBold(const char *, int, int, int, int, int);
extern void TextDraw_F(const char *, int, int, int, int, int, int);
extern void TextDrawSentence(const char *, int, int, int, int, int, int, int, int, int, int, int);



extern void DrawItemIcon(Image24 *, int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);
extern void WINESetCursorTarget(int, int, int);
extern void DrawHScrollBar(int, int, int, int, int, int);
extern int GetStrenthenGold(Item *);
extern int GetGold(void);
extern void DrawDigit24(Image24 *, int, int, int, int, int, int, int);
extern int GetItemCount(int, int);
extern int GetStrenthenStonCount(Item *);
extern int GetProtectBookCount(Item *);
extern void DrawSelectBox(int x, int y, int width, int height, signed char border, unsigned char shade, unsigned char alpha);
#ifndef C2R_PORT
extern int sprintf(char *, const char *, ...);
extern char *strcpy(char *, const char *);
#endif

/* DrawStrenthen 0x74f84, 4468 bytes */
void DrawStrenthen(void)
{
    int x = GetHScreenSizeX() - m_scale * 120;
    int y = GetHScreenSizeY() - m_scale * 120;
    int i;
    int start;

    if (GetMenuStateDepth() == 5) {
        DrawStrenthening();
        return;
    }
    DrawUIBox24(&I_Default24[10], x + m_scale * 5, y, m_scale * 230, m_scale * 240, 2);
    if (GetMenuStateDepth() < 5) {
        DrawItemSimpleBox(pSelectedItem.items[0], I_SelectedIcon, x + m_scale * 20, y + m_scale * 57, 0);
        if (pSelectedItem.items[0] != 0) {
            if (pSelectedItem.items[0]->strengthen >= MAX_STRENTHEN) {
                TextDrawBold(ppStr.rows[565], GetHScreenSizeX() + RelPos.values[0], y + m_scale * 110 + RelPos.values[1], 0xfa80, m_scale, 1);
            } else {
                WINE_DrawImage24Fastest(&I_MainUI24[72], x + m_scale * 122, y + m_scale * 92, getOffScreen());
                DrawUIBox24(&I_Default24[32], x + m_scale * 12, y + m_scale * 99, m_scale * 216, m_scale * 47, 2);
                DrawItemSimpleBox(pSelectedItem.items[0], I_SelectedIcon, x + m_scale * 20, y + m_scale * 105, 1);
            }
        }
    }
    for (i = 0; i < STRENTHEN_SLOTS; i++) {
        WINE_DrawImage24Fastest(&I_MainUI24[108], x + m_scale * 23 + i * SLOT_SIZE * m_scale, y + m_scale * 2, getOffScreen());
        DrawItemIcon(&I_Icon[i], x + m_scale * 33 + i * SLOT_SIZE * m_scale, y + m_scale * 12, 1);
        SetTouchArea(x + m_scale * 26 + i * SLOT_SIZE * m_scale, y + m_scale * 4, I_Default24[52].width + 10, I_Default24[52].height + 10, m_scale * 2, i);
        if (GetMenuStateDepth() == 1 && i == GetMenuStateVal(1) - GetMenuStateVal2(1))
            WINESetCursorTarget(x + m_scale * 43 + i * SLOT_SIZE * m_scale, y + m_scale * 28, CURSOR_ARROW);
    }
    if (LoadItemCount > STRENTHEN_SLOTS) {
        start = GetMenuStateVal2(1);
        DrawHScrollBar(x + m_scale * 24, y + m_scale * 40, m_scale * 200, LoadItemCount * SLOT_SIZE, 200, start * SLOT_SIZE);
    }

    if (GetMenuStateDepth() == 1) {
        sprintf(TEMPchar.text, "%s%d Gold", ppStr.rows[566], GetStrenthenGold(pSelectedItem.items[0]));
        if (GetStrenthenGold(pSelectedItem.items[0]) > GetGold()) {
            TextDraw_F(TEMPchar.text, x + m_scale * 120 + RelPos.values[0], y + m_scale * 150 + RelPos.values[1], 7, 17, m_scale, 1);
            TextDraw_F(ppStr.rows[567], x + m_scale * 120 + RelPos.values[0], y + RelPos.values[1] + m_scale * 180, 1, 17, m_scale, 1);
        } else {
            TextDraw_F(TEMPchar.text, x + m_scale * 120 + RelPos.values[0], y + m_scale * 150 + RelPos.values[1], 7, 17, m_scale, 1);
            TextDraw_F(ppStr.rows[568], x + m_scale * 120 + RelPos.values[0], y + RelPos.values[1] + m_scale * 180, 1, 17, m_scale, 1);
        }
        DrawUIBox24(&I_MainUI24[129], x + m_scale * 107, y + m_scale * 205, m_scale * 128, m_scale * 20, 2);
        WINE_DrawImage24Fastest(&I_MainUI24[41], x + m_scale * 111, y + m_scale * 209, getOffScreen());
        DrawDigit24(&I_Default24[63], x + m_scale * 230, y + m_scale * 208, GetGold(), m_scale * 9 - 2, 13, 0, 2);
        return;
    }
    if (GetMenuStateDepth() == 2) {
        for (i = 0; i < MATERIAL_SLOTS; i++) {
            WINE_DrawImage24Fastest(&I_MainUI24[108], x + m_scale * 41 + i * SLOT_SIZE * m_scale, y + m_scale * 152, getOffScreen());
            DrawItemIcon(&I_SelectedIcon[i + 1], x + m_scale * 51 + i * SLOT_SIZE * m_scale, y + m_scale * 161, 0);
            SetTouchArea(x + m_scale * 44 + i * SLOT_SIZE * m_scale, y + m_scale * 154, I_MainUI24[36].width, I_MainUI24[36].height, m_scale * 3, i + 5);
            if (i == GetMenuStateVal(2))
                WINESetCursorTarget(x + m_scale * 60 + i * SLOT_SIZE * m_scale, y + m_scale * 177, CURSOR_ARROW);
        }
        sprintf(TEMPchar.text, "%s (%d/%d)", SelectItem.records[GetMenuStateVal(2)].name,
                GetItemCount(SelectItem.records[GetMenuStateVal(2)].kind, SelectItem.records[GetMenuStateVal(2)].number),
                GetStrenthenStonCount(pSelectedItem.items[0]));
        TextDraw_F(TEMPchar.text, x + m_scale * 120 + RelPos.values[0], y + m_scale * 195 + RelPos.values[1], SelectItem.records[GetMenuStateVal(2)].grade, 17, m_scale, 1);
        /* blink the warning: frame % 12 in 0..5 */
        if (pSelectedItem.items[0]->strengthen > 11 && frame % 12 / 6 == 0)
            TextDraw_F(ppStr.rows[569], x + m_scale * 120 + RelPos.values[0], y + RelPos.values[1] + m_scale * 208, 7, 17, m_scale, 1);
        TextDraw_F(ppStr.rows[570], x + m_scale * 120 + RelPos.values[0], y + RelPos.values[1] + m_scale * 222, 1, 17, m_scale, 1);
        return;
    }
    if (GetMenuStateDepth() == 3) {
        WINE_DrawImage24Fastest(&I_MainUI24[108], x + m_scale * 21, y + m_scale * 148, getOffScreen());
        DrawItemIcon(&I_SelectedIcon[GetMenuStateVal(2) + 1], x + m_scale * 31, y + m_scale * 157, 0);
        TextDraw_F(pSelectedItem.items[GetMenuStateVal(2) + 1]->name, x + m_scale * 120 + RelPos.values[0], y + m_scale * 190 + RelPos.values[1], pSelectedItem.items[GetMenuStateVal(2) + 1]->grade, 17, m_scale, 1);
        WINE_DrawImage24Fastest(&I_MainUI24[108], x + m_scale * 67, y + m_scale * 148, getOffScreen());
        DrawItemIcon(&I_SelectedIcon[5], x + m_scale * 77, y + m_scale * 157, 0);
        sprintf(TEMPchar.text, "%s (%d/%d)", SelectItem.records[4].name, GetItemCount(SelectItem.records[4].kind, SelectItem.records[4].number), GetProtectBookCount(pSelectedItem.items[0]));
        TextDraw_F(TEMPchar.text, x + m_scale * 120 + RelPos.values[0], y + m_scale * 205 + RelPos.values[1], SelectItem.records[4].grade, 17, m_scale, 1);
        DrawSelectBox(x + m_scale * 113 + GetMenuStateVal(3) * 60 * m_scale, y + m_scale * 152, m_scale * 58, m_scale * 30, 0, 32, 255);
        DrawUIBox24(&I_Default24[8], x + m_scale * 113 + (1 - GetMenuStateVal(3)) * 60 * m_scale, y + m_scale * 152, m_scale * 58, m_scale * 30, 0);
        WINESetCursorTarget(x + m_scale * 145 + GetMenuStateVal(3) * 60 * m_scale, y + m_scale * 176, CURSOR_ARROW);
        TextDraw_F(ppStr.rows[571], x + m_scale * 142 + RelPos.values[0], y + m_scale * 161 + RelPos.values[1], 1, 9, m_scale, 1);
        TextDraw_F(ppStr.rows[572], x + m_scale * 202 + RelPos.values[0], y + m_scale * 161 + RelPos.values[1], 1, 9, m_scale, 1);
        SetTouchArea(x + m_scale * 120, y + m_scale * 152, m_scale * 50, m_scale * 30, m_scale * 3, 5);
        SetTouchArea(x + m_scale * 180, y + m_scale * 152, m_scale * 50, m_scale * 30, m_scale * 3, 6);
        TextDraw_F(ppStr.rows[573], x + m_scale * 120 + RelPos.values[0], y + RelPos.values[1] + m_scale * 220, 1, 17, m_scale, 1);
        return;
    }
    if (GetMenuStateDepth() == 4) {
        WINE_DrawImage24Fastest(&I_MainUI24[108], x + m_scale * 21, y + m_scale * 152, getOffScreen());
        DrawItemIcon(&I_SelectedIcon[GetMenuStateVal(2) + 1], x + m_scale * 31, y + m_scale * 161, 0);
        WINE_DrawImage24Fastest(&I_MainUI24[108], x + m_scale * 71, y + m_scale * 152, getOffScreen());
        DrawItemIcon(&I_SelectedIcon[5], x + m_scale * 81, y + m_scale * 161, 0);
        strcpy(TEMPchar.text, ppStr.rows[574]);
        TextDraw_F(TEMPchar.text, x + m_scale * 230 + RelPos.values[0], y + m_scale * 158 + RelPos.values[1], 6, 17, m_scale, 2);
        sprintf(TEMPchar.text, "%d Gold", GetStrenthenGold(pSelectedItem.items[0]));
        TextDraw_F(TEMPchar.text, x + m_scale * 225 + RelPos.values[0], y + m_scale * 172 + RelPos.values[1], 6, 17, m_scale, 2);
        WINE_DrawImage24Fastest(&I_Default24[33], x + m_scale * 140, y + m_scale * 208, getOffScreen());
        WINE_DrawImage24Fastest(&I_Default24[33], x + m_scale * 190, y + m_scale * 208, getOffScreen());
        if (GetMenuStateVal(4) == 0) {
            WINE_DrawImage24Fastest(&I_Default24[34], x + m_scale * 148, y + m_scale * 214, getOffScreen());
            WINE_DrawImage24(&I_Default24[37], x + m_scale * 202, y + m_scale * 214, I_Default24[37].width / 2, I_Default24[37].height, 0, 0, 0, 32, getOffScreen());
        } else {
            WINE_DrawImage24Fastest(&I_Default24[35], x + m_scale * 148, y + m_scale * 214, getOffScreen());
            WINE_DrawImage24(&I_Default24[36], x + m_scale * 202, y + m_scale * 214, I_Default24[36].width / 2, I_Default24[36].height, 0, 0, 0, 32, getOffScreen());
        }
        SetTouchArea(x + m_scale * 133, y + m_scale * 204, m_scale * 50, m_scale * 30, m_scale * 3, 5);
        SetTouchArea(x + m_scale * 183, y + m_scale * 204, m_scale * 50, m_scale * 30, m_scale * 3, 6);
        WINESetCursorTarget(x + m_scale * 159 + GetMenuStateVal(4) * 50 * m_scale, y + m_scale * 220, CURSOR_ARROW);
        TextDraw_F(ppStr.rows[575], x + m_scale * 70 + RelPos.values[0], y + RelPos.values[1] + m_scale * 203, 1, 17, m_scale, 1);
        TextDraw_F(ppStr.rows[576], x + m_scale * 70 + RelPos.values[0], y + RelPos.values[1] + m_scale * 218, 1, 17, m_scale, 1);
        return;
    }
    if (GetMenuStateDepth() != 6)
        return;

    DrawUIBox24alpha(&I_Default24[10], x + m_scale * 10, y + m_scale * 50, m_scale * 220, m_scale * 95, 120, 0);
    if (pSelectedItem.items[0] != 0)
        DrawItemSimpleBox(pSelectedItem.items[0], I_SelectedIcon, x + m_scale * 20, y + m_scale * 57, 0);
    if (MenuState.records[6].frame < 5) {
        WINE_FillRect(0, 0, GetScreenSizeX(), GetScreenSizeY(), 0xffff, (5 - MenuState.records[6].frame) * 51, getOffScreen());
        DrawItemIcon(I_SelectedIcon, x + m_scale * 20 + m_scale * 9, y + m_scale * 57 + m_scale * 8, 0);
        MenuState.records[6].frame++;
        WINESetCursorTarget(x + m_scale * 157, y + m_scale * 215, 0);
    }
    if (GetMenuStateVal(6) == 2) {
        TextDraw_F(ppStr.rows[577], x + m_scale * 120 + RelPos.values[0], y + RelPos.values[1] + m_scale * 154, 1, 17, m_scale, 1);
        TextDrawSentence(ppStr.rows[578], x + RelPos.values[0] + m_scale * 120, y + RelPos.values[1] + m_scale * 182, 440, 22, 1, 17, 2, 255, 255, m_scale, 1);
    } else if (GetMenuStateVal(6) == 1) {
        TextDraw_F(ppStr.rows[577], x + m_scale * 120 + RelPos.values[0], y + RelPos.values[1] + m_scale * 154, 1, 17, m_scale, 1);
        TextDrawSentence(ppStr.rows[580], x + RelPos.values[0] + m_scale * 120, y + RelPos.values[1] + m_scale * 182, 440, 22, 1, 17, 2, 255, 255, m_scale, 1);
    } else if (GetMenuStateVal(6) == 3) {
        if (GetMenuStateVal(3) == 0) {
            TextDraw_F(ppStr.rows[581], x + m_scale * 120 + RelPos.values[0], y + RelPos.values[1] + m_scale * 154, 1, 17, m_scale, 1);
            TextDrawSentence(ppStr1.rows[581], x + RelPos.values[0] + m_scale * 120, y + RelPos.values[1] + m_scale * 182, 440, 22, 1, 17, 2, 255, 255, m_scale, 1);
        } else {
            TextDraw_F(ppStr.rows[582], x + m_scale * 120 + RelPos.values[0], y + RelPos.values[1] + m_scale * 154, 1, 17, m_scale, 1);
            TextDrawSentence(ppStr.rows[583], x + RelPos.values[0] + m_scale * 120, y + RelPos.values[1] + m_scale * 182, 440, 22, 1, 17, 2, 255, 255, m_scale, 1);
        }
    } else {
        if (GetMenuStateVal(3) == 0) {
            TextDraw_F(ppStr.rows[584], x + m_scale * 120 + RelPos.values[0], y + RelPos.values[1] + m_scale * 154, 1, 17, m_scale, 1);
            TextDrawSentence(ppStr1.rows[584], x + RelPos.values[0] + m_scale * 120, y + RelPos.values[1] + m_scale * 182, 440, 22, 1, 17, 2, 255, 255, m_scale, 1);
        } else {
            TextDraw_F(ppStr.rows[585], x + m_scale * 120 + RelPos.values[0], y + RelPos.values[1] + m_scale * 154, 1, 17, m_scale, 1);
            TextDrawSentence(ppStr.rows[586], x + RelPos.values[0] + m_scale * 120, y + RelPos.values[1] + m_scale * 182, 440, 22, 1, 17, 2, 255, 255, m_scale, 1);
        }
    }
    WINE_DrawImage24Fastest(&I_Default24[33], x + m_scale * 100, y + m_scale * 204, getOffScreen());
    WINE_DrawImage24(&I_Default24[36], x + m_scale * 111, y + m_scale * 210, I_Default24[36].width / 2, I_Default24[36].height, I_Default24[36].width / 2, 0, 0, 32, getOffScreen());
    SetTouchArea(x + m_scale * 93, y + m_scale * 200, m_scale * 50, m_scale * 30, m_scale * 3, 5);
    WINESetCursorTarget(x + m_scale * 117, y + m_scale * 215, CURSOR_ARROW);
}
