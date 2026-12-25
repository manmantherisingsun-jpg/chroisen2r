#ifdef C2R_PORT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#endif

/*
 * obj01 module unit for DrawGraperSet (0x24468, 1736 bytes) and DrawPopup (0x24b30, 9464 bytes),
 * adjacent in retail and compiled together as in their original source file.
 * DrawPopup's final bytes depend on the translation unit, not only on its own
 * source: alone it compiles 63 bytes away.
 */
#include "../include/wine-drawing.h"
/*
 * DrawPopup 0x24b30, 9464 bytes: the message popup.
 *
 * Popups with their own drawing routine are passed on. All other popups
 * format their message into one text buffer (translation rows of ppStr..ppStr3,
 * the selected item, gold amounts), choose the box width and a button type,
 * and share one layout: a 24-bit box sized to the wrapped text, a scroll bar
 * when the text has more lines than fit, the visible lines, the buttons
 * (DrawPopupConfirm) and, for type bit 0x80, a "do not show again" check box.
 */

#include "../include/default-images.h"
#include "../include/dungeon.h"
#include "../include/geometry.h"
#include "../include/graphics-globals.h"
#include "../include/language.h"
#include "../include/network-data.h"
#include "../include/options.h"
#include "../include/player.h"
#include "../include/popup.h"
#include "../include/selected-items.h"
#include "../include/text.h"
#include "../include/menu-globals.h"
#include "../include/frame-buffer.h"
#include "../include/image.h"

#ifndef C2R_PORT
typedef unsigned int size_t;
#endif

enum {
    TEXT_SIZE = 1000,
    LINE_SIZE = 200,
    LINE_HEIGHT = 20,
    TEXT_COLOR = 0xffff,
    TEXT_OUTLINE = 0xf81f,
    POPUP_SCROLLED = 0x10,      /* set here when the text needs the scroll bar */
    POPUP_DONT_SHOW = 0x80      /* "do not show again" check box */
};

/* Signed in retail (ldrsb, sign tests); include/menu-globals.h declares it unsigned. */
extern char PopupStr[32];
extern char *NewSubQuestPopupStr[3];

#ifndef C2R_PORT
extern size_t strlen(const char *);
extern char *strcpy(char *, const char *);
extern int sprintf(char *, const char *, ...);
extern void *memset(void *, int, size_t);
extern int atoi(const char *);
#endif
extern int GetHScreenSizeX(void);
extern int GetHScreenSizeY(void);
extern int GetPopup(void);
extern void DrawBlurAll(void);
extern int IsCountableItem(unsigned kind);
extern unsigned GetCellPrice(int);  /* the definition's type (decomp/module-01/sqr.c, obj01 0x17914) */
extern int GetDungeonGold(int, int);
extern int GetItemCount(int, int);
extern int getItemKindFusoinup(int, int);
extern int getBottomletter(char *);
extern void getJobName(char *, int, int, int);
extern int getLineCount(const char *, int);
extern char *getNextLine(const char *, int, char *);
extern void DrawUIBox24(Image24 *, int, int, int, int, int);
extern void DrawScrollBar(int, int, int, int, int, int);
extern void TextDrawFont(const char *, int, int, int, int, int, int, int);
extern void DrawPopupConfirm(int, int, int);

extern void SetTouchArea(int, int, int, int, int, int);

/* DrawGraperSet */
extern void DrawSmallBase(int, int, int);
extern void DrawUIBox24WidthAlpha2(Image24 *, int, int, int, int, int, int);
extern void DrawUIBox24Width(Image24 *, int, int, int);
extern void TextDraw_F(const char *, int, int, int, int, int, int);
extern void WINESetCursor(int, int, int);

extern void DrawMainQuestPop(void);
extern void DrawSubQuestPop(void);
extern void DrawSubQuestCopletePop(void);
extern void DrawCountSelector(void);
extern void DrawFusion(void);
extern void DrawFusioning(void);
extern void DrawShortCut(void);
extern void DrawGraperSet(void);
extern void DrawUseBag(void);
extern void DrawQuestPrizeItem(void);
extern void DrawQuestPrizeSelectItem(void);
extern void DrawQuestPrizeAllItem(void);
extern void DrawQuestPrizeStatPotint(void);
extern void DrawQuestPrizeSkillPotint(void);
extern void DrawREBIRTH(void);
extern void DrawTitleNameDetail(void);
extern void DrawDungeonInPopup(void);
extern void DrawEnemyTownClear(void);
extern void DrawSMSInput(void);
extern void DrawSMSRequestion(void);
extern void DrawSendItem(void);
extern void DrawSendGold(void);
extern void DrawSelectChangeJob(void);
extern void DrawChroItemBuy(void);
extern void DrawChroItemGet(void);
extern void DrawDungeonRecord(void);
extern void DrawDungeonInfo(void);
extern void DrawBossAlert(void);
extern void DrawMoveDungeon(void);
extern void DrawUpgradeItem(void);
extern void DrawUpgradeItem2(void);
extern void DrawPreFixReset(void);
extern void DrawCellAuctionSetGold(void);
extern void DrawExtreamModeCall1(void);
extern void DrawExtreamModeCall2(void);
extern void DrawExtreamSkillSelect1(void);
extern void DrawExtreamSkillSelect2(void);
extern void DrawAlzzaPopup(void);

/* DrawGraperSet 0x24468, 1736 bytes: the pickup ("graper") options popup, three rows of value pickers
   (Xion.record.graper[0..2]) with left/right arrows and an OK button. */
void DrawGraperSet(void)
{
    int x = GetHScreenSizeX();
    int y = GetHScreenSizeY();
    char first[6][1000];
    char second[8][1000];

    strcpy(first[0], ppStr.text + 284000);
    strcpy(first[1], ppStr1.text + 284000);
    strcpy(first[2], ppStr2.text + 284000);
    strcpy(first[3], ppStr3.text + 284000);
    strcpy(first[4], ppStr.text + 285000);
    strcpy(first[5], ppStr1.text + 285000);
    strcpy(second[0], "|160FF|");
    strcpy(second[1], ppStr1.text + 284000);
    strcpy(second[2], ppStr2.text + 285000);
    strcpy(second[3], ppStr3.text + 285000);
    strcpy(second[4], ppStr1.text + 286000);
    strcpy(second[5], ppStr2.text + 286000);
    strcpy(second[6], ppStr3.text + 286000);
    strcpy(second[7], ppStr1.text + 287000);

    DrawSmallBase(0, 190, 0);
    DrawUIBox24WidthAlpha2(&I_MainUI24[137], x - m_scale * 100, y - m_scale * 90, m_scale * 200, 25, 255, 0);
    TextDraw_F(ppStr.text + 286000, x + RelPos.values[0], y - m_scale * 80 + RelPos.values[1], 9, 1, m_scale, 1);
    TextDraw_F(ppStr.text + 287000, x + RelPos.values[0] - m_scale * 60, y + RelPos.values[1] - m_scale * 42, 1, 10, m_scale, 1);
    TextDraw_F(ppStr.text + 288000, x + RelPos.values[0] - m_scale * 60, y + RelPos.values[1] - m_scale * 12, 1, 10, m_scale, 1);
    TextDraw_F(ppStr.text + 289000, x + RelPos.values[0] - m_scale * 60, y + RelPos.values[1] + m_scale * 18, 1, 10, m_scale, 1);
    TextDraw_F(first[Xion.record.graper[0]], x + RelPos.values[0] + m_scale * 41, y + RelPos.values[1] - m_scale * 42, 1, 10, m_scale, 1);
    TextDraw_F(second[Xion.record.graper[1]], x + RelPos.values[0] + m_scale * 41, y + RelPos.values[1] - m_scale * 12, 1, 10, m_scale, 1);
    TextDraw_F(second[Xion.record.graper[2]], x + RelPos.values[0] + m_scale * 41, y + RelPos.values[1] + m_scale * 18, 1, 10, m_scale, 1);

    WINE_DrawImage24(&I_Default24[41], x - m_scale * 6, y - m_scale * 44, I_Default24[41].width / 2, I_Default24[41].height, 0, 0, 0, 32, getOffScreen());
    WINE_DrawImage24(&I_Default24[41], x + m_scale * 80, y - m_scale * 44, I_Default24[41].width / 2, I_Default24[41].height, I_Default24[41].width / 2, 0, 0, 32, getOffScreen());
    WINE_DrawImage24(&I_Default24[41], x - m_scale * 6, y - m_scale * 14, I_Default24[41].width / 2, I_Default24[41].height, 0, 0, 0, 32, getOffScreen());
    WINE_DrawImage24(&I_Default24[41], x + m_scale * 80, y - m_scale * 14, I_Default24[41].width / 2, I_Default24[41].height, I_Default24[41].width / 2, 0, 0, 32, getOffScreen());
    WINE_DrawImage24(&I_Default24[41], x - m_scale * 6, y + m_scale * 16, I_Default24[41].width / 2, I_Default24[41].height, 0, 0, 0, 32, getOffScreen());
    WINE_DrawImage24(&I_Default24[41], x + m_scale * 80, y + m_scale * 16, I_Default24[41].width / 2, I_Default24[41].height, I_Default24[41].width / 2, 0, 0, 32, getOffScreen());
    SetTouchArea(x - m_scale * 16, y - m_scale * 44, m_scale * 30, m_scale * 16, 10, 0);
    SetTouchArea(x + m_scale * 70, y - m_scale * 44, m_scale * 30, m_scale * 16, 10, 1);
    SetTouchArea(x - m_scale * 16, y - m_scale * 14, m_scale * 30, m_scale * 16, 10, 2);
    SetTouchArea(x + m_scale * 70, y - m_scale * 14, m_scale * 30, m_scale * 16, 10, 3);
    SetTouchArea(x - m_scale * 16, y + m_scale * 16, m_scale * 30, m_scale * 16, 10, 4);
    SetTouchArea(x + m_scale * 70, y + m_scale * 16, m_scale * 30, m_scale * 16, 10, 5);
    SetTouchArea(x - m_scale * 36, y + m_scale * 50, m_scale * 72, m_scale * 30, 0, 6);
    if (PopupState.values[0] != 3)
        WINESetCursor(x + m_scale * 40, y - m_scale * 35 + m_scale * 30 * PopupState.values[0], 170);
    else
        WINESetCursor(x, y + m_scale * 67, 170);
    DrawUIBox24Width(&I_Default24[33], x - m_scale * 30, y + m_scale * 55, m_scale * 60);
    WINE_DrawImage24(&I_Default24[37], x - m_scale * 9, y + m_scale * 61, I_Default24[37].width / 2, I_Default24[37].height, I_Default24[37].width / 2, 0, 0, 32, getOffScreen());
}

void DrawPopup(void)
{
    char line[LINE_SIZE];
    char text[TEXT_SIZE];
    unsigned char type = 1;
    int width = 240;
    int i;
    char *next;
    unsigned char maxLines;
    unsigned char areaHeight;
    int textX;
    unsigned height;
    int boxWidth;
    int textWidth;
    unsigned char lines;
    int boxHeight;
    unsigned char visible;
    int gold;

    DrawBlurAll();
    switch (GetPopup()) {
    case 120:
        DrawMainQuestPop();
        return;
    case 121:
        DrawSubQuestPop();
        return;
    case 122:
        DrawSubQuestCopletePop();
        return;
    case 130:
    case 131:
    case 132:
        DrawCountSelector();
        return;
    case 124:
        DrawFusion();
        return;
    case 125:
        DrawFusioning();
        return;
    case 123:
        DrawShortCut();
        return;
    case 134:
        DrawGraperSet();
        return;
    case 155:
        DrawUseBag();
        return;
    case 159:
        DrawQuestPrizeItem();
        return;
    case 160:
    case 161:
        DrawQuestPrizeSelectItem();
        return;
    case 162:
    case 163:
        DrawQuestPrizeAllItem();
        return;
    case 164:
        DrawQuestPrizeStatPotint();
        return;
    case 165:
        DrawQuestPrizeSkillPotint();
        return;
    case 168:
        DrawREBIRTH();
        return;
    case 180:
        DrawTitleNameDetail();
        return;
    case 201:
        DrawDungeonInPopup();
        return;
    case 210:
        DrawEnemyTownClear();
        return;
    case 170:
        DrawSMSInput();
        return;
    case 171:
        DrawSMSRequestion();
        return;
    case 172:
        DrawSendItem();
        return;
    case 173:
        DrawSendGold();
        return;
    case 166:
    case 169:
        DrawSelectChangeJob();
        return;
    case 220:
        DrawChroItemBuy();
        return;
    case 221:
        DrawChroItemGet();
        return;
    case 222:
        return;
    case 203:
        DrawDungeonRecord();
        return;
    case 204:
        DrawDungeonInfo();
        return;
    case 140:
        DrawBossAlert();
        return;
    case 141:
        DrawMoveDungeon();
        return;
    case 142:
        DrawUpgradeItem();
        return;
    case 143:
        DrawUpgradeItem2();
        return;
    case 144:
        DrawPreFixReset();
        return;
    case 145:
        DrawCellAuctionSetGold();
        return;
    case 230:
        DrawExtreamModeCall1();
        return;
    case 231:
        DrawExtreamModeCall2();
        return;
    case 232:
        DrawExtreamSkillSelect1();
        return;
    case 233:
        DrawExtreamSkillSelect2();
        return;
    case 241:
        DrawAlzzaPopup();
        return;
    }

    switch (GetPopup()) {
    case 1:
        type = 2;
        strcpy(text, ppStr.rows[0]);
        break;
    case 2:
        type = 2;
        strcpy(text, ppStr.rows[1]);
        break;
    case 3:
        strcpy(text, ppStr.rows[2]);
        break;
    case 4:
        type = 2;
        strcpy(text, ppStr.rows[3]);
        break;
    case 5:
        strcpy(text, ppStr.rows[4]);
        break;
    case 6:
        if (IsCountableItem(pSelectedItem.items[0]->kind) == 1) {
            if (nLanguage == 0)
                sprintf(text, "%d %s:|06%d Gold|\\n%s", PopupState.values[1], pSelectedItem.items[0]->name,
                        pSelectedItem.items[0]->signedPrice * PopupState.values[1], ppStr.rows[5]);
            else
                sprintf(text, "%sx%d:|06%d Gold|\\n%s", pSelectedItem.items[0]->name, PopupState.values[1],
                        pSelectedItem.items[0]->signedPrice * PopupState.values[1], ppStr.rows[5]);
        } else {
            sprintf(text, "%s:|06%d Gold|\\n%s", pSelectedItem.items[0]->name, pSelectedItem.items[0]->signedPrice,
                    ppStr.rows[6]);
        }
        type = 2;
        break;
    case 7:
        if (nLanguage == 0)
            sprintf(text, "%s |06Gold|", ppStr.rows[7]);
        else
            sprintf(text, "|06Gold|%s", ppStr.rows[7]);
        break;
    case 8:
        strcpy(text, ppStr.rows[8]);
        break;
    case 9:
        if (IsCountableItem(pSelectedItem.items[0]->kind) == 1) {
            if (nLanguage == 0)
                sprintf(text, "%s %s %d", ppStr.rows[9], pSelectedItem.items[0]->name, PopupState.values[1]);
            else
                sprintf(text, "%s %d %s", pSelectedItem.items[0]->name, PopupState.values[1], ppStr.rows[9]);
        } else if (nLanguage == 0) {
            sprintf(text, "%s %s", ppStr.rows[10], pSelectedItem.items[0]->name);
        } else {
            sprintf(text, "%s %s", pSelectedItem.items[0]->name, ppStr.rows[10]);
        }
        break;
    case 10:
        strcpy(text, ppStr.rows[11]);
        break;
    case 11:
#ifdef C2R_PORT
        {
            extern int port_game_sell_text(char *,int);
            if (port_game_sell_text(text,sizeof text)) { type = 2; break; }
        }
#endif
        if (IsCountableItem(pSelectedItem.items[0]->kind) == 1) {
            if (nLanguage == 0)
                sprintf(text, "%d %s:|06%d Gold|\\n%s", PopupState.values[1], pSelectedItem.items[0]->name,
                        GetCellPrice(pSelectedItem.items[0]->signedPrice) * PopupState.values[1], ppStr.rows[12]);
            else
                sprintf(text, "%s %d%s:|06%d Gold|\\n%s", pSelectedItem.items[0]->name, PopupState.values[1], ppStr1.rows[12],
                        GetCellPrice(pSelectedItem.items[0]->signedPrice) * PopupState.values[1], ppStr.rows[12]);
        } else {
            sprintf(text, "%s:|06%d Gold|\\n%s", pSelectedItem.items[0]->name,
                    GetCellPrice(pSelectedItem.items[0]->signedPrice), ppStr.rows[13]);
        }
        type = 2;
        break;
    case 12:
        if (IsCountableItem(pSelectedItem.items[0]->kind) == 1) {
            if (nLanguage == 0)
                sprintf(text, "%s %d %s", ppStr.rows[14], PopupState.values[1], pSelectedItem.items[0]->name);
            else
                sprintf(text, "%s %d %s", pSelectedItem.items[0]->name, PopupState.values[1], ppStr.rows[14]);
        } else if (nLanguage == 0) {
            sprintf(text, "%s %s", ppStr.rows[15], pSelectedItem.items[0]->name);
        } else {
            sprintf(text, "%s %s", pSelectedItem.items[0]->name, ppStr.rows[15]);
        }
        break;
    case 13:
        strcpy(text, ppStr.rows[16]);
        break;
    case 14:
        strcpy(text, ppStr.rows[17]);
        break;
    case 15:
        strcpy(text, ppStr.rows[18]);
        break;
    case 16:
        strcpy(text, ppStr.rows[19]);
        break;
    case 17:
        type = 2;
        strcpy(text, ppStr.rows[21]);
        break;
    case 18:
        type = 2;
        strcpy(text, ppStr.rows[24]);
        width = 220;
        break;
    case 19:
        strcpy(text, ppStr.rows[25]);
        break;
    case 21:
        strcpy(text, ppStr.rows[26]);
        break;
    case 22:
        strcpy(text, ppStr.rows[27]);
        break;
    case 23:
        strcpy(text, ppStr.rows[28]);
        break;
    case 24:
        strcpy(text, ppStr.rows[29]);
        break;
    case 25:
        strcpy(text, ppStr.rows[30]);
        break;
    case 26:
        strcpy(text, ppStr.rows[31]);
        break;
    case 27:
        strcpy(text, ppStr.rows[32]);
        break;
    case 28:
        strcpy(text, ppStr.rows[33]);
        break;
    case 29:
        strcpy(text, ppStr.rows[34]);
        break;
    case 30:
        if (nLanguage == 0)
            sprintf(text, "%s %d%s %d%s", ppStr.rows[35], PopupState.values[0], ppStr1.rows[35], PopupState.values[1],
                    ppStr2.rows[35]);
        else
            sprintf(text, "%d%s %d%s", PopupState.values[0], ppStr.rows[35], PopupState.values[1], ppStr1.rows[35]);
        break;
    case 31:
        strcpy(text, ppStr.rows[36]);
        type = 2;
        break;
    case 32:
        strcpy(text, ppStr.rows[37]);
        break;
    case 33:
        strcpy(text, ppStr.rows[38]);
        break;
    case 34:
        strcpy(text, ppStr.rows[39]);
        break;
    case 35:
        strcpy(text, ppStr.rows[40]);
        width = 210;
        break;
    case 36:
        type = 2;
        strcpy(text, ppStr.rows[41]);
        break;
    case 37:
        strcpy(text, ppStr.rows[42]);
        break;
    case 38:
        strcpy(text, ppStr.rows[43]);
        break;
    case 39:
        strcpy(text, ppStr.rows[44]);
        break;
    case 40:
        strcpy(text, ppStr.rows[45]);
        break;
    case 41:
        sprintf(text, "%s |03%d|%s", ppStr.rows[46], GetDungeonGold(0, MyDungeon.index), ppStr1.rows[46]);
        type = 2;
        width = 215;
        break;
    case 42:
        strcpy(text, ppStr.rows[47]);
        break;
    case 43:
        if (nLanguage == 0)
            sprintf(text, "%s:|06%d %s", pSelectedItem.items[0]->name,
                    pSelectedItem.items[0]->signedPrice > 8999 ? pSelectedItem.items[0]->signedPrice / 9000 : 1, ppStr.rows[48]);
        else
            sprintf(text, "%s:|06%s%d%s", pSelectedItem.items[0]->name, ppStr.rows[48],
                    pSelectedItem.items[0]->signedPrice > 8999 ? pSelectedItem.items[0]->signedPrice / 9000 : 1, ppStr1.rows[48]);
        type = 2;
        break;
    case 44:
        strcpy(text, ppStr.rows[49]);
        break;
    case 45:
        strcpy(text, ppStr.rows[50]);
        break;
    case 46:
        sprintf(text, "%s|03ERROR CODE:%d|", ppStr3.rows[709], PopupState.values[1]);
        break;
    case 47:
        strcpy(text, ppStr3.rows[708]);
        width = 130;
        break;
    case 48:
        type = 2;
        strcpy(text, ppStr.rows[53]);
        break;
    case 49:
        type = 18;
        strcpy(text, ppStr.rows[55]);
        width = 220;
        break;
    case 50:
        strcpy(text, ppStr.rows[56]);
        break;
    case 51:
        sprintf(text, "%s%d|", ppStr.rows[57], PopupState.values[1]);
        break;
    case 52:
        sprintf(text, "%s%d|", ppStr.rows[58], PopupState.values[1]);
        break;
    case 53:
        if (PopupState.values[0] == 0)
            strcpy(text, ppStr.rows[59]);
        else
            strcpy(text, ppStr.rows[60]);
        break;
    case 54:
        if (nLanguage == 0)
            sprintf(text, "%s %s%s", ppStr.rows[61], gNetData.unk_d6, ppStr1.rows[61]);
        else
            sprintf(text, "%s %s", gNetData.unk_d6, ppStr.rows[61]);
        break;
    case 56:
        strcpy(text, ppStr.rows[62]);
        break;
    case 57:
        strcpy(text, ppStr.rows[63]);
        break;
    case 59:
        strcpy(text, ppStr.rows[64]);
        break;
    case 60:
        strcpy(text, ppStr.rows[65]);
        break;
    case 61:
        strcpy(text, ppStr.rows[66]);
        break;
    case 62:
        if (IsCountableItem(pSelectedItem.items[0]->kind) == 1) {
            if (nLanguage == 0)
                sprintf(text, "%s %d %s%s", ppStr.rows[67], PopupState.values[1], pSelectedItem.items[0]->name, ppStr1.rows[67]);
            else
                sprintf(text, "%s %d%s", pSelectedItem.items[0]->name, PopupState.values[1], ppStr.rows[67]);
        } else {
            sprintf(text, "[%s]%s", pSelectedItem.items[0]->name, ppStr.rows[68]);
        }
        type = 2;
        break;
    case 63:
        strcpy(text, ppStr.rows[69]);
        break;
    case 64:
        strcpy(text, ppStr.rows[70]);
        break;
    case 65:
        type = 2;
        strcpy(text, ppStr.rows[71]);
        break;
    case 66:
        strcpy(text, ppStr.rows[72]);
        break;
    case 67:
        strcpy(text, ppStr.rows[73]);
        break;
    case 68:
        getJobName(TEMPchar.text, Xion.record.job, Xion.record.jobAdvancement, 0);
        sprintf(text, "%s|03%s|", ppStr.rows[74], TEMPchar.text);
        break;
    case 69:
        sprintf(text, "%s |03%d|Gold%s", ppStr.rows[75], GetDungeonGold(1, MyDungeon.index), ppStr1.rows[75]);
        type = 2;
        width = 215;
        break;
    case 70:
        sprintf(text, "%s |03%d|Gold%s", ppStr.rows[76], GetDungeonGold(2, MyDungeon.index), ppStr1.rows[76]);
        type = 2;
        width = 215;
        break;
    case 71:
        if (PopupState.values[1] == 1)
            strcpy(text, ppStr.rows[77]);
        else if (PopupState.values[1] == 3)
            strcpy(text, ppStr.rows[78]);
        break;
    case 72:
        strcpy(text, ppStr.rows[79]);
        break;
    case 73:
        strcpy(text, ppStr.rows[80]);
        break;
    case 74:
        strcpy(text, ppStr.rows[81]);
        break;
    case 75:
        if (getBottomletter(pSelectedItem.items[0]->name) == 0) {
            if (nLanguage == 0)
                sprintf(text, "%s |02%s|%s", ppStr.rows[82], pSelectedItem.items[0]->name, ppStr1.rows[82]);
            else
                sprintf(text, "|02%s|%s", pSelectedItem.items[0]->name, ppStr.rows[82]);
        } else if (nLanguage == 0) {
            sprintf(text, "%s |02%s|%s", ppStr.rows[83], pSelectedItem.items[0]->name, ppStr1.rows[83]);
        } else {
            sprintf(text, "|02%s|%s", pSelectedItem.items[0]->name, ppStr.rows[83]);
        }
        type = 2;
        break;
    case 76:
        type = 2;
        strcpy(text, ppStr.rows[84]);
        width = 205;
        break;
    case 77:
        type = 2;
        strcpy(text, ppStr.rows[85]);
        break;
    case 78:
        type = 2;
        strcpy(text, ppStr.rows[86]);
        break;
    case 79:
        strcpy(text, ppStr.rows[88]);
        type = 2;
        break;
    case 80:
        strcpy(text, ppStr.rows[91]);
        break;
    case 81:
        type = 2;
        strcpy(text, ppStr.rows[92]);
        break;
    case 82:
        strcpy(text, ppStr.rows[93]);
        break;
    case 83:
        if (getBottomletter(pSelectedItem.items[0]->name) == 0) {
            if (nLanguage == 0) {
                gold = atoi((char *)gNetData.unk_d6);
                sprintf(text, "%s %s %s%s %s%d %s", ppStr.rows[94], pSelectedItem.items[0]->name, ppStr1.rows[94],
                        gNetData.unk_d6, ppStr2.rows[94], gold / 100, ppStr3.rows[94]);
            } else {
                gold = atoi((char *)gNetData.unk_d6);
                sprintf(text, "%s%s%s %s%d %s", pSelectedItem.items[0]->name, ppStr.rows[94], gNetData.unk_d6,
                        ppStr1.rows[94], gold / 100, ppStr2.rows[94]);
            }
        } else if (nLanguage == 0) {
            gold = atoi((char *)gNetData.unk_d6);
            sprintf(text, "%s %s %s%s %s%d %s", ppStr.rows[95], pSelectedItem.items[0]->name, ppStr1.rows[95],
                    gNetData.unk_d6, ppStr2.rows[95], gold / 100, ppStr3.rows[95]);
        } else {
            gold = atoi((char *)gNetData.unk_d6);
            sprintf(text, "%s%s%s %s%d %s", pSelectedItem.items[0]->name, ppStr.rows[95], gNetData.unk_d6,
                    ppStr1.rows[95], gold / 100, ppStr2.rows[95]);
        }
        type = 2;
        break;
    case 84:
        strcpy(text, ppStr.rows[96]);
        break;
    case 85:
        strcpy(text, ppStr.rows[97]);
        break;
    case 86:
        type = 2;
        strcpy(text, ppStr.rows[98]);
        break;
    case 87:
        strcpy(text, ppStr.rows[99]);
        break;
    case 88:
        type = 2;
        strcpy(text, ppStr.rows[100]);
        break;
    case 89:
        type = 2;
        strcpy(text, ppStr.rows[101]);
        break;
    case 90:
        type = 2;
        strcpy(text, ppStr.rows[102]);
        break;
    case 91:
        strcpy(text, ppStr.rows[103]);
        break;
    case 92:
        strcpy(text, ppStr.rows[104]);
        break;
    case 93:
        type = 2;
        strcpy(text, ppStr.rows[105]);
        break;
    case 94:
        strcpy(text, ppStr.rows[106]);
        break;
    case 95:
        switch (PopupState.values[0]) {
        case 0:
            strcpy(text, ppStr.rows[107]);
            break;
        case 1:
            strcpy(text, ppStr.rows[108]);
            break;
        case 2:
            strcpy(text, ppStr.rows[109]);
            break;
        case 3:
            strcpy(text, ppStr.rows[110]);
            break;
        case 4:
            strcpy(text, ppStr.rows[111]);
            break;
        case 5:
            strcpy(text, ppStr.rows[112]);
            break;
        case 6:
            /* Retail prints a literal 0 here. */
            sprintf(text, "%s%d %s", ppStr.rows[113], 0, ppStr1.rows[113]);
            break;
        case 7:
            strcpy(text, ppStr.rows[114]);
            break;
        case 8:
            strcpy(text, ppStr.rows[115]);
            break;
        case 9:
            strcpy(text, ppStr.rows[116]);
            break;
        case 10:
            strcpy(text, ppStr.rows[117]);
            break;
        case 11:
            strcpy(text, ppStr.rows[118]);
            break;
        case 13:
            strcpy(text, ppStr.rows[119]);
            break;
        case 15:
            strcpy(text, ppStr.rows[120]);
            break;
        case 16:
            strcpy(text, ppStr.rows[121]);
            break;
        case 17:
            strcpy(text, ppStr.rows[122]);
            break;
        case 18:
            strcpy(text, ppStr.rows[123]);
            break;
        case 19:
            strcpy(text, ppStr.rows[124]);
            break;
        case 20:
            strcpy(text, ppStr.rows[125]);
            break;
        case 21:
            strcpy(text, ppStr.rows[126]);
            break;
        case 22:
            strcpy(text, ppStr.rows[127]);
            break;
        case 23:
            strcpy(text, ppStr.rows[129]);
            break;
        case 24:
            strcpy(text, ppStr.rows[130]);
            break;
        case 25:
            strcpy(text, ppStr.rows[131]);
            break;
        case 26:
            strcpy(text, ppStr.rows[132]);
            break;
        case 27:
            strcpy(text, ppStr.rows[133]);
            break;
        case 28:
            strcpy(text, ppStr.rows[134]);
            break;
        case 29:
            strcpy(text, ppStr.rows[135]);
            break;
        case 30:
            strcpy(text, ppStr.rows[136]);
            break;
        case 31:
            strcpy(text, ppStr.rows[137]);
            break;
        case 32:
            strcpy(text, ppStr.rows[138]);
            break;
        case 33:
            strcpy(text, ppStr.rows[139]);
            break;
        case 34:
            strcpy(text, ppStr.rows[140]);
            break;
        case 35:
            strcpy(text, ppStr.rows[141]);
            break;
        case 36:
            strcpy(text, ppStr.rows[142]);
            break;
        case 37:
            strcpy(text, ppStr.rows[143]);
            break;
        case 38:
            strcpy(text, ppStr.rows[144]);
            break;
        case 39:
            strcpy(text, ppStr.rows[145]);
            break;
        case 40:
            strcpy(text, ppStr.rows[146]);
            break;
        case 41:
            strcpy(text, ppStr.rows[147]);
            break;
        case 42:
            strcpy(text, ppStr.rows[148]);
            break;
        case 43:
            strcpy(text, ppStr.rows[149]);
            break;
        case 44:
            strcpy(text, ppStr.rows[150]);
            break;
        case 45:
            strcpy(text, ppStr.rows[151]);
            break;
        case 46:
            sprintf(text, "%s%s|", ppStr.rows[152], MyOption.record.userId);
            break;
        case 47:
            strcpy(text, ppStr.rows[153]);
            break;
        case 48:
            strcpy(text, ppStr.rows[155]);
            break;
        case 49:
            strcpy(text, ppStr.rows[156]);
            break;
        case 50:
            strcpy(text, ppStr.rows[157]);
            break;
        case 51:
            strcpy(text, ppStr.rows[158]);
            break;
        case 52:
            strcpy(text, ppStr.rows[159]);
            break;
        case 53:
            strcpy(text, ppStr.rows[160]);
            break;
        case 54:
            strcpy(text, ppStr.rows[161]);
            break;
        case 55:
            strcpy(text, ppStr.rows[162]);
            break;
        case 56:
            strcpy(text, ppStr.rows[163]);
            break;
        case 57:
            strcpy(text, ppStr.rows[165]);
            break;
        case 58:
            strcpy(text, ppStr.rows[166]);
            break;
        case 59:
            strcpy(text, ppStr.rows[167]);
            break;
        case 60:
            strcpy(text, ppStr.rows[168]);
            break;
        case 61:
            strcpy(text, ppStr.rows[169]);
            break;
        case 62:
            strcpy(text, ppStr.rows[170]);
            break;
        case 63:
            strcpy(text, ppStr.rows[377]);
            break;
        case 64:
            strcpy(text, ppStr.rows[378]);
            break;
        case 65:
            strcpy(text, ppStr.rows[379]);
            break;
        case 66:
            strcpy(text, ppStr.rows[380]);
            break;
        case 67:
            strcpy(text, ppStr.rows[381]);
            break;
        }
        break;
    case 96:
        type = 2;
        strcpy(text, ppStr.rows[171]);
        break;
    case 97:
        type = 2;
        strcpy(text, ppStr.rows[172]);
        break;
    case 98:
        strcpy(text, ppStr.rows[376]);
        type = 2;
        break;
    case 200:
        type = 2;
        strcpy(text, ppStr.rows[173]);
        break;
    case 146:
        strcpy(text, ppStr.rows[174]);
        width = 215;
        break;
    case 138:
        strcpy(text, ppStr.rows[175]);
        width = 215;
        break;
    case 137:
        type = 2;
        sprintf(text, "%s%d|", ppStr.rows[176], PopupState.values[1]);
        break;
    case 133:
        sprintf(text, "%s%s", ppStr.rows[177], NewSubQuestPopupStr[0]);
        break;
    case 190:
        sprintf(text, "%s%s%s", ppStr.rows[178], PopupStr, ppStr1.rows[178]);
        break;
    case 191:
        sprintf(text, "%s%s%s", ppStr.rows[179], PopupStr, ppStr1.rows[179]);
        break;
    case 167:
        strcpy(text, ppStr.rows[180]);
        break;
    case 151:
        strcpy(text, ppStr.rows[181]);
        break;
    case 150:
        strcpy(text, ppStr.rows[182]);
        break;
    case 152:
        strcpy(text, ppStr.rows[183]);
        break;
    case 135:
        switch (getItemKindFusoinup(pSelectedItem.items[0]->grade, pSelectedItem.items[1]->grade)) {
        case 184:
            strcpy(text, ppStr.rows[184]);
            break;
        case 185:
            strcpy(text, ppStr.rows[185]);
            break;
        case 186:
            strcpy(text, ppStr.rows[186]);
            break;
        case 187:
            strcpy(text, ppStr.rows[187]);
            break;
        }
        type = 2;
        break;
    case 136:
        switch (getItemKindFusoinup(pSelectedItem.items[0]->grade, pSelectedItem.items[1]->grade)) {
        case 184:
            strcpy(TEMPchar.text, ppStr.rows[188]);
            break;
        case 185:
            strcpy(TEMPchar.text, ppStr.rows[189]);
            break;
        case 186:
            strcpy(TEMPchar.text, ppStr.rows[190]);
            break;
        case 187:
            strcpy(TEMPchar.text, ppStr.rows[191]);
            break;
        }
        if (GetItemCount(33, 223) > 0) {
            if (nLanguage == 0)
                sprintf(text, "%s %s%s %s%s %s%s", ppStr.rows[192], TEMPchar.text, ppStr1.rows[192], TEMPchar.text,
                        ppStr2.rows[192], TEMPchar.text, ppStr3.rows[192]);
            else
                sprintf(text, "%s %s%s %s", TEMPchar.text, ppStr.rows[192], TEMPchar.text, ppStr1.rows[192]);
        } else {
            sprintf(text, "%s %s%s %s%s", ppStr.rows[193], TEMPchar.text, ppStr1.rows[193], TEMPchar.text, ppStr2.rows[193]);
        }
        type = 2;
        break;
    case 250:
        strcpy(text, ppStr.rows[196]);
        type = 129;
        break;
    case 99:
        strcpy(text, ppStr.rows[199]);
        width = 200;
        break;
    case 240:
        if (PopupState.values[0] == 0) {
            type = 64;
            strcpy(text, ppStr.rows[200]);
        }
        break;
    }

    boxWidth = m_scale * width;
    textWidth = boxWidth - 20;
    areaHeight = (type & 7) == 0 ? 220 : 185;
    maxLines = areaHeight / LINE_HEIGHT;
    lines = getLineCount(text, textWidth);
    if (maxLines < lines) {
        textWidth = boxWidth - 30;
        lines = getLineCount(text, textWidth);
        type |= POPUP_SCROLLED;
        visible = maxLines;
        textX = -5;
    } else {
        textX = 0;
        visible = lines;
    }
    height = visible * LINE_HEIGHT + 55;
    if ((type & 7) == 0)
        height -= 35;
    if (type & 0x40)
        height += 40;
    if (type & POPUP_DONT_SHOW)
        height += 40;
    boxHeight = m_scale * height;

    if ((type & POPUP_SCROLLED) == 0)
        PopupScroll = 0;
    if (lines > maxLines) {
        if (PopupScroll < 0)
            PopupScroll = 0;
        else if (PopupScroll >= lines - maxLines)
            PopupScroll = lines - maxLines;
    }

    DrawUIBox24(&I_Default24[10], GetHScreenSizeX() - boxWidth / 2, GetHScreenSizeY() - boxHeight / 2, boxWidth,
                boxHeight, 2);
    if (type & POPUP_SCROLLED)
        DrawScrollBar(GetHScreenSizeX() + boxWidth / 2 - 10, GetHScreenSizeY() - boxHeight / 2 + 5,
                      visible * LINE_HEIGHT * m_scale - 5, lines, visible, PopupScroll);

    if (PopupScroll >= lines)
        PopupScroll = lines - 1;
    if (PopupScroll < 0)
        PopupScroll = 0;

    /*
     * Retail leaves i unset when the text has no lines; the check box rows
     * below still read it. GCC's init-regs pass zeroes it on that path
     * (the movs #0 before DrawPopupConfirm). An explicit i = 0 here lets
     * CSE rewrite it to `lines` and delete this guard.
     */
    if (lines != 0) {
        next = text;
        for (i = 0; i < lines; i++) {
            memset(line, 0, LINE_SIZE);
            next = getNextLine(next, textWidth, line);
            if (i >= PopupScroll && i < PopupScroll + visible) {
                if (line[strlen(line) - 1] == ' ')
                    line[strlen(line) - 1] = 0;
                TextDrawFont(line, RelPos.values[0] + GetHScreenSizeX() + textX,
                             RelPos.values[1] + GetHScreenSizeY() + (i - PopupScroll) * LINE_HEIGHT * m_scale
                                 - boxHeight / 2 + m_scale * 10,
                             TEXT_COLOR, TEXT_OUTLINE, 0, m_scale, 1);
            }
        }
    }

    DrawPopupConfirm(type, boxHeight, 10);
    if (type & POPUP_DONT_SHOW) {
        WINE_DrawImage24Fastest(&I_Default24[96], m_scale * 20 + GetHScreenSizeX() - textWidth / 2 + textX,
                                m_scale * 13 + RelPos.values[1] + GetHScreenSizeY()
                                    + (i - PopupScroll) * LINE_HEIGHT * m_scale - boxHeight / 2 + m_scale * 10,
                                getOffScreen());
        if (PopupState.values[1] == 1)
            WINE_DrawImage24Fastest(&I_Default24[95], m_scale * 20 + GetHScreenSizeX() - textWidth / 2 + textX,
                                    m_scale * 11 + RelPos.values[1] + GetHScreenSizeY()
                                        + (i - PopupScroll) * LINE_HEIGHT * m_scale - boxHeight / 2 + m_scale * 10,
                                    getOffScreen());
        SetTouchArea(m_scale * 20 + GetHScreenSizeX() - textWidth / 2 + textX,
                     m_scale * 13 + RelPos.values[1] + GetHScreenSizeY()
                         + (i - PopupScroll) * LINE_HEIGHT * m_scale - boxHeight / 2 + m_scale * 10,
                     m_scale * 13, m_scale * 13, 15, 1);
        TextDrawFont(ppStr.rows[201], m_scale * 15 + RelPos.values[0] + GetHScreenSizeX() + textX,
                     m_scale * 13 + RelPos.values[1] + GetHScreenSizeY()
                         + (i - PopupScroll) * LINE_HEIGHT * m_scale - boxHeight / 2 + m_scale * 10,
                     TEXT_COLOR, TEXT_OUTLINE, 0, m_scale, 1);
    }
}
