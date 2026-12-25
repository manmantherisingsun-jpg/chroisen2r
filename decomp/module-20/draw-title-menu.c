#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/wine-drawing.h"
/* The title file's DrawTitleMenu (0x81434), DrawCharacterSelect (0x83224) and
   DrawOption (0x83758), in retail address order. Retail anchors their initializer tables in one block
   at 0xa42cc: DrawTitleMenu's frames {0, 1, 2, 3, 5} at +0, DrawCharacterSelect's labelX {3, -5, 3, -9}
   at +20 and DrawOption's labels at +36. */

/* ---- DrawTitleMenu ---- */
#include "../include/primitive.h"
#include "../include/geometry.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"
#include "../include/default-images.h"
#include "../include/input-globals.h"
#include "../include/menu.h"
#include "../include/menu-state.h"
#include "../include/text.h"

/* Title screen menu, by GetMenuStateVal(1):
   0..5 the four main buttons, 6..7 the two sub-buttons, 8..9 the save-slot
   list, 10 the save and network slot lists (all on depth 1), 1 the info
   pages and 3 the help pages. */
enum {
    MAIN_BUTTONS = 4,
    SUB_BUTTONS = 2,
    SAVE_SLOTS = 6,
    NET_SLOTS = 4,
    BUTTON_FRAMES = 6,     /* I_MainUI24[63] is a strip of six button frames */
    INFO_PAGES = 2,
    HELP_PAGES = 18,
    SELECTED_COLOR = 20383,
    TEXT_WHITE = 65535,
    TEXT_YELLOW = 65421
};

/* One save preview (GameData, 16 bytes per slot; same layout as setSaveDataindex). */
typedef struct SaveSlot {
    unsigned long long timestamp;   /* 0 = empty slot */
    unsigned char job;
    unsigned char unk_9;
    unsigned short level;
    unsigned unk_c;
} SaveSlot;

extern SaveSlot GameData[SAVE_SLOTS];   /* 0x4c74f8, 96 bytes */
extern SaveSlot NetData[NET_SLOTS];     /* 0x4c7910, 64 bytes */
extern Image24 I_Title[18];             /* 0x4c6200, 288 bytes */
extern Image24 I_Title24[6];            /* 0x4c7618, 96 bytes */
extern Image24 I_TouchUI[51];           /* 0x4c47e4, 816 bytes */
extern Image24 I_MainUI24[139];         /* 0x4c0204, 2224 bytes (image.h leaves it unsized) */
extern Image24 I_Info;                  /* 0x4c7fe0, 16 bytes */
extern Image24 I_Infobg;                /* 0x4c7ff0, 16 bytes */

extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern int GetScreenSizeX(void), GetScreenSizeY(void);
extern int GetMenuStateDepth(void);
extern int GetMenuStateVal(int), GetMenuStateVal2(int);
extern void SetMenuStateVal(int, int);
extern int GetMaxSaveDataSlot(void);
extern int IsSealedSaveDataSlot(int);
extern void getJobName(char *, int, int, int);
extern void AdMobView(int);
extern void FillRectShiftAll(int);
extern void DrawCrackReck(int, int, int, int, int);
extern void DrawDescript(int, int);
extern void DrawVersion(int, int, int);
extern void DrawUIBox24(Image24 *, int, int, int, int, int);
extern void DrawUIBox24WidthAlpha2(Image24 *, int, int, int, int, int, int);
extern void TextDraw_F(const char *, int, int, int, int, int, int);
extern void TextDrawBold(const char *, int, int, int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);





#ifndef C2R_PORT
extern int sprintf(char *, const char *, ...);
extern char *strcpy(char *, const char *);
#endif

/* DrawTitleMenu 0x81434, 7664 bytes */
void DrawTitleMenu(void)
{
    int step = m_scale * 45;
    int rowHeight = m_scale * 35;
    int gap = m_scale * 30;
    int rows = SAVE_SLOTS / 2;   /* slot rows: two columns */
    int frames[5] = {0, 1, 2, 3, 5};
    int rowStep;
    int top;
    int i;
    SaveSlot *slot;

    RelPos.values[0] = 0;
    RelPos.values[1] = 0;
    WINE_DrawImageFaster(&I_Title[0], GetHScreenSizeX() - I_Title[0].width / 2, GetHScreenSizeY() - I_Title[0].height / 2, I_Title[0].width, I_Title[0].height, 0, 0, 0, ClearVal, getOffScreen());
    WINE_DrawImage24Fastest(&I_Title24[5], GetHScreenSizeX() - I_Title24[5].width / 2, GetHScreenSizeY() - I_Title24[5].height / 2, getOffScreen());
    FillRectShiftAll(128);
    if (GetMenuStateDepth() == 0) {
        SetMenuStateVal(0, 1);
    }

    if (GetMenuStateVal(1) == 0 || GetMenuStateDepth() == 1) {
        if (GetMenuStateVal(1) < 6) {
            for (i = 0; i < MAIN_BUTTONS; i++) {
                WINE_DrawImage24(&I_MainUI24[63], GetHScreenSizeX() - I_MainUI24[63].width / 2, GetHScreenSizeY() - m_scale * 70 + i * step, I_MainUI24[63].width, I_MainUI24[63].height / BUTTON_FRAMES, 0, I_MainUI24[63].height * frames[i] / BUTTON_FRAMES, 0, 32, getOffScreen());
                SetTouchArea(GetHScreenSizeX() - I_MainUI24[63].width / 2, GetHScreenSizeY() - m_scale * 70 + i * step, I_MainUI24[63].width, I_MainUI24[63].height / BUTTON_FRAMES, (unsigned char)(m_scale * 9), i);
            }
            if (MenuState.records[1].frame < 5) {
                WINE_DrawImage24alpha(&I_Title24[2], GetHScreenSizeX() - I_Title24[2].width / 2 - m_scale * 5 - MenuState.records[1].frame * 2 * m_scale, GetHScreenSizeY() - m_scale * 70 + step * GetMenuStateVal(1) - 20, I_Title24[2].width, I_Title24[2].height, 0, 0, 0, 32, MenuState.records[1].frame * 30, getOffScreen());
            } else {
                WINE_DrawImage24alpha(&I_Title24[2], GetHScreenSizeX() - I_Title24[2].width / 2 - m_scale * 15, GetHScreenSizeY() - m_scale * 70 + step * GetMenuStateVal(1) - 20, I_Title24[2].width, I_Title24[2].height, 0, 0, 0, 32, 150, getOffScreen());
            }
        } else if (GetMenuStateVal(1) < 8) {
            for (i = 0; i < SUB_BUTTONS; i++) {
                WINE_DrawImage24(&I_Title24[4], GetHScreenSizeX() - I_Title24[4].width / 2, GetHScreenSizeY() - m_scale * 45 + i * 45 * m_scale, I_Title24[4].width, I_Title24[4].height / 2, 0, I_Title24[4].height * i / 2, 0, 32, getOffScreen());
                SetTouchArea(GetHScreenSizeX() - I_MainUI24[63].width / 2, GetHScreenSizeY() - m_scale * 45 + i * 45 * m_scale, I_MainUI24[63].width, I_MainUI24[63].height / BUTTON_FRAMES, (unsigned char)(m_scale * 9), i);
                if (MenuState.records[1].frame < 5) {
                    WINE_DrawImage24alpha(&I_Title24[2], GetHScreenSizeX() - I_Title24[2].width / 2 + m_scale * 5 - MenuState.records[1].frame * 2 * m_scale, GetHScreenSizeY() - m_scale * 45 + (GetMenuStateVal(1) - 6) * 45 * m_scale - 20, I_Title24[2].width, I_Title24[2].height, 0, 0, 0, 32, MenuState.records[1].frame * 25, getOffScreen());
                } else {
                    WINE_DrawImage24alpha(&I_Title24[2], GetHScreenSizeX() - I_Title24[2].width / 2 - m_scale * 5, GetHScreenSizeY() - m_scale * 45 + (GetMenuStateVal(1) - 6) * 45 * m_scale - 20, I_Title24[2].width, I_Title24[2].height, 0, 0, 0, 32, 115, getOffScreen());
                }
            }
        } else if (GetMenuStateVal(1) == 8 || GetMenuStateVal(1) == 9) {
            if ((rowHeight + gap) * rows - gap >= GetScreenSizeY() - m_scale * 20) {
                gap = (GetScreenSizeY() - m_scale * 20 - rowHeight * rows) / 2;
            }
            top = GetHScreenSizeY() - ((rowHeight + gap) * rows - gap) / 2;
            rowStep = rowHeight + gap;
            for (i = 0; i < SAVE_SLOTS; i++) {
                DrawUIBox24WidthAlpha2(&I_Default24[89], GetHScreenSizeX() - m_scale * 94 + i % 2 * 105 * m_scale, top + i / 2 * rowStep, m_scale * 85, 10, 255, 0);
                SetTouchArea(GetHScreenSizeX() - m_scale * 94 + i % 2 * 105 * m_scale, top + i / 2 * rowStep, m_scale * 85, rowHeight, m_scale * 5, i);
                sprintf(TEMPchar.text, "SLOT%d", i + 1);
                if (GetMenuStateVal2(1) == i) {
                    DrawUIBox24(&I_Default24[86], GetHScreenSizeX() - m_scale * 97 + i % 2 * 105 * m_scale, top + i / 2 * rowStep - m_scale * 2, m_scale * 90, m_scale * 44, 0);
                    TextDrawBold(TEMPchar.text, GetHScreenSizeX() - m_scale * 72 + i % 2 * 105 * m_scale, top + i / 2 * rowStep + m_scale * 3, SELECTED_COLOR, m_scale, 1);
                } else {
                    TextDraw_F(TEMPchar.text, GetHScreenSizeX() - m_scale * 72 + i % 2 * 105 * m_scale, top + i / 2 * rowStep + m_scale * 4, 1, 10, m_scale, 1);
                }
                if (i >= GetMaxSaveDataSlot()) {
                    strcpy(TEMPchar.text, "|07[BLOCKED]|");
                } else if (IsSealedSaveDataSlot(i) == 0) {
                    strcpy(TEMPchar.text, "|04[SEALED]|");
                } else if (GameData[i].timestamp != 0) {
                    sprintf(TEMPchar.text, "Lv%d", GameData[i].level);
                    TextDraw_F(TEMPchar.text, GetHScreenSizeX() - m_scale * 29 + i % 2 * 105 * m_scale, top + i / 2 * rowStep + m_scale * 4, 1, 10, m_scale, 1);
                    if (GetMenuStateVal2(1) == i) {
                        getJobName(TEMPchar.text, GameData[i].job, GameData[i].unk_9, 0);
                    } else {
                        getJobName(TEMPchar.text, GameData[i].job, GameData[i].unk_9, 1);
                    }
                } else {
                    strcpy(TEMPchar.text, "[EMPTY]");
                }
                TextDraw_F(TEMPchar.text, GetHScreenSizeX() - m_scale * 51 + i % 2 * 105 * m_scale, top + i / 2 * rowStep + 3 + m_scale * 20, 1, 10, m_scale, 1);
            }
            if (GameData[GetMenuStateVal2(1)].timestamp != 0) {
                DrawCrackReck(GetScreenSizeX() - m_scale * 21, GetHScreenSizeY(), m_scale * 20, m_scale * 20, TouchAreaReaction[2] & 15);
                TextDraw_F(ppStr1.rows[0], GetScreenSizeX() - m_scale * 21, GetHScreenSizeY() - m_scale * 12, 1, 10, m_scale, 1);
                TextDraw_F(ppStr2.rows[0], GetScreenSizeX() - m_scale * 21, GetHScreenSizeY() + m_scale * 2, 1, 10, m_scale, 1);
                SetTouchArea(GetScreenSizeX() - m_scale * 42, GetHScreenSizeY() - m_scale * 20, m_scale * 40, m_scale * 40, 0, 6);
            }
        } else if (GetMenuStateVal(1) == 10) {
            gap = m_scale * 3;
            top = GetHScreenSizeY() - ((rowHeight + gap) * rows - gap) / 2 - m_scale * 53;
            rowStep = rowHeight + gap;
            for (i = 0; i < SAVE_SLOTS; i++) {
                DrawUIBox24(&I_Default24[9], GetHScreenSizeX() - m_scale * 94 + i % 2 * 105 * m_scale, top + i / 2 * rowStep, m_scale * 85, rowHeight, 0);
                SetTouchArea(GetHScreenSizeX() - m_scale * 94 + i % 2 * 105 * m_scale, top + i / 2 * rowStep, m_scale * 85, rowHeight, m_scale * 5, i);
                sprintf(TEMPchar.text, "SLOT%d", i + 1);
                if (GetMenuStateVal2(1) == i) {
                    TextDrawBold(TEMPchar.text, GetHScreenSizeX() - m_scale * 72 + i % 2 * 105 * m_scale, top + i / 2 * rowStep + m_scale * 3, SELECTED_COLOR, m_scale, 1);
                } else {
                    TextDraw_F(TEMPchar.text, GetHScreenSizeX() - m_scale * 72 + i % 2 * 105 * m_scale, top + i / 2 * rowStep + m_scale * 4, 1, 10, m_scale, 1);
                }
                if (i >= GetMaxSaveDataSlot()) {
                    strcpy(TEMPchar.text, "|07[BLOCKED]|");
                } else if (IsSealedSaveDataSlot(i) == 0) {
                    strcpy(TEMPchar.text, "|04[SEALED]|");
                } else if (GameData[i].timestamp != 0) {
                    sprintf(TEMPchar.text, "Lv%d", GameData[i].level);
                    TextDraw_F(TEMPchar.text, GetHScreenSizeX() - m_scale * 29 + i % 2 * 105 * m_scale, top + i / 2 * rowStep + m_scale * 4, 1, 10, m_scale, 1);
                    if (GetMenuStateVal2(1) == i) {
                        getJobName(TEMPchar.text, GameData[i].job, GameData[i].unk_9, 0);
                    } else {
                        getJobName(TEMPchar.text, GameData[i].job, GameData[i].unk_9, 1);
                    }
                } else {
                    strcpy(TEMPchar.text, "[EMPTY]");
                }
                TextDraw_F(TEMPchar.text, GetHScreenSizeX() - m_scale * 51 + i % 2 * 105 * m_scale, top + i / 2 * rowStep + 3 + m_scale * 20, 1, 10, m_scale, 1);
            }
            top = GetHScreenSizeY() - (rowStep * rows - gap) / 2 + m_scale * 95;
            for (i = 0; i < NET_SLOTS; i++) {
                DrawUIBox24(&I_Default24[9], GetHScreenSizeX() - m_scale * 94 + i % 2 * 105 * m_scale, top + i / 2 * rowStep, m_scale * 85, rowHeight, 0);
                SetTouchArea(GetHScreenSizeX() - m_scale * 94 + i % 2 * 105 * m_scale, top + i / 2 * rowStep, m_scale * 85, rowHeight, m_scale * 5, i + SAVE_SLOTS);
                sprintf(TEMPchar.text, "NETSLOT%d", i + 1);
                if (GetMenuStateVal2(1) - SAVE_SLOTS == i) {
                    TextDrawBold(TEMPchar.text, GetHScreenSizeX() - m_scale * 67 + i % 2 * 105 * m_scale, top + i / 2 * rowStep + m_scale * 3, SELECTED_COLOR, m_scale, 1);
                } else {
                    TextDraw_F(TEMPchar.text, GetHScreenSizeX() - m_scale * 67 + i % 2 * 105 * m_scale, top + i / 2 * rowStep + m_scale * 4, 19, 10, m_scale, 1);
                }
                if (NetData[i].timestamp != 0) {
                    sprintf(TEMPchar.text, "Lv%d", NetData[i].level);
                    TextDraw_F(TEMPchar.text, GetHScreenSizeX() - m_scale * 27 + i % 2 * 105 * m_scale, top + i / 2 * rowStep + m_scale * 4, 1, 10, m_scale, 1);
                    if (GetMenuStateVal2(1) - SAVE_SLOTS == i) {
                        getJobName(TEMPchar.text, NetData[i].job, NetData[i].unk_9, 0);
                    } else {
                        getJobName(TEMPchar.text, NetData[i].job, NetData[i].unk_9, 1);
                    }
                } else {
                    strcpy(TEMPchar.text, "[EMPTY]");
                }
                TextDraw_F(TEMPchar.text, GetHScreenSizeX() - m_scale * 51 + i % 2 * 105 * m_scale, top + i / 2 * rowStep + 3 + m_scale * 20, 1, 10, m_scale, 1);
            }
            if (GetMenuStateVal2(1) < SAVE_SLOTS) {
                slot = &GameData[GetMenuStateVal2(1)];
            } else {
                slot = &NetData[GetMenuStateVal2(1) - SAVE_SLOTS];
            }
            if (slot->timestamp != 0) {
                DrawCrackReck(GetScreenSizeX() - m_scale * 21, GetHScreenSizeY(), m_scale * 20, m_scale * 20, TouchAreaReaction[2] & 15);
                TextDraw_F(ppStr1.rows[0], GetScreenSizeX() - m_scale * 21, GetHScreenSizeY() - m_scale * 12, 1, 10, m_scale, 1);
                TextDraw_F(ppStr2.rows[0], GetScreenSizeX() - m_scale * 21, GetHScreenSizeY() + m_scale * 2, 1, 10, m_scale, 1);
                SetTouchArea(GetScreenSizeX() - m_scale * 42, GetHScreenSizeY() - m_scale * 20, m_scale * 40, m_scale * 40, 0, 10);
            }
        }
        AdMobView(1);
        WINE_DrawImage24(&I_TouchUI[50], m_scale * 10, m_scale * 10, I_TouchUI[50].width, I_TouchUI[50].height, 0, 0, 0, 32, getOffScreen());
        SetTouchArea(m_scale * 10, m_scale * 10, I_TouchUI[50].width, I_TouchUI[50].height, 0, 7);
        return;
    }

    if (GetMenuStateVal(1) == 1) {
        if (GetScreenSizeX() > GetScreenSizeY()) {
            WINE_DrawImage24(&I_MainUI24[63], m_scale * 33, m_scale * 15, I_MainUI24[63].width, I_MainUI24[63].height / BUTTON_FRAMES, 0, 1 * I_MainUI24[63].height / BUTTON_FRAMES, 0, 32, getOffScreen());
            WINE_DrawImage24Fastest(&I_Default24[88], m_scale * 20, m_scale * 5, getOffScreen());
        } else {
            WINE_DrawImage24(&I_MainUI24[63], GetHScreenSizeX() - m_scale * 27, m_scale * 15, I_MainUI24[63].width, I_MainUI24[63].height / BUTTON_FRAMES, 0, 1 * I_MainUI24[63].height / BUTTON_FRAMES, 0, 32, getOffScreen());
            WINE_DrawImage24Fastest(&I_Default24[88], GetHScreenSizeX() - m_scale * 40, m_scale * 5, getOffScreen());
        }
        WINE_DrawImage24Fastest(&I_Info, GetHScreenSizeX() - I_Info.width / 2, GetHScreenSizeY() - I_Info.height / 2, getOffScreen());
        sprintf(TEMPchar.text, "%d/%d", GetMenuStateVal(2) + 1, INFO_PAGES);
        TextDraw_F(TEMPchar.text, GetHScreenSizeX(), GetScreenSizeY() - m_scale * 30, 1, 10, m_scale, 1);
    } else if (GetMenuStateVal(1) == 3) {
        if (GetScreenSizeX() > GetScreenSizeY()) {
            WINE_DrawImage24(&I_MainUI24[63], m_scale * 33, m_scale * 15, I_MainUI24[63].width, I_MainUI24[63].height / BUTTON_FRAMES, 0, 3 * I_MainUI24[63].height / BUTTON_FRAMES, 0, 32, getOffScreen());
            WINE_DrawImage24Fastest(&I_Default24[88], m_scale * 20, m_scale * 5, getOffScreen());
            WINE_DrawImage24(&I_Default24[41], GetHScreenSizeX() - m_scale * 26, GetScreenSizeY() - m_scale * 32, I_Default24[41].width / 2, I_Default24[41].height, 0, 0, 0, 32, getOffScreen());
            WINE_DrawImage24(&I_Default24[41], GetHScreenSizeX() + m_scale * 20, GetScreenSizeY() - m_scale * 32, I_Default24[41].width / 2, I_Default24[41].height, I_Default24[41].width / 2, 0, 0, 32, getOffScreen());
        } else {
            WINE_DrawImage24(&I_MainUI24[63], GetHScreenSizeX() - m_scale * 27, m_scale * 15, I_MainUI24[63].width, I_MainUI24[63].height / BUTTON_FRAMES, 0, 3 * I_MainUI24[63].height / BUTTON_FRAMES, 0, 32, getOffScreen());
            WINE_DrawImage24Fastest(&I_Default24[88], GetHScreenSizeX() - m_scale * 40, m_scale * 5, getOffScreen());
        }
        if (GetMenuStateVal(2) == 0) {
            WINE_DrawImage24Fastest(&I_Infobg, GetHScreenSizeX() - I_Infobg.width / 2, GetHScreenSizeY() - I_Infobg.height / 2, getOffScreen());
            WINE_DrawImage24Fastest(&I_Info, GetHScreenSizeX() - I_Info.width / 2, GetHScreenSizeY() - I_Info.height / 2 + 12, getOffScreen());
            TextDrawBold(ppStr1.rows[638], GetHScreenSizeX() + m_scale * 100, GetHScreenSizeY() - m_scale * 52, TEXT_WHITE, 1, 0);
            TextDrawBold(ppStr1.rows[639], GetHScreenSizeX() + m_scale * 100, GetHScreenSizeY() - m_scale * 44, TEXT_WHITE, 1, 0);
            TextDrawBold(ppStr1.rows[640], GetHScreenSizeX() - m_scale * 95, GetHScreenSizeY() + m_scale * 66, TEXT_WHITE, 1, 0);
            TextDrawBold(ppStr1.rows[641], GetHScreenSizeX() + m_scale * 100, GetHScreenSizeY() + m_scale * 41, TEXT_WHITE, 1, 0);
            TextDrawBold(ppStr1.rows[642], GetHScreenSizeX() + m_scale * 100, GetHScreenSizeY() + m_scale * 49, TEXT_WHITE, 1, 0);
        } else if (GetMenuStateVal(2) == 1) {
            WINE_DrawImage24Fastest(&I_Infobg, GetHScreenSizeX() - I_Infobg.width / 2, GetHScreenSizeY() - I_Infobg.height / 2, getOffScreen());
            WINE_DrawImage24Fastest(&I_Info, GetHScreenSizeX() - I_Info.width / 2, GetHScreenSizeY() - I_Info.height / 2 + 12, getOffScreen());
            TextDrawBold(ppStr1.rows[644], GetHScreenSizeX() + m_scale * 103, GetHScreenSizeY() - m_scale * 48, TEXT_WHITE, 1, 0);
            TextDrawBold(ppStr1.rows[645], GetHScreenSizeX() + m_scale * 80, GetHScreenSizeY(), TEXT_YELLOW, 1, 0);
            TextDrawBold(ppStr1.rows[646], GetHScreenSizeX() + m_scale * 103, GetHScreenSizeY() + m_scale * 48, TEXT_WHITE, 1, 0);
            TextDrawBold(ppStr1.rows[647], GetHScreenSizeX() - m_scale * 95, GetHScreenSizeY() + m_scale * 66, TEXT_WHITE, 1, 0);
        } else if (GetMenuStateVal(2) == 2) {
            WINE_DrawImage24Fastest(&I_Infobg, GetHScreenSizeX() - I_Infobg.width / 2, GetHScreenSizeY() - I_Infobg.height / 2, getOffScreen());
        } else if (GetMenuStateVal(2) == 3) {
            WINE_DrawImage24Fastest(&I_Infobg, GetHScreenSizeX() - I_Infobg.width / 2, GetHScreenSizeY() - I_Infobg.height / 2, getOffScreen());
            WINE_DrawImage24Fastest(&I_Info, GetHScreenSizeX() - I_Info.width / 2, GetHScreenSizeY() - I_Info.height / 2, getOffScreen());
            TextDrawBold(ppStr2.rows[638], GetHScreenSizeX() - m_scale * 113, GetHScreenSizeY() - m_scale * 55, TEXT_YELLOW, 1, 2);
            TextDrawBold(ppStr2.rows[639], GetHScreenSizeX() - m_scale * 113, GetHScreenSizeY() - m_scale * 30, TEXT_YELLOW, 1, 2);
            TextDrawBold(ppStr2.rows[640], GetHScreenSizeX() - m_scale * 113, GetHScreenSizeY() + m_scale * 40, TEXT_YELLOW, 1, 2);
            TextDrawBold(ppStr2.rows[641], GetHScreenSizeX() - m_scale * 113, GetHScreenSizeY() + m_scale * 50, TEXT_YELLOW, 1, 2);
            TextDrawBold(ppStr2.rows[642], GetHScreenSizeX() - m_scale * 42, GetHScreenSizeY() - m_scale * 68, TEXT_YELLOW, 1, 0);
            TextDrawBold(ppStr2.rows[643], GetHScreenSizeX() - m_scale * 25, GetHScreenSizeY() - m_scale * 68, TEXT_YELLOW, 1, 0);
            TextDrawBold(ppStr2.rows[644], GetHScreenSizeX() + m_scale * 45, GetHScreenSizeY() - m_scale * 68, TEXT_YELLOW, 1, 0);
            TextDrawBold(ppStr2.rows[645], GetHScreenSizeX() + m_scale * 70, GetHScreenSizeY() - m_scale * 68, TEXT_YELLOW, 1, 0);
            TextDrawBold(ppStr2.rows[646], GetHScreenSizeX() + m_scale * 95, GetHScreenSizeY() - m_scale * 68, TEXT_YELLOW, 1, 0);
            TextDrawBold(ppStr2.rows[647], GetHScreenSizeX() + m_scale * 98, GetHScreenSizeY() - m_scale * 60, TEXT_WHITE, 1, 0);
            TextDrawBold(ppStr2.rows[648], GetHScreenSizeX() + m_scale * 98, GetHScreenSizeY() - m_scale * 55, TEXT_WHITE, 1, 0);
            TextDrawBold(ppStr2.rows[649], GetHScreenSizeX() + m_scale * 100, GetHScreenSizeY() - m_scale * 20, TEXT_YELLOW, 1, 0);
            TextDrawBold(ppStr2.rows[650], GetHScreenSizeX() + m_scale * 65, GetHScreenSizeY() + m_scale * 8, TEXT_YELLOW, 1, 0);
            TextDrawBold(ppStr2.rows[651], GetHScreenSizeX() + m_scale * 65, GetHScreenSizeY() + m_scale * 18, TEXT_WHITE, 1, 0);
            TextDrawBold(ppStr2.rows[652], GetHScreenSizeX() + m_scale * 78, GetHScreenSizeY() + m_scale * 52, TEXT_YELLOW, 1, 0);
        } else if (GetMenuStateVal(2) == 4) {
            WINE_DrawImage24Fastest(&I_Infobg, GetHScreenSizeX() - I_Infobg.width / 2, GetHScreenSizeY() - I_Infobg.height / 2, getOffScreen());
        } else if (GetMenuStateVal(2) == 5) {
            WINE_DrawImage24Fastest(&I_Infobg, GetHScreenSizeX() - I_Infobg.width / 2, GetHScreenSizeY() - I_Infobg.height / 2, getOffScreen());
        } else if (GetMenuStateVal(2) == 6) {
            WINE_DrawImage24Fastest(&I_Infobg, GetHScreenSizeX() - I_Infobg.width / 2, GetHScreenSizeY() - I_Infobg.height / 2, getOffScreen());
        } else if (GetMenuStateVal(2) == 7) {
            WINE_DrawImage24Fastest(&I_Infobg, GetHScreenSizeX() - I_Infobg.width / 2, GetHScreenSizeY() - I_Infobg.height / 2, getOffScreen());
        } else if (GetMenuStateVal(2) == 8) {
            WINE_DrawImage24Fastest(&I_Infobg, GetHScreenSizeX() - I_Infobg.width / 2, GetHScreenSizeY() - I_Infobg.height / 2, getOffScreen());
        } else if (GetMenuStateVal(2) == 9) {
            WINE_DrawImage24Fastest(&I_Infobg, GetHScreenSizeX() - I_Infobg.width / 2, GetHScreenSizeY() - I_Infobg.height / 2, getOffScreen());
        } else if (GetMenuStateVal(2) == 10) {
            WINE_DrawImage24Fastest(&I_Infobg, GetHScreenSizeX() - I_Infobg.width / 2, GetHScreenSizeY() - I_Infobg.height / 2, getOffScreen());
        } else if (GetMenuStateVal(2) == 10) {
            /* retail repeats the page 10 case; it is never reached */
            WINE_DrawImage24Fastest(&I_Infobg, GetHScreenSizeX() - I_Infobg.width / 2, GetHScreenSizeY() - I_Infobg.height / 2, getOffScreen());
        } else if (GetMenuStateVal(2) == 11) {
            WINE_DrawImage24Fastest(&I_Infobg, GetHScreenSizeX() - I_Infobg.width / 2, GetHScreenSizeY() - I_Infobg.height / 2, getOffScreen());
            WINE_DrawImage24Fastest(&I_Info, GetHScreenSizeX() - I_Info.width / 2, GetHScreenSizeY() - I_Info.height / 2 + 6, getOffScreen());
        } else if (GetMenuStateVal(2) == 12) {
            WINE_DrawImage24Fastest(&I_Infobg, GetHScreenSizeX() - I_Infobg.width / 2, GetHScreenSizeY() - I_Infobg.height / 2, getOffScreen());
        } else if (GetMenuStateVal(2) == 13) {
            WINE_DrawImage24Fastest(&I_Infobg, GetHScreenSizeX() - I_Infobg.width / 2, GetHScreenSizeY() - I_Infobg.height / 2, getOffScreen());
        } else if (GetMenuStateVal(2) == 14) {
            WINE_DrawImage24Fastest(&I_Infobg, GetHScreenSizeX() - I_Infobg.width / 2, GetHScreenSizeY() - I_Infobg.height / 2, getOffScreen());
        } else if (GetMenuStateVal(2) == 15) {
            WINE_DrawImage24Fastest(&I_Infobg, GetHScreenSizeX() - I_Infobg.width / 2, GetHScreenSizeY() - I_Infobg.height / 2, getOffScreen());
        } else if (GetMenuStateVal(2) == 16) {
            WINE_DrawImage24Fastest(&I_Infobg, GetHScreenSizeX() - I_Infobg.width / 2, GetHScreenSizeY() - I_Infobg.height / 2, getOffScreen());
            TextDrawBold(ppStr3.rows[638], GetHScreenSizeX() - m_scale * 90, GetHScreenSizeY() - m_scale * 60, TEXT_WHITE, 3, 1);
            TextDrawBold(ppStr3.rows[639], GetHScreenSizeX() + m_scale * 6, GetHScreenSizeY() - m_scale * 60, TEXT_WHITE, 3, 1);
            TextDrawBold(ppStr3.rows[640], GetHScreenSizeX() + m_scale * 98, GetHScreenSizeY() - m_scale * 60, TEXT_WHITE, 3, 1);
            TextDrawBold(ppStr3.rows[641], GetHScreenSizeX() - m_scale * 83, GetHScreenSizeY(), TEXT_WHITE, 3, 1);
            TextDrawBold(ppStr3.rows[642], GetHScreenSizeX() + m_scale * 6, GetHScreenSizeY(), TEXT_WHITE, 3, 1);
            TextDrawBold(ppStr3.rows[644], GetHScreenSizeX() - m_scale * 90, GetHScreenSizeY() - m_scale * 46, TEXT_WHITE, 1, 1);
            TextDrawBold(ppStr3.rows[645], GetHScreenSizeX() + m_scale * 6, GetHScreenSizeY() - m_scale * 46, TEXT_WHITE, 1, 1);
            TextDrawBold(ppStr3.rows[646], GetHScreenSizeX() + m_scale * 98, GetHScreenSizeY() - m_scale * 46, TEXT_WHITE, 1, 1);
            TextDrawBold(ppStr3.rows[647], GetHScreenSizeX() - m_scale * 83, GetHScreenSizeY() + m_scale * 15, TEXT_WHITE, 1, 1);
        } else if (GetMenuStateVal(2) == 17) {
            WINE_DrawImage24Fastest(&I_Infobg, GetHScreenSizeX() - I_Infobg.width / 2, GetHScreenSizeY() - I_Infobg.height / 2, getOffScreen());
            TextDraw_F(ppStr1.rows[705], GetHScreenSizeX() - m_scale * 90, GetHScreenSizeY() - m_scale * 45 - 20, 1, 10, m_scale, 0);
            TextDraw_F(ppStr1.rows[706], GetHScreenSizeX() - m_scale * 90, GetHScreenSizeY() - m_scale * 45 + 26, 1, 10, m_scale, 0);
            TextDraw_F(ppStr1.rows[707], GetHScreenSizeX() - m_scale * 70, GetHScreenSizeY() - m_scale * 45 + 52, 1, 10, m_scale, 0);
            TextDraw_F(ppStr1.rows[708], GetHScreenSizeX() - m_scale * 90, GetHScreenSizeY() - m_scale * 45 + 88, 1, 10, m_scale, 0);
            TextDraw_F(ppStr1.rows[709], GetHScreenSizeX() - m_scale * 70, GetHScreenSizeY() - m_scale * 45 + 114, 1, 10, m_scale, 0);
            TextDraw_F(ppStr1.rows[710], GetHScreenSizeX() - m_scale * 90, GetHScreenSizeY() - m_scale * 45 + 150, 1, 10, m_scale, 0);
            DrawVersion(GetHScreenSizeX() - m_scale * 70, GetHScreenSizeY() - m_scale * 45 + 176, 255);
        }
        DrawDescript(0, 5);
        sprintf(TEMPchar.text, "%d/%d", GetMenuStateVal(2) + 1, HELP_PAGES);
        TextDraw_F(TEMPchar.text, GetHScreenSizeX(), GetScreenSizeY() - m_scale * 30, 1, 10, m_scale, 1);
    }
    AdMobView(1);
}

/* ---- DrawCharacterSelect ---- */
#include "../include/primitive.h"
#include "../include/geometry.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"
#include "../include/map.h"
#include "../include/entity.h"
#include "../include/world-globals.h"

enum {
    CLASS_COUNT = 4,          /* the four class entities standing on the selection map */
    CLASS_SELECT_MAP = 499,
    FACE_DOWN = 2
};

/* Declared here until the shared headers carry the real types (.dynsym sizes in brackets). */
extern int TEMPint[10];                 /* 0x4c7db8 [40]: [0] == 1 picks the linear camera blend */
extern int frame;                       /* 0x4c8360 [4]: global frame counter */
extern unsigned short Blend[10][512];   /* 0x4b4500 [10240] */
extern Image24 I_Title[18];             /* 0x4c6200 [288] */

extern int GetScreenSizeX(void), GetScreenSizeY(void);
extern int GetMenuStateVal(int);
extern void LoadEntity(int, int, unsigned, unsigned);
extern void LoadMap(Map *, int, int, int);
extern void DrawMap(Map *);
extern void FreeEntityData(void);
extern void LoadEntitysImage(void);
extern void FileDebug(int);
extern void FrameGoEntitys(void);
extern int WINE_ROOT(int);
extern void SetTouchArea(int, int, int, int, int, int);




/* DrawCharacterSelect 0x83224, 1332 bytes: class selection scene (map, camera glide, class labels). */
void DrawCharacterSelect(void)
{
    int labelY[CLASS_COUNT] = { 0, 0, 0, 0 };
    int labelX[CLASS_COUNT] = { 3, -5, 3, -9 };
    short cameraX;
    short cameraY;
    int i;

    if (gEntity.entities[1].active == 0 || gEntity.entities[1].kind != 0) {
        LoadEntity(0, 0, 0, 0);
        LoadMap(&cumap, CLASS_SELECT_MAP, 255, 0);
        RelPos.values[0] = cumap.width * 10 - GetScreenSizeX() / 2;
        RelPos.values[1] = cumap.height * 10 - GetScreenSizeY() / 2;
        gEntity.entities[0].xy[0] = 540;
        gEntity.entities[0].xy[1] = 522;
        gEntity.entities[0].facing = FACE_DOWN;
        LoadEntity(1, 0, 0, 3);
        gEntity.entities[1].xy[0] = 759;
        gEntity.entities[1].xy[1] = 365;
        gEntity.entities[1].facing = FACE_DOWN;
        LoadEntity(2, 0, 0, 6);
        gEntity.entities[2].xy[0] = 543;
        gEntity.entities[2].xy[1] = 223;
        gEntity.entities[2].facing = FACE_DOWN;
        LoadEntity(3, 0, 0, 11);
        gEntity.entities[3].xy[0] = 320;
        gEntity.entities[3].xy[1] = 376;
        gEntity.entities[3].facing = FACE_DOWN;
        gEntityCount = CLASS_COUNT;
        FreeEntityData();
        LoadEntitysImage();
        FileDebug(3);
    }

    cameraX = gEntity.entities[GetMenuStateVal(1)].xy[0] - GetScreenSizeX() / 2;
    cameraY = gEntity.entities[GetMenuStateVal(1)].xy[1] - GetScreenSizeY() / 2;
    if (TEMPint[0] == 1) {
        RelPos.values[0] = (cameraX + RelPos.values[0]) / 2;
        RelPos.values[1] = (cameraY + RelPos.values[1]) / 2;
    } else {
        RelPos.values[0] = WINE_ROOT((RelPos.values[0] * RelPos.values[0] + cameraX * cameraX) / 2);
        RelPos.values[1] = WINE_ROOT((RelPos.values[1] * RelPos.values[1] + cameraY * cameraY) / 2);
    }
    if (RelPos.values[0] >= cumap.width * 20 - GetScreenSizeX())
        RelPos.values[0] = (unsigned short)((unsigned short)(cumap.width * 20) - 1 - GetScreenSizeX());
    DrawMap(&cumap);

    for (i = 0; i < CLASS_COUNT; i++) {
        WINE_DrawImage24(&I_Default24[41], gEntity.entities[i].xy[0] - RelPos.values[0] - m_scale * 55 - frame % 5,
                         gEntity.entities[i].xy[1] - RelPos.values[1] - 50 - m_scale * 19,
                         I_Default24[41].width / 2, I_Default24[41].height, 0, 0, 0, 32, getOffScreen());
        WINE_DrawImage24(&I_Default24[41], gEntity.entities[i].xy[0] - RelPos.values[0] + m_scale * 50 + frame % 5,
                         gEntity.entities[i].xy[1] - RelPos.values[1] - 50 - m_scale * 19,
                         I_Default24[41].width / 2, I_Default24[41].height, I_Default24[41].width / 2, 0, 0, 32, getOffScreen());
        WINE_DrawImageEffect(&I_Title[i * 2 + 11], gEntity.entities[i].xy[0] - RelPos.values[0] - m_scale * 23 + labelX[i],
                             gEntity.entities[i].xy[1] - RelPos.values[1] - 54 - m_scale * 19 + labelY[i],
                             I_Title[i * 2 + 11].width, I_Title[i * 2 + 11].height, 0, 0, 0, Blend[4], 32, 0, 0, getOffScreen());
        WINE_DrawImageEffect(&I_Title[i * 2 + 10],
                             gEntity.entities[i].xy[0] - RelPos.values[0] - m_scale * 43 + labelX[i] + 25 - (I_Title[i * 2 + 10].width >> 1),
                             gEntity.entities[i].xy[1] - RelPos.values[1] - 60 - m_scale * 19 + labelY[i] + 30 - (I_Title[i * 2 + 10].height >> 1),
                             I_Title[i * 2 + 10].width, I_Title[i * 2 + 10].height, 0, 0, 0, Blend[4], 32, 0, 0, getOffScreen());
    }

    SetTouchArea(ScreenSize.values[0] / 2 - m_scale * 90, ScreenSize.values[1] / 2 - m_scale * 73, m_scale * 40, m_scale * 40, 0, 0);
    SetTouchArea(ScreenSize.values[0] / 2 + m_scale * 55, ScreenSize.values[1] / 2 - m_scale * 73, m_scale * 40, m_scale * 40, 0, 1);
    FrameGoEntitys();
}

/* ---- DrawOption ---- */
#include "../include/geometry.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"
#include "../include/language.h"
#include "../include/options.h"
#include "../include/text.h"

extern Image24 I_Default24[100];
extern Image24 I_MainUI24[139];
extern Image24 I_Option24[15];

extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern int GetMenuStateVal(int), GetMenuStateVal2(int);
extern int GetLanguageChange(void);
extern void LoadNPCkindChange(void);
extern void LoadText(void);

#ifndef C2R_PORT
extern char *strcpy(char *, const char *);
#endif
extern void SetTouchArea(int, int, int, int, int, int);
extern void TextDraw_F(const char *, int, int, int, int, int, int);
extern void WINESetCursorTarget(int, int, int);




/* Retail divides the label strip height in int: an enum or #define divisor
   is an integer constant, which the C front end shortens to a 16-bit division of the short
   height (an extra sign extension of the quotient). */
static const int LABEL_FRAMES = 12;   /* label rows in I_Option24[2] */

enum {
    NO_LANGUAGE_CHANGE = 9999   /* GetLanguageChange: no language picked this frame */
};


/* DrawOption 0x83758, 3368 bytes: the options screen (menu labels, toggles, volume pips, layout). */
void DrawOption(void)
{
    int labels[10] = {0, 1, 2, 10, 3, 6, 7, 9, 11, 4};
    int rowStep, rowCount, i, row, language;

    if (GetMenuStateVal(0) == 10) {
        rowStep = m_scale * 28;
        rowCount = 9;
    } else {
        rowCount = 8;
        rowStep = m_scale * 32;
    }
    WINE_DrawImage24(&I_MainUI24[63], m_scale * 33, m_scale * 15, I_MainUI24[63].width, I_MainUI24[63].height / 6, 0, 2 * I_MainUI24[63].height / 6, 0, 32, getOffScreen());
    WINE_DrawImage24Fastest(&I_Default24[88], m_scale * 20, m_scale * 5, getOffScreen());

    for (i = 0; i < rowCount; i++) {
        if (i == 4) {
            continue;
        }
        row = i;
        if (i > 4) {
            row = i - 1;
        }
        if (i == GetMenuStateVal(1)) {
            WINESetCursorTarget(GetHScreenSizeX() - m_scale * 55, GetHScreenSizeY() - m_scale * 95 + rowStep * row, 170);
            WINE_DrawImage24(&I_Option24[2], GetHScreenSizeX() - m_scale * 85, GetHScreenSizeY() - m_scale * 100 + rowStep * row, I_Option24[2].width, I_Option24[2].height / LABEL_FRAMES, 0, I_Option24[2].height * labels[i] / LABEL_FRAMES, 0, 32, getOffScreen());
        } else {
            WINE_DrawImage24alpha(&I_Option24[2], GetHScreenSizeX() - m_scale * 85, GetHScreenSizeY() - m_scale * 100 + rowStep * row, I_Option24[2].width, I_Option24[2].height / LABEL_FRAMES, 0, I_Option24[2].height * labels[i] / LABEL_FRAMES, 0, 32, 150, getOffScreen());
        }
    }

    /* Row 0: two switches. */
    WINE_DrawImage24Fastest(&I_Option24[4], GetHScreenSizeX() + m_scale * 7, GetHScreenSizeY() - m_scale * 100, getOffScreen());
    WINE_DrawImage24Fastest(&I_Option24[4], GetHScreenSizeX() + m_scale * 62, GetHScreenSizeY() - m_scale * 100, getOffScreen());
    WINE_DrawImage24(&I_Option24[0], GetHScreenSizeX() + m_scale * 30, GetHScreenSizeY() - m_scale * 98, I_Option24[0].width, I_Option24[0].height / 2, 0, 0, 0, 32, getOffScreen());
    WINE_DrawImage24(&I_Option24[0], GetHScreenSizeX() + m_scale * 84, GetHScreenSizeY() - m_scale * 98, I_Option24[0].width, I_Option24[0].height / 2, 0, I_Option24[0].height / 2, 0, 32, getOffScreen());
    if (GetMenuStateVal(1) == 0) {
        WINESetCursorTarget(GetHScreenSizeX() + m_scale * 12 + GetMenuStateVal2(1) * 55 * m_scale, GetHScreenSizeY() - m_scale * 92, 170);
    }
    if (MyOption.record.musicVolume != 0) {
        WINE_DrawImage24Fastest(&I_Option24[3], GetHScreenSizeX() + m_scale * 7, GetHScreenSizeY() - m_scale * 103, getOffScreen());
    }
    if (MyOption.record.effectVolume != 0) {
        WINE_DrawImage24Fastest(&I_Option24[3], GetHScreenSizeX() + m_scale * 62, GetHScreenSizeY() - m_scale * 103, getOffScreen());
    }
    SetTouchArea(GetHScreenSizeX() + m_scale * 7, GetHScreenSizeY() - m_scale * 100, I_Option24[4].width * 3, I_Option24[4].height, m_scale * 7, 0);
    SetTouchArea(GetHScreenSizeX() + m_scale * 62, GetHScreenSizeY() - m_scale * 100, I_Option24[4].width * 3, I_Option24[4].height, m_scale * 7, 1);

    /* Row 1: six volume pips. */
    for (i = 0; i < 6; i++) {
        if (MyOption.record.gameSpeed > i) {
            WINE_DrawImage24(&I_Option24[1], GetHScreenSizeX() + 18 * i * m_scale, GetHScreenSizeY() - m_scale * 100 + rowStep, I_Option24[1].width / 6, I_Option24[1].height, i * I_Option24[1].width / 6, 0, 0, 32, getOffScreen());
        } else {
            WINE_DrawImage24alpha(&I_Option24[1], GetHScreenSizeX() + 18 * i * m_scale, GetHScreenSizeY() - m_scale * 100 + rowStep, I_Option24[1].width / 6, I_Option24[1].height, i * I_Option24[1].width / 6, 0, 0, 32, 150, getOffScreen());
        }
    }
    SetTouchArea(GetHScreenSizeX(), GetHScreenSizeY() - m_scale * 100 + rowStep, m_scale * 108, I_Option24[1].height, m_scale * 10, 2);

    /* Rows 2 and 3: one check box each. */
    WINE_DrawImage24Fastest(&I_Option24[4], GetHScreenSizeX() + m_scale * 47, GetHScreenSizeY() - m_scale * 100 + rowStep * 2, getOffScreen());
    if (MyOption.record.vibration != 0) {
        WINE_DrawImage24Fastest(&I_Option24[3], GetHScreenSizeX() + m_scale * 47, GetHScreenSizeY() - m_scale * 103 + rowStep * 2, getOffScreen());
    }
    SetTouchArea(GetHScreenSizeX() + m_scale * 47, GetHScreenSizeY() - m_scale * 100 + rowStep * 2, I_Option24[3].width, I_Option24[3].height, m_scale * 9, 3);
    WINE_DrawImage24Fastest(&I_Option24[4], GetHScreenSizeX() + m_scale * 47, GetHScreenSizeY() - m_scale * 100 + rowStep * 3, getOffScreen());
    if (MyOption.record.shakeScale != 0) {
        WINE_DrawImage24Fastest(&I_Option24[3], GetHScreenSizeX() + m_scale * 47, GetHScreenSizeY() - m_scale * 103 + rowStep * 3, getOffScreen());
    }
    SetTouchArea(GetHScreenSizeX() + m_scale * 47, GetHScreenSizeY() - m_scale * 100 + rowStep * 3, I_Option24[3].width, I_Option24[3].height, m_scale * 9, 4);

    /* Row 4: a two-way choice. */
    WINE_DrawImage24Fastest(&I_Option24[4], GetHScreenSizeX() + m_scale * 7, GetHScreenSizeY() - m_scale * 100 + rowStep * 4, getOffScreen());
    WINE_DrawImage24Fastest(&I_Option24[4], GetHScreenSizeX() + m_scale * 62, GetHScreenSizeY() - m_scale * 100 + rowStep * 4, getOffScreen());
    WINE_DrawImage24Fastest(&I_Option24[5], GetHScreenSizeX() + m_scale * 35, GetHScreenSizeY() - m_scale * 100 + rowStep * 4, getOffScreen());
    WINE_DrawImage24Fastest(&I_Option24[6], GetHScreenSizeX() + m_scale * 90, GetHScreenSizeY() - m_scale * 100 + rowStep * 4, getOffScreen());
    WINE_DrawImage24Fastest(&I_Option24[3], GetHScreenSizeX() + m_scale * 7 + (MyOption.record.padMode & 1) * 55 * m_scale, GetHScreenSizeY() - m_scale * 103 + rowStep * 4, getOffScreen());
    if (GetMenuStateVal(1) == 5) {
        WINESetCursorTarget(GetHScreenSizeX() + m_scale * 12 + (MyOption.record.padMode & 1) * 55 * m_scale, GetHScreenSizeY() - m_scale * 92 + rowStep * 4, 170);
    }
    SetTouchArea(GetHScreenSizeX() + m_scale * 7, GetHScreenSizeY() - m_scale * 100 + rowStep * 4, I_Option24[4].width * 3, I_Option24[4].height, m_scale * 7, 6);
    SetTouchArea(GetHScreenSizeX() + m_scale * 62, GetHScreenSizeY() - m_scale * 100 + rowStep * 4, I_Option24[4].width * 3, I_Option24[4].height, m_scale * 7, 7);

    /* Row 5: a three-way choice. */
    WINE_DrawImage24Fastest(&I_Option24[4], GetHScreenSizeX() - m_scale * 3, GetHScreenSizeY() - m_scale * 100 + rowStep * 5, getOffScreen());
    WINE_DrawImage24Fastest(&I_Option24[4], GetHScreenSizeX() + m_scale * 37, GetHScreenSizeY() - m_scale * 100 + rowStep * 5, getOffScreen());
    WINE_DrawImage24Fastest(&I_Option24[4], GetHScreenSizeX() + m_scale * 77, GetHScreenSizeY() - m_scale * 100 + rowStep * 5, getOffScreen());
    WINE_DrawImage24Fastest(&I_Option24[11], GetHScreenSizeX() + m_scale * 10, GetHScreenSizeY() - m_scale * 102 + rowStep * 5, getOffScreen());
    WINE_DrawImage24Fastest(&I_Option24[12], GetHScreenSizeX() + m_scale * 50, GetHScreenSizeY() - m_scale * 102 + rowStep * 5, getOffScreen());
    WINE_DrawImage24Fastest(&I_Option24[13], GetHScreenSizeX() + m_scale * 90, GetHScreenSizeY() - m_scale * 102 + rowStep * 5, getOffScreen());
    WINE_DrawImage24Fastest(&I_Option24[3], GetHScreenSizeX() - m_scale * 3 + MyOption.record.zoomLevel * 40 * m_scale, GetHScreenSizeY() - m_scale * 103 + rowStep * 5, getOffScreen());
    if (GetMenuStateVal(1) == 6) {
        WINESetCursorTarget(GetHScreenSizeX() + m_scale * 2 + MyOption.record.zoomLevel * 40 * m_scale, GetHScreenSizeY() - m_scale * 92 + rowStep * 5, 170);
    }
    SetTouchArea(GetHScreenSizeX() - m_scale * 3, GetHScreenSizeY() - m_scale * 100 + rowStep * 5, I_Option24[4].width * 3, I_Option24[4].height, m_scale * 7, 8);
    SetTouchArea(GetHScreenSizeX() + m_scale * 37, GetHScreenSizeY() - m_scale * 100 + rowStep * 5, I_Option24[4].width * 3, I_Option24[4].height, m_scale * 7, 9);
    SetTouchArea(GetHScreenSizeX() + m_scale * 77, GetHScreenSizeY() - m_scale * 100 + rowStep * 5, I_Option24[4].width * 3, I_Option24[4].height, m_scale * 7, 10);

    /* Row 6: a button. */
    WINE_DrawImage24Fastest(&I_Option24[4], GetHScreenSizeX() + m_scale * 47, GetHScreenSizeY() - m_scale * 100 + rowStep * 6, getOffScreen());
    WINE_DrawImage24Fastest(&I_Option24[7], GetHScreenSizeX() + m_scale * 49, GetHScreenSizeY() - m_scale * 98 + rowStep * 6, getOffScreen());
    SetTouchArea(GetHScreenSizeX() + m_scale * 47, GetHScreenSizeY() - m_scale * 100 + rowStep * 6, I_Option24[3].width, I_Option24[3].height, m_scale * 7, 11);

    /* Row 7 (menu state 10 only): the language button. */
    if (GetMenuStateVal(0) == 10) {
        SetTouchArea(GetHScreenSizeX() + m_scale * 27, GetHScreenSizeY() - m_scale * 100 + rowStep * 7, I_Option24[3].width + 100, I_Option24[3].height, m_scale * 7, 12);
        WINE_DrawImage24Fastest(&I_Option24[4], GetHScreenSizeX() + m_scale * 27, GetHScreenSizeY() - m_scale * 100 + rowStep * 7, getOffScreen());
        WINE_DrawImage24Fastest(&I_Option24[7], GetHScreenSizeX() + m_scale * 29, GetHScreenSizeY() - m_scale * 98 + rowStep * 7, getOffScreen());
        strcpy(TEMPchar.text, ppStr3.rows[0]);
        TextDraw_F(TEMPchar.text, GetHScreenSizeX() + m_scale * 44 + RelPos.values[0], GetHScreenSizeY() + m_scale * 96, 1, 10, m_scale, 0);
        language = GetLanguageChange();
        if (language != NO_LANGUAGE_CHANGE) {
            nLanguage = language;
            LoadNPCkindChange();
            LoadText();
        }
    }
}
