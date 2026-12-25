#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/wine-drawing.h"
/* The read-only-data owners of retail's anchor block 0xa0220 and DrawDescriptBox,
   in retail address order: DrawSpecialPopup (0x13c40, the 36 x 255 popup texts at +0), InitBlend
   (0x151b8, seven blend ramps at +0x23dc), DrawAlphabet (0x1714c, glyph positions +0x2432, widths
   +0x249a), DrawFormalMessage (0x182b8, banner alphas +0x24ce), SetFusion (0x1a400, chances +0x24e8,
   materials +0x2504), GetMyRandomEquip (0x1b434, kinds +0x2670 shared with SetQuestPrizeSelectedItem,
   accessories +0x26b0), SetQuestPrizeSelectedItem (0x1b4f8) and DrawDescriptBox (0x1d2ec, cell
   positions +0x26c0 = anchor 0x2680 + 64) and DrawDescript (0x1d8b4, ratings at +0x2728 = anchor 0x2700 + 40). The unit's other functions have no anchored data before
   DrawDescriptBox's table. */
#include "../include/geometry.h"
#include "../include/language.h"
#include "../include/graphics-state.h"
#include "../include/image.h"
#include "../include/item-banks.h"
#include "../include/selected-items.h"
#include "../include/player.h"
#include "../include/item-state.h"
#include "../include/menu-state.h"
#include "../include/options.h"
#include "../include/text.h"
#include "../include/default-images.h"
#include "../include/network-packet.h"

#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned);
#endif
extern int m_scale;
extern unsigned char Ani30[30];
typedef struct DescriptionState {
    struct {                    /* the description file's allocation record */
        unsigned char *text;    /* 0x00: getDPtr(handle) */
        uintptr_t handle;       /* 0x04: allocation */
        unsigned unk_8;
    };
    unsigned char unk_c;        /* kind % 10: the scroll style */
    unsigned char unk_d;
    unsigned short lines;       /* 0x0e */
    int x;
    int y;
    unsigned short width;
    unsigned short height;
    unsigned char lineHeight;   /* 0x1c */
    unsigned char unk_1d;
    unsigned short unk_1e;
    unsigned short *page;       /* 0x20 */
    unsigned short *position;   /* 0x24: scroll owner */
    unsigned char kind;         /* 0x28: text colour */
    unsigned char outline;
    unsigned char unk_2a[2];
    unsigned char singleLine;   /* 0x2c: centred text */
    unsigned char nextSection;  /* 0x2d: page count */
    unsigned char border;       /* 0x2e: 1 = DrawDescriptBox only */
    unsigned char unk_2f;
    unsigned unk_30;
} DescriptionState;

#ifndef C2R_PORT
_Static_assert(sizeof(DescriptionState) == 52, "description allocation");
#endif

/* Device header: phone number and model. */
typedef struct DeviceHeader {
    char phoneNumber[40];
    char phoneModel[11];
} DeviceHeader;

extern DescriptionState Descript;
extern DeviceHeader MyHeader;
extern unsigned short ExColor;   /* 0x4c84f4, 2 bytes: text effect colour */
extern int frame;                /* 0x4c8360, 4 bytes: global frame counter */

extern unsigned char Ani3[3], Ani4[4], Ani5[5], Ani6[6], Ani8[8], Ani12[12], Ani20[20];
extern unsigned char Blend[10][32][32];     /* 0x4b4500 [10240]: ten 32 x 32 blend lookup tables */
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#ifndef C2R_PORT
extern void *memset(void *, int, unsigned);
#endif
extern int GetHScreenSizeX(void), GetHScreenSizeY(void), GetScreenSizeX(void), GetScreenSizeY(void);

extern int str_width(const void *input, int scale);
extern void DrawUIBox24(Image24 *, int, int, int, int, int);
extern void TextDraw_F(const char *, int, int, int, int, int, int);
extern void FillRectC(int, int, int, int, int, int, int, int);
extern void setAlpha(int value);

extern int WINE_RAND(int), GetItemGrade(int, int), GetItemLevel(int, int, int);
extern void TrashItem(Item *, int);
extern void SetSelectItem(int, int, int, int), LoadSelectItemIcon(int);
extern unsigned char *getDPtr(uintptr_t);
extern int str_len(unsigned char *, int);




/* ---- DrawSpecialPopup 0x13c40 ---- */
enum {
    POPUP_TEXT_ROWS = 36,
    POPUP_TEXT_FIRST_ROW = 435,   /* ppStr3 row of the first popup word */
    POPUP_ROWS_PER_KIND = 4,
    ID_FIELD_SIZE = 15,           /* bytes cleared in chTargetUserID / chSendGold */
    INPUT_ID = 0,                 /* nInputKind: the keyboard edits the user ID */
    INPUT_GOLD = 1                /* nInputKind: the keyboard edits the gold amount */
};

extern Image24 I_MainUI24[139];
extern unsigned char chSendGold[15];

#ifndef C2R_PORT
extern void *memset(void *, int, unsigned int);
extern char *strcpy(char *, const char *);
#endif
extern int GetHScreenSizeX(void);
extern int GetHScreenSizeY(void);
extern int TextDrawSentence(const char *, int, int, int, int, int, int, int, int, int, int, int);
extern void TextDraw_F(const char *, int, int, int, int, int, int);
extern void DrawUIBox24alpha(Image24 *, int, int, int, int, int, int);
extern void DrawUIBox24WidthAlpha2(Image24 *, int, int, int, int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);
extern void getID(char *);
extern void setAlpha(int value);

void DrawSpecialPopup(void)
{
    char text[POPUP_TEXT_ROWS][TEMP_TEXT_SIZE] = {
        "Enter ID",
        "In order to use the network you need to create ID./nID is available to 4~11 characters. You can use alphabet, number and some special characters.",
        "OK",
        "",
        "Enter ID",
        "",
        "OK",
        "",
        "",
        "Enter the user ID/nof the gift received./n",
        "Cancle",
        "SEND",
        "",
        "Enter the Gold and user ID",
        "Cancle",
        "SEND",
        "Fail the ID registration",
        "This is not available ID.",
        "Re-enter",
        "",
        "Fail the ID registration",
        "This is not available ID.",
        "Re-enter",
        "",
        "",
        "ID is not right./nID is available to 4~11 characters. You can use alphabet, number and some special characters.",
        "OK",
        "",
        "",
        "Gold is not right./nGifts are allowed 1 ~ 100,000 gold.",
        "OK",
        "",
        "",
        "Gold is not right./nCan not send more than possession gold.",
        "OK",
        ""
    };
    char input[TEMP_TEXT_SIZE];
    int i;
    int lines;
    int width = m_scale * 180;
    int height = m_scale * 100;
    int centerX;
    int right;
    int x = GetHScreenSizeX() - (width >> 1);
    int y = GetHScreenSizeY() - (height >> 1);

    for (i = 0; i < POPUP_TEXT_ROWS; i++)
        strcpy(text[i], ppStr3.rows[POPUP_TEXT_FIRST_ROW + i]);

    if (tCheckID > 0) {
        nSecialPopupKind = 0;
        memset(chTargetUserID, 0, ID_FIELD_SIZE);
        tCheckID = 0;
    }
    if (tOverrapedID > 0) {
        nSecialPopupKind = 4;
        tOverrapedID = 0;
    }
    if (tBanedDI > 0) {
        nSecialPopupKind = 5;
        tBanedDI = 0;
    }
    if (tIncorrectDI > 0) {
        nSecialPopupKind = 6;
        tIncorrectDI = 0;
    }
    if (tIncorrectGold > 0) {
        nSecialPopupKind = 7;
        tIncorrectGold = 0;
    }
    if (tPresentGoldInput > 0) {
        nSecialPopupKind = 3;
        nInputKind = INPUT_GOLD;
        memset(chSendGold, 0, ID_FIELD_SIZE);
        memset(chTargetUserID, 0, ID_FIELD_SIZE);
        tPresentGoldInput = 0;
    }
    if (tPresentItemInputID > 0) {
        nSecialPopupKind = 2;
        memset(chTargetUserID, 0, ID_FIELD_SIZE);
        tPresentItemInputID = 0;
    }

    if (nSecialPopupKind >= 6 && nSecialPopupKind <= 8) {
        /* ID or gold rejected: body and one OK button. */
        lines = TextDrawSentence(text[nSecialPopupKind * 4 + 1], x + RelPos.values[0], y + RelPos.values[1],
                                 m_scale * 160, 26, 10, 10, 999, 255, 255, m_scale, 1);
        width = m_scale * 180;
        height = (lines + 4) * 13 * m_scale;
        centerX = GetHScreenSizeX();
        x = centerX - (width >> 1);
        y = GetHScreenSizeY() - (height >> 1);
        DrawUIBox24alpha(&I_Default24[10], x, y, width, height, 220, 0);
        TextDrawSentence(text[nSecialPopupKind * 4 + 1], x + m_scale * 10 + RelPos.values[0],
                         y + m_scale * 15 + RelPos.values[1], m_scale * 160, 26, 1, 10, 0, 255, 255, m_scale, 0);
        DrawUIBox24WidthAlpha2(&I_MainUI24[104], centerX - m_scale * 30, y + height - m_scale * 28, m_scale * 60, 20, 255, 0);
        TextDraw_F(text[nSecialPopupKind * 4 + 2], centerX + RelPos.values[0],
                   y + height - m_scale * 28 + RelPos.values[1] + m_scale * 5, 15, 10, 2, 1);
        SetTouchArea(centerX - m_scale * 30, y + height - m_scale * 28, m_scale * 60, m_scale * 20, 0, 0);
    } else if (nSecialPopupKind >= 4 && nSecialPopupKind <= 5) {
        /* ID registration failed: title, body and one Re-enter button. */
        lines = TextDrawSentence(text[nSecialPopupKind * 4 + 1], x + RelPos.values[0], y + RelPos.values[1],
                                 m_scale * 160, 26, 10, 10, 999, 255, 255, m_scale, 1);
        width = m_scale * 180;
        height = (lines + 5) * 13 * m_scale;
        centerX = GetHScreenSizeX();
        x = centerX - (width >> 1);
        y = GetHScreenSizeY() - (height >> 1);
        DrawUIBox24alpha(&I_Default24[10], x, y, width, height, 220, 0);
        TextDraw_F(text[nSecialPopupKind * 4], centerX + RelPos.values[0], y + m_scale * 10 + RelPos.values[1],
                   1, 10, 2, 1);
        TextDrawSentence(text[nSecialPopupKind * 4 + 1], x + m_scale * 10 + RelPos.values[0],
                         y + m_scale * 30 + RelPos.values[1], m_scale * 160, 26, 1, 10, 0, 255, 255, m_scale, 0);
        DrawUIBox24WidthAlpha2(&I_MainUI24[104], centerX - m_scale * 30, y + height - m_scale * 28, m_scale * 60, 20, 255, 0);
        TextDraw_F(text[nSecialPopupKind * 4 + 2], centerX + RelPos.values[0],
                   y + height - m_scale * 28 + RelPos.values[1] + m_scale * 5, 15, 10, 2, 1);
        SetTouchArea(centerX - m_scale * 30, y + height - m_scale * 28, m_scale * 60, m_scale * 20, 0, 0);
    } else if (nSecialPopupKind == 3) {
        /* Gold gift: body, gold and user ID fields, Cancel and Send. */
        lines = TextDrawSentence(text[nSecialPopupKind * 4 + 1], x + RelPos.values[0], y + RelPos.values[1],
                                 m_scale * 160, 26, 10, 10, 999, 255, 255, m_scale, 1);
        width = m_scale * 180;
        height = (lines + 7) * 13 * m_scale;
        centerX = GetHScreenSizeX();
        x = centerX - (width >> 1);
        y = GetHScreenSizeY() - (height >> 1);
        DrawUIBox24alpha(&I_Default24[10], x, y, width, height, 220, 0);
        TextDrawSentence(text[nSecialPopupKind * 4 + 1], x + m_scale * 10 + RelPos.values[0],
                         y + m_scale * 10 + RelPos.values[1], m_scale * 160, 26, 1, 10, 0, 255, 255, m_scale, 0);
        DrawUIBox24alpha(&I_Default24[13], x + m_scale * 10, y + height - m_scale * 51, m_scale * 160, 40, 256, 2);
        DrawUIBox24alpha(&I_Default24[13], x + m_scale * 10, y + height - m_scale * 73, m_scale * 160, 40, 256, 2);
        DrawUIBox24WidthAlpha2(&I_MainUI24[104], centerX - m_scale * 60, y + height - m_scale * 28, m_scale * 50, 20, 255, 0);
        TextDraw_F(text[nSecialPopupKind * 4 + 2], centerX - m_scale * 55 + RelPos.values[0] + m_scale * 20,
                   y + height - m_scale * 28 + RelPos.values[1] + m_scale * 5, 15, 10, 2, 1);
        DrawUIBox24WidthAlpha2(&I_MainUI24[104], centerX + m_scale * 10, y + height - m_scale * 28, m_scale * 50, 20, 255, 0);
        TextDraw_F(text[nSecialPopupKind * 4 + 3], centerX + m_scale * 15 + RelPos.values[0] + m_scale * 20,
                   y + height - m_scale * 28 + RelPos.values[1] + m_scale * 5, 15, 10, 2, 1);

        if (nInputKind == INPUT_GOLD) {
            memset(input, 0, TEMP_TEXT_SIZE);
            getID(input);
            strcpy((char *)chSendGold, input);
        } else {
            strcpy(input, (char *)chSendGold);
        }
        if (input[0] == 0) {
            setAlpha(120);
            TextDraw_F("GOLD(MAX 100000)", x + m_scale * 10 + RelPos.values[0] + m_scale * 5,
                       y + height - m_scale * 69 + RelPos.values[1], 9, 10, 2, 0);
            setAlpha(255);
        } else {
            TextDraw_F(input, x + m_scale * 10 + RelPos.values[0] + m_scale * 5,
                       y + height - m_scale * 69 + RelPos.values[1], 9, 10, 2, 0);
        }

        if (nInputKind == INPUT_ID) {
            memset(input, 0, TEMP_TEXT_SIZE);
            getID(input);
            strcpy((char *)chTargetUserID, input);
        } else {
            strcpy(input, (char *)chTargetUserID);
        }
        if (input[0] == 0) {
            setAlpha(120);
            TextDraw_F(ppStr3.rows[POPUP_TEXT_FIRST_ROW], x + m_scale * 10 + RelPos.values[0] + m_scale * 5,
                       y + height - m_scale * 47 + RelPos.values[1], 9, 10, 2, 0);
            setAlpha(255);
        } else {
            TextDraw_F(input, x + m_scale * 10 + RelPos.values[0] + m_scale * 5,
                       y + height - m_scale * 47 + RelPos.values[1], 9, 10, 2, 0);
        }

        SetTouchArea(centerX - m_scale * 60, y + height - m_scale * 28, m_scale * 50, m_scale * 20, 0, 0);
        SetTouchArea(centerX + m_scale * 10, y + height - m_scale * 28, m_scale * 50, m_scale * 20, 0, 1);
        SetTouchArea(x + m_scale * 10, y + height - m_scale * 51, m_scale * 160, m_scale * 20, 0, 2);
        SetTouchArea(x + m_scale * 10, y + height - m_scale * 73, m_scale * 160, m_scale * 20, 0, 3);
    } else if (nSecialPopupKind == 2) {
        /* Item gift: body, user ID field, Cancel and Send. */
        lines = TextDrawSentence(text[nSecialPopupKind * 4 + 1], x + RelPos.values[0], y + RelPos.values[1],
                                 m_scale * 160, 26, 10, 10, 999, 255, 255, m_scale, 1);
        width = m_scale * 180;
        height = (lines + 5) * 13 * m_scale;
        centerX = GetHScreenSizeX();
        x = centerX - (width >> 1);
        y = GetHScreenSizeY() - (height >> 1);
        DrawUIBox24alpha(&I_Default24[10], x, y, width, height, 220, 0);
        TextDrawSentence(text[nSecialPopupKind * 4 + 1], x + m_scale * 10 + RelPos.values[0],
                         y + m_scale * 10 + RelPos.values[1], m_scale * 160, 26, 1, 10, 0, 255, 255, m_scale, 0);
        DrawUIBox24alpha(&I_Default24[13], x + m_scale * 10, y + height - m_scale * 51, m_scale * 160, 40, 256, 2);
        DrawUIBox24WidthAlpha2(&I_MainUI24[104], centerX - m_scale * 60, y + height - m_scale * 28, m_scale * 50, 20, 255, 0);
        TextDraw_F(text[nSecialPopupKind * 4 + 2], centerX - m_scale * 55 + RelPos.values[0] + m_scale * 20,
                   y + height - m_scale * 28 + RelPos.values[1] + m_scale * 5, 15, 10, 2, 1);
        DrawUIBox24WidthAlpha2(&I_MainUI24[104], centerX + m_scale * 10, y + height - m_scale * 28, m_scale * 50, 20, 255, 0);
        TextDraw_F(text[nSecialPopupKind * 4 + 3], centerX + m_scale * 15 + RelPos.values[0] + m_scale * 20,
                   y + height - m_scale * 28 + RelPos.values[1] + m_scale * 5, 15, 10, 2, 1);

        memset(input, 0, TEMP_TEXT_SIZE);
        getID(input);
        strcpy((char *)chTargetUserID, input);
        if (input[0] == 0) {
            setAlpha(120);
            TextDraw_F(ppStr3.rows[POPUP_TEXT_FIRST_ROW], x + m_scale * 10 + RelPos.values[0] + m_scale * 5,
                       y + height - m_scale * 47 + RelPos.values[1], 9, 10, 2, 0);
            setAlpha(255);
        } else {
            TextDraw_F(input, x + m_scale * 10 + RelPos.values[0] + m_scale * 5,
                       y + height - m_scale * 47 + RelPos.values[1], 9, 10, 2, 0);
        }

        SetTouchArea(centerX - m_scale * 60, y + height - m_scale * 28, m_scale * 50, m_scale * 20, 0, 0);
        SetTouchArea(centerX + m_scale * 10, y + height - m_scale * 28, m_scale * 50, m_scale * 20, 0, 1);
        SetTouchArea(x + m_scale * 10, y + height - m_scale * 51, m_scale * 160, m_scale * 20, 0, 2);
    } else if (nSecialPopupKind == 1) {
        /* Change the user ID: title, body, OK and the ID field. */
        lines = TextDrawSentence(text[nSecialPopupKind * 4 + 1], x + RelPos.values[0], y + RelPos.values[1],
                                 m_scale * 160, 26, 10, 10, 999, 255, 255, m_scale, 1);
        width = m_scale * 180;
        height = (lines + 5) * 13 * m_scale;
        centerX = GetHScreenSizeX();
        x = centerX - (width >> 1);
        y = GetHScreenSizeY() - (height >> 1);
        DrawUIBox24alpha(&I_Default24[10], x, y, width, height, 220, 0);
        TextDraw_F(text[nSecialPopupKind * 4], centerX + RelPos.values[0], y + m_scale * 10 + RelPos.values[1],
                   1, 10, 2, 1);
        TextDrawSentence(text[nSecialPopupKind * 4 + 1], x + m_scale * 10 + RelPos.values[0],
                         y + m_scale * 30 + RelPos.values[1], m_scale * 160, 26, 1, 10, 0, 255, 255, m_scale, 0);
        right = x + width;
        DrawUIBox24WidthAlpha2(&I_MainUI24[104], right - m_scale * 50, y + height - m_scale * 28, m_scale * 40, 20, 255, 0);
        TextDraw_F("OK", right - m_scale * 50 + RelPos.values[0] + m_scale * 20,
                   y + height - m_scale * 28 + RelPos.values[1] + m_scale * 5, 15, 10, 2, 1);
        DrawUIBox24alpha(&I_Default24[13], x + m_scale * 10, y + height - m_scale * 27, m_scale * 115, 40, 256, 2);

        memset(input, 0, TEMP_TEXT_SIZE);
        getID(input);
        strcpy((char *)MyOption.record.userId, input);
        if (input[0] == 0) {
            setAlpha(120);
            TextDraw_F(ppStr3.rows[POPUP_TEXT_FIRST_ROW], x + m_scale * 10 + RelPos.values[0] + m_scale * 5,
                       y + height - m_scale * 23 + RelPos.values[1], 9, 10, 2, 0);
            setAlpha(255);
        } else {
            TextDraw_F(input, x + m_scale * 10 + RelPos.values[0] + m_scale * 5,
                       y + height - m_scale * 23 + RelPos.values[1], 9, 10, 2, 0);
        }

        SetTouchArea(right - m_scale * 50, y + height - m_scale * 28, m_scale * 40, m_scale * 20, 0, 0);
        SetTouchArea(x + m_scale * 10, y + height - m_scale * 27, m_scale * 115, m_scale * 20, 0, 1);
    } else if (nSecialPopupKind == 0) {
        /* First ID registration: title, help text, OK and the ID field. */
        lines = TextDrawSentence(text[nSecialPopupKind * 4 + 1], x + RelPos.values[0], y + RelPos.values[1],
                                 m_scale * 160, 26, 17, 17, 999, 255, 255, m_scale, 1);
        width = m_scale * 180;
        height = (lines + 5) * 13 * m_scale;
        centerX = GetHScreenSizeX();
        x = centerX - (width >> 1);
        y = GetHScreenSizeY() - (height >> 1);
        DrawUIBox24alpha(&I_Default24[10], x, y, width, height, 220, 0);
        TextDraw_F(ppStr3.rows[POPUP_TEXT_FIRST_ROW], centerX + RelPos.values[0], y + m_scale * 10 + RelPos.values[1],
                   1, 10, 2, 1);
        TextDrawSentence(text[nSecialPopupKind * 4 + 1], x + m_scale * 10 + RelPos.values[0],
                         y + m_scale * 30 + RelPos.values[1], m_scale * 160, 26, 1, 10, 0, 255, 255, m_scale, 0);
        right = x + width;
        DrawUIBox24WidthAlpha2(&I_MainUI24[104], right - m_scale * 50, y + height - m_scale * 28, m_scale * 40, 20, 255, 0);
        TextDraw_F("OK", right - m_scale * 50 + RelPos.values[0] + m_scale * 20,
                   y + height - m_scale * 28 + RelPos.values[1] + m_scale * 5, 15, 10, 2, 1);
        DrawUIBox24alpha(&I_Default24[13], x + m_scale * 10, y + height - m_scale * 27, m_scale * 115, 40, 256, 2);

        memset(input, 0, TEMP_TEXT_SIZE);
        getID(input);
        strcpy((char *)MyOption.record.userId, input);
        if (input[0] == 0) {
            setAlpha(120);
            TextDraw_F(ppStr3.rows[POPUP_TEXT_FIRST_ROW], x + m_scale * 10 + RelPos.values[0] + m_scale * 5,
                       y + height - m_scale * 23 + RelPos.values[1], 9, 10, 2, 0);
            setAlpha(255);
        } else {
            TextDraw_F(input, x + m_scale * 10 + RelPos.values[0] + m_scale * 5,
                       y + height - m_scale * 23 + RelPos.values[1], 9, 10, 2, 0);
        }

        SetTouchArea(right - m_scale * 50, y + height - m_scale * 28, m_scale * 40, m_scale * 20, 0, 0);
        SetTouchArea(x + m_scale * 10, y + height - m_scale * 27, m_scale * 115, m_scale * 20, 0, 1);
    }
}

/* InitBlend 0x151b8, 656 bytes: the animation ramps and the 10 x 32 x 32 blend lookup tables. */
void InitBlend(void)
{
    unsigned char ramp4[4] = {0, 1, 2, 1};
    unsigned char ramp5[5] = {16, 24, 32, 24, 16};
    unsigned char ramp6[6] = {16, 24, 32, 24, 16, 8};
    unsigned char ramp8[8] = {16, 20, 24, 28, 32, 28, 24, 20};
    unsigned char ramp12[12] = {8, 14, 20, 26, 32, 32, 32, 32, 32, 26, 20, 14};
    unsigned char ramp20[20] = {20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 29, 28, 27, 26, 25, 24, 23, 22, 21};
    unsigned char ramp30[30] = {20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 32, 32, 32, 32,
                                32, 32, 32, 32, 32, 32, 29, 28, 27, 26, 25, 24, 23, 22, 21};
    unsigned char x;
    unsigned char y;
    int value;

    Ani3[0] = 24;
    Ani3[2] = 24;
    Ani3[1] = 32;
    memcpy(Ani4, ramp4, sizeof ramp4);
    memcpy(Ani5, ramp5, sizeof ramp5);
    memcpy(Ani6, ramp6, sizeof ramp6);
    memcpy(Ani8, ramp8, sizeof ramp8);
    memcpy(Ani12, ramp12, sizeof ramp12);
    memcpy(Ani20, ramp20, sizeof ramp20);
    memcpy(Ani30, ramp30, sizeof ramp30);
    for (x = 0; x < 32; x++) {
        for (y = 0; y < 32; y++) {
            Blend[0][x][y] = y;
            Blend[1][x][y] = MAX(x, y);
            value = (x << 5) / (32 - y);
            if (value > 31)
                Blend[2][x][y] = 31;
            else
                Blend[2][x][y] = value;
            if (x == 0) Blend[2][x][y] = y;
            Blend[3][x][y] = x + y > 30 ? 31 : (unsigned char)(x + y);
            value = x * y / 31;
            Blend[4][x][y] = x + y - value;
            Blend[5][x][y] = x * (32 - y) >> 5;
            Blend[6][x][y] = x + y - (x * y >> 4);
            value = x - y;
            Blend[7][x][y] = value < 0 ? y - x : x - y;
            Blend[8][x][y] = MIN(x, y);
            if ((x | y) < 16 || (y > 14 && x < 16)) {
                value = x * y >> 4;
                Blend[9][x][y] = value > 30 ? 31 : (unsigned char)value;
            }
            else {
                value = (x ^ 31) * (y ^ 31) >> 4 ^ 31;
                Blend[9][x][y] = value > 30 ? 31 : (unsigned char)value;
            }
        }
    }
}

/* DrawAlphabet 0x1714c, 272 bytes: one Latin glyph of the menu font; returns its advance. */
int DrawAlphabet(int glyph, int x, int y, int draw)
{
    /* Source x of each glyph in the lower- and upper-case strips. */
    unsigned short positions[52] = {
        0, 17, 35, 53, 72, 89, 103, 121, 139, 151, 166, 185, 197, 222, 240, 258, 277, 295, 310, 326,
        339, 357, 374, 398, 417, 436,
        0, 20, 38, 57, 77, 97, 116, 136, 158, 170, 189, 211, 228, 252, 274, 294, 314, 334, 354, 373,
        392, 413, 433, 458, 480, 500
    };
    unsigned char widths[52] = {
        17, 18, 18, 19, 17, 14, 18, 18, 12, 15, 19, 12, 25, 18, 18, 19, 18, 15, 16, 13, 18, 17, 24, 19, 19, 17,
        20, 18, 19, 20, 20, 19, 20, 22, 12, 19, 22, 17, 24, 22, 20, 20, 20, 20, 19, 19, 21, 20, 25, 22, 20, 19
    };

    if ((unsigned char)(glyph - 'a') < 26) {
        if (draw == 1) {
            WINE_DrawImage24(&I_MainUI24[16], x, y, widths[glyph - 'a'], I_MainUI24[16].height,
                             positions[glyph - 'a'], 0, 0, 32, getOffScreen());
        }
        return widths[glyph - 'a'] - 3;
    }
    if ((unsigned)(glyph - 'A') < 26) {
        if (draw == 1) {
            WINE_DrawImage24(&I_MainUI24[17], x, y, widths[glyph - 'A' + 26], I_MainUI24[17].height,
                             positions[glyph - 'A' + 26], 0, 0, 32, getOffScreen());
        }
        return widths[glyph - 'A' + 26] - 3;
    }
    return 0;
}

/* DrawFormalMessage 0x182b8, 568 bytes: the queued system messages. Kind 1 is a framed one- or two-line box,
   kind 4 a fading banner across the screen (drawn alone). */
typedef struct {
    unsigned char kind;
    unsigned char timer;        /* frames left */
    unsigned char unk_2;
    unsigned char color;
    char first[50];
    char second[50];
} Message;
extern Message MyFM[10];

void DrawFormalMessage(void)
{
    int x = GetHScreenSizeX() + RelPos.values[0];
    int y = GetHScreenSizeY() + RelPos.values[1];
    int i;

    for (i = 0; i < 10; i++) {
        if (MyFM[i].timer == 0) continue;
        switch (MyFM[i].kind) {
        case 1: {
            /* The text comes from the entry the kind selects (MyFM[1]), as shipped. */
            int first = str_width(MyFM[MyFM[i].kind].first, m_scale);
            int second = str_width(MyFM[MyFM[i].kind].second, m_scale);
            int width = second < first ? first : second;
            int height = second;    /* zero when there is no second line */

            if (height) height = 18;

            DrawUIBox24(&I_Default24[10], x - width / 2 - 20 - RelPos.values[0], y - 35 - height / 2 - RelPos.values[1],
                        width + 40, height + 70, 0);
            TextDraw_F(MyFM[MyFM[i].kind].first, x, y + m_scale * -6 - height * m_scale / 2, MyFM[i].color, 9, m_scale, 1);
            if (height) {
                TextDraw_F(MyFM[MyFM[i].kind].second, x, y + m_scale * -6 + height * m_scale / 2, MyFM[i].color, 9,
                           m_scale, 1);
            }
            MyFM[i].timer--;
            break;
        }
        case 4: {
            unsigned char alpha[26] = {30, 60, 90, 120, 150, 180, 210, 240, 255, 255, 255, 255, 255,
                                       255, 255, 255, 255, 255, 240, 240, 180, 150, 120, 90, 60, 30};

            FillRectC(RelPos.values[0], GetScreenSizeY() / 3 + m_scale * 15 + RelPos.values[1], GetScreenSizeX(),
                      m_scale * 30, 0, 0, 0, alpha[MyFM[i].timer] >> 1);
            setAlpha(alpha[MyFM[i].timer]);
            x = GetHScreenSizeX() + RelPos.values[0];
            TextDraw_F(MyFM[i].first, x, GetScreenSizeY() / 3 + m_scale * 23 + RelPos.values[1], MyFM[i].color, 18,
                       m_scale, 1);
            setAlpha(255);
            MyFM[i].timer--;
            return;
        }
        }
    }
}

/* SetFusion: fuse the two selected items. Kinds 1-31 give a new item in SelectItem (returns 2, or 3 when
   the grade went up); two kind 32/33 materials roll a new material grade from the luck stat (returns 1).
   Returns 0 when the pair cannot be fused or no item of the rolled grade exists. */
int SetFusion(void) {
    int chance[7] = {500, 300, 200, 100, 0, 0, 0};
    int material[13][7] = {
        {900, 100, 0, 0, 0, 0, 0},
        {850, 140, 10, 0, 0, 0, 0},
        {500, 400, 90, 10, 0, 0, 0},
        {400, 500, 80, 10, 0, 0, 0},
        {100, 200, 600, 100, 0, 0, 0},
        {100, 200, 500, 170, 20, 10, 0},
        {0, 100, 200, 600, 80, 15, 5},
        {0, 50, 150, 400, 300, 90, 10},
        {0, 0, 100, 300, 420, 150, 30},
        {0, 0, 50, 250, 400, 250, 50},
        {0, 0, 0, 100, 400, 400, 100},
        {0, 0, 0, 50, 300, 450, 200},
        {0, 0, 0, 0, 200, 500, 300}
    };
    int kind = pSelectedItem.items[0]->kind;
    int other = pSelectedItem.items[1]->kind;
    int levelA = pSelectedItem.items[0]->level;
    int levelB = pSelectedItem.items[1]->level;
    int gradeA = pSelectedItem.items[0]->grade;
    int gradeB = pSelectedItem.items[1]->grade;
    int grade;
    int low;
    int level;
    int result;
    int roll;
    int product;
    int i;
    int slot;
    int luck;
    int kindResult;
    int *rates;

    if (kind >= 1 && kind <= 31 && other >= 1 && other <= 31) {
        if (kind != other) kind = WINE_RAND(30) + 1;
        roll = WINE_RAND(1000);
        grade = (gradeA + gradeB) >> 1;
        result = 2;
        if (roll < chance[grade - 1] && grade < 5) {
            grade++;
            result = 3;
        }
        low = levelB;
        if (levelA < levelB) low = levelA;
        if (levelB < levelA) levelB = levelA;
        level = low + WINE_RAND(levelB - low);
        if (level < 40 && kind == 30) kind = WINE_RAND(28) + 1;
        SelectItem.records[0].kind = kind;
        SelectItem.records[0].level = level;
        SelectItem.records[0].grade = grade;
        return result;
    } else if (kind >= 32 && kind <= 33 && other >= 32 && other <= 33) {
        TrashItem(pSelectedItem.items[0], 1);
        TrashItem(pSelectedItem.items[1], 1);
        kindResult = WINE_RAND(2) == 0 ? 32 : 33;
        roll = WINE_RAND(1000);
        luck = Xion.record.baseStats[4] + 1000;
        rates = material[gradeA + gradeB - 2];
        for (i = 6; i >= 0; i--) {
            product = luck * rates[i];
            if (roll < product / 1000) {
                grade = i + 1;
                break;
            }
            roll -= product / 1000;
        }
        slot = GetItemGrade(kindResult, grade);
        if (slot >= 0) {
            pSelectedItem.items[0] = &Xion.record.items[slot];
            return 1;
        }
    }
    return 0;
}

/* GetMyRandomEquip 0x1b434, 184 bytes: a random equipment kind of the player's class. */
int GetMyRandomEquip(int first, int second, int level)
{
    unsigned char group = (unsigned)Xion.record.job / 3;
    int kinds[16] = {15, 19, 23, 26, 16, 20, 24, 26, 14, 18, 22, 26, 13, 17, 21, 26};
    int accessories[4] = {27, 28, 29, 31};
    int result;

    if (WINE_RAND(2) == 1) {
        first = second;
    }
    switch (WINE_RAND(2)) {
    case 0:
        result = GetItemLevel(group * 3 + 1 + WINE_RAND(2), level, first);
        break;
    case 1:
        result = GetItemLevel(kinds[group * 4 + WINE_RAND(3)], level, first);
        break;
    case 2:
        result = GetItemLevel(accessories[WINE_RAND(3)], level, first);
        break;
    }
    return result;
}

/* SetQuestPrizeSelectedItem 0x1b4f8, 160 bytes */
int SetQuestPrizeSelectedItem(int kind, int level, int value)
{
    int count = 0;

    if (kind == 1) {
        unsigned char group = (unsigned)Xion.record.job / 3;
        for (count = 0; count < 3; count++) {
            SetSelectItem(group * 3 + 1 + count, level, value, count);
        }
    } else if (kind == 2) {
        int kinds[16] = {15, 19, 23, 26, 16, 20, 24, 26, 14, 18, 22, 26, 13, 17, 21, 26};
        for (count = 0; count < 4; count++) {
            unsigned char group = (unsigned)Xion.record.job / 3;
            SetSelectItem(kinds[group * 4 + count], level, value, count);
        }
    } else return 0;
    LoadSelectItemIcon(count);
    return count;
}

/* The description text: Descript.handle is its allocation. */
#define DESCRIPT_TEXT getDPtr(Descript.handle)
/* A UTF-8 continuation byte, 10xxxxxx (as in TextDrawMultiLine). */
#define IS_UTF8_TRAIL(b) ((unsigned char)(b) >= 0x80 && (unsigned char)(b) < 0xc0)

/* DrawDescriptBox 0x1d2ec, 1478 bytes: the description panel, a framed table with one text line per row. */
void DrawDescriptBox(void)
{
    /* Text position of each table cell (x, y), in scaled units from the panel centre. */
    int positions[13][2] = {
        {30, -40},
        {-12, -13}, {60, -13},
        {-12, 4}, {60, 4},
        {-12, 21}, {60, 21},
        {-12, 38}, {60, 38},
        {-12, 55}, {60, 55},
        {-12, 72}, {60, 72}
    };
    int k;
    unsigned short length;
    unsigned short i;
    unsigned short count;
    unsigned char c;
    char line[100];

    WINE_FillRect(GetHScreenSizeX() - m_scale * 85, GetHScreenSizeY() - m_scale * 47, m_scale * 169, m_scale * 102, 0x357, 255, getOffScreen());
    WINE_DrawRect(GetHScreenSizeX() - m_scale * 85, GetHScreenSizeY() - m_scale * 47, m_scale * 169, m_scale * 102, 0x11df, 255, getOffScreen());
    WINE_DrawLine(GetHScreenSizeX() - m_scale * 16, GetHScreenSizeY() - m_scale * 47, GetHScreenSizeX() - m_scale * 16, GetHScreenSizeY() + m_scale * 54, 0x11df, 255, getOffScreen());
    for (k = 0; k < 85; k += 17)
        WINE_DrawLine(GetHScreenSizeX() - m_scale * 85, GetHScreenSizeY() + k * m_scale - m_scale * 30,
                      GetHScreenSizeX() + m_scale * 84, GetHScreenSizeY() + k * m_scale - m_scale * 30, 0x11df, 255, getOffScreen());
    memset(line, 0, 100);

    if (nLanguage == 0 || nLanguage == 1) {
        count = 0;
        i = 0;
        length = 0;
        while (i < str_len(DESCRIPT_TEXT, 1)) {
            c = DESCRIPT_TEXT[i];
            if (c > 160) {
                line[length++] = DESCRIPT_TEXT[i++];
                line[length++] = DESCRIPT_TEXT[i++];
            } else if (DESCRIPT_TEXT[i] == '\r' && DESCRIPT_TEXT[i + 1] == '\n') {
                i += 2;
                if (length != 0) {
                    TextDraw_F(line, GetHScreenSizeX() - m_scale * 70 + positions[count][0] * m_scale + RelPos.values[0],
                               GetHScreenSizeY() - m_scale * 30 + m_scale * positions[count][1] + RelPos.values[1], 1, 9, m_scale, 0);
                    memset(line, 0, 100);
                    count++;
                    length = 0;
                }
            } else {
                line[length++] = DESCRIPT_TEXT[i++];
            }
        }
    } else if (nLanguage == 2 || nLanguage == 3) {
        count = 0;
        i = 0;
        length = 0;
        while (i < str_len(DESCRIPT_TEXT, 1)) {
            if (DESCRIPT_TEXT[i] == '\r' && DESCRIPT_TEXT[i + 1] == '\n') {
                i += 2;
                if (length != 0) {
                    TextDraw_F(line, GetHScreenSizeX() - m_scale * 70 + positions[count][0] * m_scale + RelPos.values[0],
                               GetHScreenSizeY() - m_scale * 30 + m_scale * positions[count][1] + RelPos.values[1], 1, 9, m_scale, 0);
                    memset(line, 0, 100);
                    count++;
                    length = 0;
                }
            } else {
                /* Quirk: the lead byte is read into c but every test below reads the text again. */
                c = DESCRIPT_TEXT[i];
                if (DESCRIPT_TEXT[i] < 0x80) {
                    line[length++] = DESCRIPT_TEXT[i++];
                } else if (DESCRIPT_TEXT[i] >= 0xc0 && DESCRIPT_TEXT[i] < 0xe0 && IS_UTF8_TRAIL(DESCRIPT_TEXT[i + 1])) {
                    line[length++] = DESCRIPT_TEXT[i++];
                    line[length++] = DESCRIPT_TEXT[i++];
                } else if (DESCRIPT_TEXT[i] >= 0xe0 && DESCRIPT_TEXT[i] < 0xf0
                           && IS_UTF8_TRAIL(DESCRIPT_TEXT[i + 1]) && IS_UTF8_TRAIL(DESCRIPT_TEXT[i + 2])) {
                    line[length++] = DESCRIPT_TEXT[i++];
                    line[length++] = DESCRIPT_TEXT[i++];
                    line[length++] = DESCRIPT_TEXT[i++];
                } else if (DESCRIPT_TEXT[i] >= 0xf0 && DESCRIPT_TEXT[i] < 0xf8
                           && IS_UTF8_TRAIL(DESCRIPT_TEXT[i + 1]) && IS_UTF8_TRAIL(DESCRIPT_TEXT[i + 2])
                           && IS_UTF8_TRAIL(DESCRIPT_TEXT[i + 3])) {
                    line[length++] = DESCRIPT_TEXT[i++];
                    line[length++] = DESCRIPT_TEXT[i++];
                    line[length++] = DESCRIPT_TEXT[i++];
                    line[length++] = DESCRIPT_TEXT[i++];
                } else {
                    line[length++] = DESCRIPT_TEXT[i++];
                }
            }
        }
    }
}

/* ---- DrawDescript 0x1d8b4 ---- */
enum {
    NO_POSITION = 0xffff,     /* *Descript.position before the first draw */
    LINE_SIZE = 255,
    FORCED_BREAK = 10000,     /* line length that forces the next line */
    RATING_ROWS = 4,
    RATING_STARS = 5,
    STAR_STEP = 24,
    STATS_DESCRIPTION = 11
};

/* A UTF-8 continuation byte, 10xxxxxx (as in TextDrawMultiLine). */

extern int GetMenuStateVal(int);
extern void DrawScrollBar(int, int, int, int, int, int);
extern int DrawSimpleSkillDescrib(int, int, int, int, int, int);

extern void WINEsetGlobalColor(int);
extern int NextWord_width(unsigned char *, int);
extern void SystemOut(const char *, unsigned);
#ifndef C2R_PORT
extern unsigned strlen(const char *);
extern int sprintf(char *, const char *, ...);
#endif

/* DrawDescript 0x1d8b4, 3000 bytes */
void DrawDescript(unsigned kind, int mode)
{
    int x = Descript.x;
    int textX = RelPos.values[0];
    int y = Descript.y;
    int textY = RelPos.values[1];
    int scale = m_scale;
    int n;
    unsigned short pos;
    int maxTop;
    unsigned short len;
    unsigned char visible;
    unsigned lineLen;
    char line[256];
    char next[256];
    unsigned short top;
    unsigned short row;
    int breakWidth;
    unsigned short chars;
    int lineWidth;
    int threshold;
    int i;
    int lastLen;
    unsigned char pages;
    unsigned char c;

    if (mode == 0)
        DrawUIBox24(&I_Default24[9], x, y - scale * 2, Descript.width, Descript.height, 2);
    else if (mode == 1)
        DrawUIBox24alpha(&I_Default24[10], x - scale * 6, y - scale * 2, Descript.width + scale * 20, Descript.height, 100, 2);
    else if (mode == 2)
        DrawUIBox24(&I_Default24[23], x, y - scale * 2, Descript.width + 5, Descript.height, 2);
    else if (mode == 3)
        DrawUIBox24(&I_Default24[23], x, y, Descript.width + 5, Descript.height + 37, 2);
    else if (mode == 4)
        DrawUIBox24alpha(&I_Default24[10], x - scale * 6, y - scale * 2, Descript.width + scale * 20, Descript.height, 100, 2);
    else if (mode == 5)
        scale = 3;

    if (Descript.lineHeight == 0)
        return;
    Descript.unk_c = kind % 10;
    visible = (Descript.height - 10) / Descript.lineHeight;
    if (visible == 0)
        return;
    maxTop = Descript.lines - visible;
    if (maxTop < 0)
        maxTop = 0;

    if (Descript.unk_c >= 1 && Descript.unk_c <= 4) {
        if (*Descript.position == NO_POSITION) {
            *Descript.position = 0;
        } else {
            if (*Descript.position > maxTop)
                *Descript.position = maxTop;
        }
        top = *Descript.position;
    } else {
        top = 0;
        if (Descript.unk_c == 0) {
            pages = (Descript.lines + visible - 1) / visible;
            if (*Descript.position == NO_POSITION)
                *Descript.position = pages - 1;
            else if (pages == 0 || *Descript.position + 1 > pages)
                *Descript.position = 0;
            top = *Descript.position * visible;
        }
    }

    if (nLanguage == 0) {
        chars = Descript.width / 12;
        threshold = chars;
    } else if (nLanguage == 1) {
        chars = Descript.width / 24;
        threshold = chars * 2;
    } else {
        threshold = 0;
        if (nLanguage >= 2 && nLanguage <= 5) {
            chars = Descript.width / 24;
            threshold = chars * 3;
        }
    }
    textX = x + textX;
    textY = y + textY;

    if (kind != 0) {
        if (kind == 1 || kind == STATS_DESCRIPTION) {
            if (visible < Descript.lines)
                DrawScrollBar(Descript.width + Descript.x + m_scale * 8, m_scale * 5 + Descript.y, Descript.height - m_scale * 10,
                              Descript.lines * Descript.lineHeight, Descript.lineHeight * visible, top * Descript.lineHeight);
        } else if (kind == 2) {
            if (visible < Descript.lines && Descript.border != 1)
                DrawScrollBar(Descript.width + Descript.x - 3, m_scale * 5 + Descript.y, Descript.height - m_scale * 10,
                              Descript.lines * Descript.lineHeight, Descript.lineHeight * visible, top * Descript.lineHeight);
            if (Descript.page != 0)
                sprintf(line, "%d/%d", *Descript.page + 1, Descript.nextSection);
            TextDraw_F(line, (Descript.width >> 1) + textX, textY + Descript.height + 3, 1, 10, m_scale, 1);
            WINE_DrawImage24(&I_Default24[41], textX + (Descript.width >> 1) - 44 - RelPos.values[0],
                             textY + Descript.height - RelPos.values[1], I_Default24[41].width / 2, I_Default24[41].height, 0, 0, 0,
                             32, getOffScreen());
            WINE_DrawImage24(&I_Default24[41], textX + (Descript.width >> 1) + 36 - RelPos.values[0],
                             textY + Descript.height - RelPos.values[1], I_Default24[41].width / 2, I_Default24[41].height,
                             I_Default24[41].width / 2, 0, 0, 32, getOffScreen());
        } else if (kind == 5) {
            if (visible < Descript.lines && Descript.border != 1)
                DrawScrollBar(Descript.width + Descript.x - 3, Descript.y + 5, Descript.height - 13, Descript.lines * Descript.lineHeight,
                              Descript.lineHeight * visible, top * Descript.lineHeight);
            if (Descript.nextSection >= 2) {
                sprintf(line, "%d/%d", GetMenuStateVal(2) + 1, Descript.nextSection);
                TextDraw_F(line, (Descript.width >> 1) + textX, textY + Descript.height - 1, 1, 10, m_scale, 1);
                WINE_DrawImage24(&I_Default24[41], textX + (Descript.width >> 1) - 44 - RelPos.values[0],
                                 textY + Descript.height - RelPos.values[1] - 3, I_Default24[41].width / 2, I_Default24[41].height,
                                 0, 0, 0, 32, getOffScreen());
                WINE_DrawImage24(&I_Default24[41], textX + (Descript.width >> 1) + 36 - RelPos.values[0],
                                 textY + Descript.height - RelPos.values[1] - 3, I_Default24[41].width / 2, I_Default24[41].height,
                                 I_Default24[41].width / 2, 0, 0, 32, getOffScreen());
            }
        }
    }

    if (Descript.border == 1) {
        DrawDescriptBox();
        return;
    }

    memset(line, 0, LINE_SIZE);
    memset(next, 0, LINE_SIZE);
    getDPtr(Descript.handle);   /* retail calls it twice and drops the first result */
    Descript.text = getDPtr(Descript.handle);
    pos = 0;
    lastLen = 0;
    lineWidth = 0;
    row = 0;
    len = 0;
    while (pos < str_len(getDPtr(Descript.handle), 1)) {
        memset(next, 0, LINE_SIZE);
        c = Descript.text[pos];
        if (c == '/' && Descript.text[pos + 1] == 'l' && Descript.text[pos + 2] == 's') {   /* "/ls": skill description */
            row += DrawSimpleSkillDescrib(textX + 5, textY + 5 + Descript.lineHeight * (row - top), row - top, visible,
                                          Descript.lineHeight, 0);
            pos += 7;
            n = 0;
        } else if (c == '/' && Descript.text[pos + 1] == 'o' && Descript.text[pos + 2] == 'k') {
            ExColor = 0x4f9f;
            if (frame % 20 / 10 == 0)
                TextDraw_F("[OK]", textX + 120, textY + 5 + Descript.lineHeight * (row - top), 1, Descript.outline, scale, 0);
            ExColor = 0;
            pos += 3;
            n = 0;
        } else if (c == '/' && Descript.text[pos + 1] == 'm' && Descript.text[pos + 2] == 'o') {
            TextDraw_F(MyHeader.phoneModel, textX + (Descript.width >> 1), textY + 5 + Descript.lineHeight * (row - top),
                       Descript.kind, Descript.outline, scale, 1);
            pos += 3;
            n = 0;
        } else if (c == '\r' && Descript.text[pos + 1] == '\n') {
            pos += 2;
            n = 0;
            len = FORCED_BREAK;
        } else if (c == '\\' && Descript.text[pos + 1] == '\\' && Descript.text[pos + 2] == 'n') {
            pos += 3;
            n = 0;
            len = FORCED_BREAK;
        } else if (c == '\\' && Descript.text[pos + 1] == 'n') {
            pos += 2;
            n = 0;
            len = FORCED_BREAK;
        } else if (nLanguage == 0 || nLanguage == 1) {
            next[0] = c;
            if (c > 160) {
                next[1] = Descript.text[pos + 1];
                pos += 2;
                n = 2;
            } else {
                pos += 1;
                n = 1;
            }
        } else {
            n = 0;
            if (nLanguage == 2 || nLanguage == 3) {
                if (c < 0x80) {
                    next[0] = c;
                    pos += 1;
                    n = 1;
                } else if (c >= 0xc0 && c < 0xe0 && IS_UTF8_TRAIL(Descript.text[pos + 1])) {
                    next[0] = c;
                    next[1] = Descript.text[pos + 1];
                    pos += 2;
                    n = 2;
                } else if (c >= 0xe0 && c < 0xf0 && IS_UTF8_TRAIL(Descript.text[pos + 1]) &&
                           IS_UTF8_TRAIL(Descript.text[pos + 2])) {
                    next[0] = c;
                    next[1] = Descript.text[pos + 1];
                    next[2] = Descript.text[pos + 2];
                    pos += 3;
                    n = 3;
                } else if (c >= 0xf0 && c < 0xf8 && IS_UTF8_TRAIL(Descript.text[pos + 1]) &&
                           IS_UTF8_TRAIL(Descript.text[pos + 2]) && IS_UTF8_TRAIL(Descript.text[pos + 3])) {
                    next[0] = c;
                    next[1] = Descript.text[pos + 1];
                    next[2] = Descript.text[pos + 2];
                    next[3] = Descript.text[pos + 3];
                    pos += 4;
                    n = 4;
                } else {
                    next[0] = c;
                    pos += 1;
                    n = 1;
                }
            }
        }

        if (len == FORCED_BREAK)
            goto newline;
        lineLen = strlen(line);
        if (lastLen != lineLen) {
            SystemOut(line, lineLen);
            if (strlen(line) > threshold) {
                breakWidth = lineWidth + str_width(next, scale);
                if (breakWidth + NextWord_width(Descript.text + pos + 1, scale) >= Descript.width) {
                    lastLen = lineLen;
                    goto newline;
                }
            }
        }
        goto keep;
consumeLineEnding:
        if (len != FORCED_BREAK)
            pos += 2;
        goto finishLine;
append:
        memcpy(line + len, next, n);
        lineWidth = str_width(line, scale);
        len += n;
    }

    if (len != 0 && row >= top && row < visible + top) {
        if (Descript.singleLine == 0)
            TextDraw_F(line, textX + 5, textY + 5 + (row - top) * Descript.lineHeight, Descript.kind, Descript.outline, scale, 0);
        else
            TextDraw_F(line, textX + (Descript.width >> 1), textY + 5 + (row - top) * Descript.lineHeight, Descript.kind,
                       Descript.outline, scale, 1);
    }
done:
    WINEsetGlobalColor(-1);
    globalfontcolor = -1;
    return;

    /*
     * The line break lives after the function's exit and jumps back into the scan loop at
     * `append`: retail lays the after-loop line and `done` out between the width check and the
     * line-break code, which a structured loop body does not reproduce (see the o24 report).
     */
newline:
    if (Descript.text[pos] == '\r' && Descript.text[pos + 1] == '\n')
        goto consumeLineEnding;
finishLine:
    if (next[0] == ' ' && pos != 0)
        n = 0;
    if (Descript.text[pos - 2] == '|') {
        line[len - 1] = 0;
        pos--;
        next[0] = '|';
        n = 1;
    }
    if (row >= top && row < visible + top) {
        /*
         * Both rows share one last-row test inside the rating tables' scope: with a test
         * per row retail's spill slots for visible + top and the star offset swap, and with the
         * test outside the scope the row advance moves up behind the range check.
         */
        if (kind != STATS_DESCRIPTION || row >= RATING_ROWS)
            goto plainLine;
        {
            int ratings[16] = { 10, 1, 6, 2, 7, 4, 10, 6, 5, 3, 5, 10, 1, 10, 2, 3 };
            char labels[RATING_ROWS][20] = { "Physical Attack: ", "Magic Attack: ", "Defense Power: ", "Attack Speed: " };

            for (i = 0; i < RATING_STARS; i++)
                WINE_DrawImage24alpha(&I_Default24[97], textX + 8 + str_width(labels[row], scale) - RelPos.values[0] + i * STAR_STEP,
                                      textY + 4 + (row - top) * Descript.lineHeight - RelPos.values[1], 23, 22, 0, 0, 0, 32, 255,
                                      getOffScreen());
            for (i = 0; i < ratings[GetMenuStateVal(1) * 4 + row] / 2; i++)
                WINE_DrawImage24alpha(&I_Default24[97], textX + 8 + str_width(labels[row], scale) - RelPos.values[0] + i * STAR_STEP,
                                      textY + 4 + (row - top) * Descript.lineHeight - RelPos.values[1], 23, 22, 46, 0, 0, 32,
                                      255, getOffScreen());
            if (ratings[GetMenuStateVal(1) * 4 + row] % 2 == 1)
                WINE_DrawImage24alpha(&I_Default24[97], textX + 8 + str_width(labels[row], scale) - RelPos.values[0] + i * STAR_STEP,
                                      textY + 4 + (row - top) * Descript.lineHeight - RelPos.values[1], 23, 22, 23, 0, 0, 32,
                                      255, getOffScreen());
            if (Descript.singleLine == 0)
                TextDraw_F(labels[row], textX + 5, textY + 5 + (row - top) * Descript.lineHeight, Descript.kind,
                           Descript.outline, scale, 0);
            else
                TextDraw_F(labels[row], textX + (Descript.width >> 1), textY + 5 + (row - top) * Descript.lineHeight, Descript.kind,
                           Descript.outline, scale, 1);
            goto lastRow;
plainLine:
            if (Descript.singleLine == 0)
                TextDraw_F(line, textX + 5, textY + 5 + (row - top) * Descript.lineHeight, Descript.kind, Descript.outline,
                           scale, 0);
            else
                TextDraw_F(line, textX + (Descript.width >> 1), textY + 5 + (row - top) * Descript.lineHeight, Descript.kind,
                           Descript.outline, scale, 1);
lastRow:
            if (row + 1 == top + visible)
                goto done;
        }
    }
    row++;
    memset(line, 0, LINE_SIZE);
    len = 0;
    goto append;
keep:   /* no line break: retail lays this shared store out after append */
    lastLen = lineLen;
    goto append;
}

/* ---- DrawUI 0x1ee14 ---- */
#include "../include/buff.h"
#include "../include/menu-state.h"
#include "../include/item-tables.h"
#include "../include/skill.h"
#include "../include/enemy-town.h"
#include "../include/dungeon.h"
#include "../include/graphics-state.h"
#include "../include/input-state.h"
#include "../include/options.h"
#include "../include/primitive.h"
#include "../include/entity.h"
#include "../include/player.h"
#include "../include/image.h"
#define PAD_MAIN 0x1          /* movement pad at touchPositions[6] */
#define PAD_MAIN_ALT 0x4000   /* movement pad at touchPositions[19] */
#define PAD_SECOND 0x2000     /* second pad at touchPositions[7] */
#define BUTTON_B 0x4          /* button at touchPositions[9] */
#define BUTTON_B_ALT 0x10000  /* button at touchPositions[21] */
#define BUTTON_A 0x2          /* button at touchPositions[8] */
#define BUTTON_A_ALT 0x8000   /* button at touchPositions[20] */
#define SHORTCUTS 0x8
#define BUTTON_SWAP 0x10
#define BUTTON_MENU 0x20
#define MINIMAP 0x40
#define BUTTON_MAP 0x80
#define STATUS 0x100
#define BUTTON_EXTRA 0x800
#define BUTTON_17 0x20000
#define BUTTON_18 0x40000

#define SHORTCUT_SLOTS 5
#define TOUCH_AREAS 19
#define BAR_WIDTH 154


/* The pad image shifts with the press of each direction: up, right, down, left. */
#define PAD_X(x) ((x) + DpadReaction[1] - DpadReaction[3])
#define PAD_Y(y) ((y) - DpadReaction[0] + DpadReaction[2])

extern Image24 I_TouchUI[51];
extern Image24 I_Default24[100];
extern Image24 I_Dungeon24[10];
extern Image24 I_SHORTCUT[10];
extern signed char DpadReaction[4];
extern int DpadPos[2];
extern signed char TouchAreaReaction[TOUCH_AREAS];
extern short TouchAreaEx[TOUCH_AREAS][4];
extern unsigned char SelectedShortCut;
extern unsigned char ShortCutState[10];
extern unsigned char Ani8[8];
extern unsigned char Ani12[12];
extern int frame;
extern int BuffUItempPos;

extern int GetMenuStateVal(int);
extern int GetDpadFuncVal(int);






extern void DrawCrackReck(int, int, int, int, int);
extern void DrawMiniMap(int, int, int, int);
extern void DrawDungeonMiniMap(int, int, int, int);
extern int DrawDigit(Image24 *, int, int, unsigned, int, int, int, int);
extern int DrawDigit24(Image24 *, int, int, unsigned, int, int, int, int);
extern void DrawUIBox24Width(Image24 *, int, int, int);
extern void DrawUIBox24(Image24 *, int, int, int, int, int);
extern int WINE_DIV_I(int, int);
extern int DrawEnemyTownUI(void);
extern int DrawDungeonUI(void);
extern void DrawBuff(int);
extern void DrawItemIcon(Image24 *, int, int, int);
extern void DrawCoolDigit(int, int, int, int);
extern int GetItemCount(unsigned, unsigned);
extern int getShortCutItemCoolTimekind(int);
extern void WINEsetVIew(int);
extern void FormalMessage2(const char *text, int unused, int color);

/* DrawUI 0x1ee14, 7220 bytes: the in-game touch HUD (pads, buttons, status panel, shortcuts). */
void DrawUI(void)
{
    int slide[8] = {-3, 50, 80, 95, 100, 90, 60, -3};
    int padSize;
    struct {
        Image24 *stickBase;
        Image24 *button;
        Image24 *stickGlow;
        Image24 *buttonA;
        Image24 *buttonALit;
        Image24 *padCenter;
        Image24 *padArrow;
        Image24 *buttonLit;
        Image24 *padArrowLit;
    } sprites;
    int y;
    int funcs;
    int x;
    int i;
    int alpha;

    if (MyOption.record.uiSide == 0) {
        sprites.padArrowLit = &I_TouchUI[37];
        sprites.buttonLit = &I_TouchUI[36];
        sprites.padArrow = &I_TouchUI[32];
        sprites.buttonALit = &I_TouchUI[5];
        sprites.buttonA = &I_TouchUI[4];
        sprites.stickGlow = &I_TouchUI[3];
        sprites.padCenter = &I_TouchUI[31];
        sprites.button = &I_TouchUI[2];
        sprites.stickBase = &I_TouchUI[0];
        padSize = 10;
    } else {
        sprites.padArrowLit = &I_TouchUI[49];
        sprites.buttonLit = &I_TouchUI[48];
        sprites.padArrow = &I_TouchUI[47];
        sprites.padCenter = &I_TouchUI[46];
        sprites.buttonALit = &I_TouchUI[45];
        sprites.buttonA = &I_TouchUI[44];
        sprites.stickGlow = &I_TouchUI[43];
        sprites.button = &I_TouchUI[42];
        sprites.stickBase = &I_TouchUI[41];
        padSize = 12;
    }

    BuffUItempPos = 0;
    for (i = 0; i < TOUCH_AREAS; i++) {
        if (TouchAreaReaction[i] != 0) {
            if (TouchAreaReaction[i] >> 4 == 1 && (TouchAreaReaction[i] & 15) < 3)
                TouchAreaReaction[i] += 3;
            if (TouchAreaReaction[i] >> 4 == 0 && (TouchAreaReaction[i] & 15) != 0)
                TouchAreaReaction[i]--;
        }
    }

    funcs = GetDpadFuncVal(GetMenuStateVal(0));
    if (funcs & (PAD_MAIN | PAD_MAIN_ALT)) {
        if (funcs & PAD_MAIN) {
            x = MyOption.record.touchPositions[6][0];
            y = MyOption.record.touchPositions[6][1];
        } else {
            x = MyOption.record.touchPositions[19][0];
            y = MyOption.record.touchPositions[19][1];
        }
        if (MyOption.record.padMode == 1) {
            WINE_DrawImage24Fastest(sprites.stickBase, x - sprites.stickBase->width / 2, y - sprites.stickBase->height / 2, getOffScreen());
            if (DpadPos[0] != 0 && DpadPos[1] != 0) {
                WINE_DrawImage24Effect(sprites.stickGlow, DpadPos[0] - sprites.stickGlow->width / 2, DpadPos[1] - sprites.stickGlow->height / 2,
                                       sprites.stickGlow->width, sprites.stickGlow->height, 0, 0, frame % 4, 32, &Blend[2][0][0],
                                       getOffScreen());
                WINE_DrawImage24Fastest(sprites.button, DpadPos[0] - sprites.button->width / 2, DpadPos[1] - sprites.button->height / 2,
                                        getOffScreen());
            }
        } else {
            WINE_DrawImage24Fastest(sprites.padArrow, PAD_X(x - sprites.padArrow->width / 2), PAD_Y(y - m_scale * 51 * padSize / 10),
                                    getOffScreen());
            alpha = (DpadReaction[0] & 15) * 65;
            if (alpha >= 255)
                WINE_DrawImage24Fastest(sprites.padArrowLit, PAD_X(x - sprites.padArrowLit->width / 2),
                                        PAD_Y(y - m_scale * 55 * padSize / 10 - DpadReaction[0]), getOffScreen());
            else if (alpha != 0)
                WINE_DrawImage24alpha(sprites.padArrowLit, PAD_X(x - sprites.padArrowLit->width / 2),
                                      PAD_Y(y - m_scale * 55 * padSize / 10 - DpadReaction[0]), sprites.padArrowLit->width,
                                      sprites.padArrowLit->height, 0, 0, 0, 32, alpha, getOffScreen());

            WINE_DrawImage24(sprites.padArrow, PAD_X(x + m_scale * 20 * padSize / 10), PAD_Y(y - sprites.padArrow->width / 2),
                             sprites.padArrow->width, sprites.padArrow->height, 0, 0, 1, 32, getOffScreen());
            alpha = (DpadReaction[1] & 15) * 65;
            if (alpha >= 255)
                WINE_DrawImage24(sprites.padArrowLit, PAD_X(x + m_scale * 15 * padSize / 10 + DpadReaction[1]),
                                 PAD_Y(y - sprites.padArrowLit->width / 2), sprites.padArrowLit->width, sprites.padArrowLit->height, 0, 0, 1,
                                 32, getOffScreen());
            else if (alpha != 0)
                WINE_DrawImage24alpha(sprites.padArrowLit, PAD_X(x + m_scale * 15 * padSize / 10 + DpadReaction[1]),
                                      PAD_Y(y - sprites.padArrowLit->width / 2), sprites.padArrowLit->width, sprites.padArrowLit->height, 0, 0,
                                      1, 32, alpha, getOffScreen());

            WINE_DrawImage24(sprites.padArrow, PAD_X(x - sprites.padArrow->width / 2), PAD_Y(y + m_scale * 19 * padSize / 10),
                             sprites.padArrow->width, sprites.padArrow->height, 0, 0, 2, 32, getOffScreen());
            alpha = (DpadReaction[2] & 15) * 65;
            if (alpha >= 255)
                WINE_DrawImage24(sprites.padArrowLit, PAD_X(x - sprites.padArrowLit->width / 2),
                                 PAD_Y(y + m_scale * 15 * padSize / 10 + DpadReaction[2]), sprites.padArrowLit->width,
                                 sprites.padArrowLit->height, 0, 0, 2, 32, getOffScreen());
            else if (alpha != 0)
                WINE_DrawImage24alpha(sprites.padArrowLit, PAD_X(x - sprites.padArrowLit->width / 2),
                                      PAD_Y(y + m_scale * 15 * padSize / 10 + DpadReaction[2]), sprites.padArrowLit->width,
                                      sprites.padArrowLit->height, 0, 0, 2, 32, alpha, getOffScreen());

            WINE_DrawImage24(sprites.padArrow, PAD_X(x - m_scale * 51 * padSize / 10), PAD_Y(y - sprites.padArrow->width / 2),
                             sprites.padArrow->width, sprites.padArrow->height, 0, 0, 3, DpadReaction[3] * 20 + 32, getOffScreen());
            alpha = (DpadReaction[3] & 15) * 65;
            if (alpha >= 255)
                WINE_DrawImage24(sprites.padArrowLit, PAD_X(x - m_scale * 55 * padSize / 10 - DpadReaction[3]),
                                 PAD_Y(y - sprites.padArrowLit->width / 2), sprites.padArrowLit->width, sprites.padArrowLit->height, 0, 0, 3,
                                 32, getOffScreen());
            else if (alpha != 0)
                WINE_DrawImage24alpha(sprites.padArrowLit, PAD_X(x - m_scale * 55 * padSize / 10 - DpadReaction[3]),
                                      PAD_Y(y - sprites.padArrowLit->width / 2), sprites.padArrowLit->width, sprites.padArrowLit->height, 0, 0,
                                      3, 32, alpha, getOffScreen());

            WINE_DrawImage24Fastest(sprites.padCenter, PAD_X(x - sprites.padCenter->width / 2), PAD_Y(y - sprites.padCenter->height / 2),
                                    getOffScreen());
            for (i = 0; i < 4; i++) {
                if (DpadReaction[i] != 0) {
                    if (DpadReaction[i] > 0 && DpadReaction[i] < 3)
                        DpadReaction[i]--;
                }
            }
        }
    }

    if (funcs & PAD_SECOND) {
        x = MyOption.record.touchPositions[7][0];
        y = MyOption.record.touchPositions[7][1];
        sprites.stickBase = &I_TouchUI[0];
        sprites.button = &I_TouchUI[2];
        sprites.stickGlow = &I_TouchUI[3];
        sprites.buttonA = &I_TouchUI[4];
        sprites.buttonALit = &I_TouchUI[5];
        sprites.padCenter = &I_TouchUI[31];
        sprites.padArrow = &I_TouchUI[32];
        sprites.buttonLit = &I_TouchUI[36];
        if (MyOption.record.padMode == 1) {
            WINE_DrawImage24Fastest(sprites.stickBase, x - sprites.stickBase->width / 2, y - sprites.stickBase->height / 2, getOffScreen());
            if (DpadPos[0] != 0 && DpadPos[1] != 0) {
                WINE_DrawImage24Effect(sprites.stickGlow, DpadPos[0] - sprites.stickGlow->width / 2, DpadPos[1] - sprites.stickGlow->height / 2,
                                       sprites.stickGlow->width, sprites.stickGlow->height, 0, 0, frame % 4, 32, &Blend[2][0][0],
                                       getOffScreen());
                WINE_DrawImage24Fastest(sprites.button, DpadPos[0] - sprites.button->width / 2, DpadPos[1] - sprites.button->height / 2,
                                        getOffScreen());
            }
        } else {
            WINE_DrawImage24Fastest(sprites.padCenter, PAD_X(x - sprites.padCenter->width / 2), PAD_Y(y - sprites.padCenter->height / 2),
                                    getOffScreen());
            WINE_DrawImage24Fastest(sprites.padArrow, PAD_X(x - sprites.padArrow->width / 2), PAD_Y(y - m_scale * 51), getOffScreen());
            if (DpadReaction[0] != 0)
                WINE_DrawImage24(sprites.padArrow, PAD_X(x - sprites.padArrow->width / 2), PAD_Y(y - m_scale * 51 - DpadReaction[0]),
                                 sprites.padArrow->width, sprites.padArrow->height, 0, 0, 0, DpadReaction[0] * 20, getOffScreen());
            WINE_DrawImage24(sprites.padArrow, PAD_X(x + m_scale * 12), PAD_Y(y - sprites.padArrow->width / 2), sprites.padArrow->width,
                             sprites.padArrow->height, 0, 0, 1, 32, getOffScreen());
            if (DpadReaction[1] != 0)
                WINE_DrawImage24(sprites.padArrow, PAD_X(x + m_scale * 12 + DpadReaction[1]), PAD_Y(y - sprites.padArrow->width / 2),
                                 sprites.padArrow->width, sprites.padArrow->height, 0, 0, 1, DpadReaction[1] * 20, getOffScreen());
            WINE_DrawImage24(sprites.padArrow, PAD_X(x - sprites.padArrow->width / 2), PAD_Y(y + m_scale * 20), sprites.padArrow->width,
                             sprites.padArrow->height, 0, 0, 2, 32, getOffScreen());
            if (DpadReaction[2] != 0)
                WINE_DrawImage24(sprites.padArrow, PAD_X(x - sprites.padArrow->width / 2), PAD_Y(y + m_scale * 20 + DpadReaction[2]),
                                 sprites.padArrow->width, sprites.padArrow->height, 0, 0, 2, DpadReaction[2] * 20, getOffScreen());
            WINE_DrawImage24(sprites.padArrow, PAD_X(x - m_scale * 43), PAD_Y(y - sprites.padArrow->width / 2), sprites.padArrow->width,
                             sprites.padArrow->height, 0, 0, 3, DpadReaction[3] * 20 + 32, getOffScreen());
            if (DpadReaction[3] != 0)
                WINE_DrawImage24(sprites.padArrow, PAD_X(x - m_scale * 43 - DpadReaction[3]), PAD_Y(y - sprites.padArrow->width / 2),
                                 sprites.padArrow->width, sprites.padArrow->height, 0, 0, 3, DpadReaction[3] * 20, getOffScreen());
            for (i = 0; i < 4; i++) {
                if (DpadReaction[i] != 0) {
                    if (DpadReaction[i] > 0 && DpadReaction[i] < 3)
                        DpadReaction[i]--;
                }
            }
        }
    }

    if (funcs & (BUTTON_B | BUTTON_B_ALT)) {
        if (funcs & BUTTON_B) {
            x = MyOption.record.touchPositions[9][0];
            y = MyOption.record.touchPositions[9][1];
        } else {
            x = MyOption.record.touchPositions[21][0];
            y = MyOption.record.touchPositions[21][1];
        }
        WINE_DrawImage24Fastest(&I_TouchUI[6], x - I_TouchUI[6].width / 2, y - I_TouchUI[6].height / 2, getOffScreen());
        DrawCrackReck(x, y, m_scale * 15, m_scale * 15, TouchAreaReaction[2] & 15);
    }

    if (funcs & (BUTTON_A | BUTTON_A_ALT)) {
        if (funcs & BUTTON_A) {
            x = MyOption.record.touchPositions[8][0];
            y = MyOption.record.touchPositions[8][1];
        } else {
            x = MyOption.record.touchPositions[20][0];
            y = MyOption.record.touchPositions[20][1];
        }
        WINE_DrawImage24Fastest(sprites.buttonA, x - sprites.buttonA->width / 2, y - sprites.buttonA->height / 2, getOffScreen());
        if (TouchAreaReaction[1] != 0) {
            alpha = (TouchAreaReaction[1] & 15) * 65;
            if (alpha >= 255)
                WINE_DrawImage24Fastest(sprites.buttonALit, x - sprites.buttonALit->width / 2, y - sprites.buttonALit->height / 2,
                                        getOffScreen());
            else
                WINE_DrawImage24alpha(sprites.buttonALit, x - sprites.buttonALit->width / 2, y - sprites.buttonALit->height / 2,
                                      sprites.buttonALit->width, sprites.buttonALit->height, 0, 0, 0, 32, alpha, getOffScreen());
        }
    }

    if (funcs & MINIMAP) {
        if (MyDungeon.active == 0 && Xion.record.minimapMode == 2)
            Xion.record.minimapMode = 1;
        if (Xion.record.minimapMode == 1 && GetMenuStateVal(0) == 2)
            DrawMiniMap(MyOption.record.touchPositions[14][0] - m_scale * 20,
                        MyOption.record.touchPositions[14][1] - m_scale * 20, I_TouchUI[9].width * 2,
                        I_TouchUI[9].height * 2);
        else if (Xion.record.minimapMode == 2 && GetMenuStateVal(0) == 2)
            DrawDungeonMiniMap(MyOption.record.touchPositions[14][0] - m_scale * 20,
                               MyOption.record.touchPositions[14][1] - m_scale * 20, I_TouchUI[9].width * 2,
                               I_TouchUI[9].height * 2);
        else {
            WINE_DrawImage24Fastest(&I_TouchUI[9], MyOption.record.touchPositions[14][0] - I_TouchUI[9].width / 2,
                                    MyOption.record.touchPositions[14][1] - I_TouchUI[9].height / 2, getOffScreen());
            DrawCrackReck(MyOption.record.touchPositions[14][0], MyOption.record.touchPositions[14][1], m_scale * 15,
                          m_scale * 15, TouchAreaReaction[10] & 15);
        }
    }

    if (funcs & BUTTON_MAP) {
        WINE_DrawImage24Fastest(&I_TouchUI[9], MyOption.record.touchPositions[15][0] - I_TouchUI[9].width / 2,
                                MyOption.record.touchPositions[15][1] - I_TouchUI[9].height / 2, getOffScreen());
        DrawCrackReck(MyOption.record.touchPositions[15][0], MyOption.record.touchPositions[15][1], m_scale * 15,
                      m_scale * 15, TouchAreaReaction[10] & 15);
    }

    if (funcs & BUTTON_18) {
        WINE_DrawImage24Fastest(&I_TouchUI[40], MyOption.record.touchPositions[17][0] - I_TouchUI[40].width / 2,
                                MyOption.record.touchPositions[17][1] - I_TouchUI[40].height / 2, getOffScreen());
        DrawCrackReck(MyOption.record.touchPositions[17][0], MyOption.record.touchPositions[17][1], m_scale * 15,
                      m_scale * 15, TouchAreaReaction[18] & 15);
    }

    if (funcs & BUTTON_17) {
        WINE_DrawImage24Fastest(&I_TouchUI[39], MyOption.record.touchPositions[16][0] - I_TouchUI[39].width / 2,
                                MyOption.record.touchPositions[16][1] - I_TouchUI[39].height / 2, getOffScreen());
        DrawCrackReck(MyOption.record.touchPositions[16][0], MyOption.record.touchPositions[16][1], m_scale * 12,
                      m_scale * 12, TouchAreaReaction[17] & 15);
    }

    if (funcs & BUTTON_MENU) {
        if (MyDungeon.active != 0)
            WINE_DrawImage24Fastest(&I_Dungeon24[7], MyOption.record.touchPositions[12][0] - I_Dungeon24[7].width / 2,
                                    MyOption.record.touchPositions[12][1] - I_Dungeon24[7].height / 2, getOffScreen());
        else
            WINE_DrawImage24Fastest(&I_TouchUI[8], MyOption.record.touchPositions[12][0] - I_TouchUI[8].width / 2,
                                    MyOption.record.touchPositions[12][1] - I_TouchUI[8].height / 2, getOffScreen());
        DrawCrackReck(MyOption.record.touchPositions[12][0], MyOption.record.touchPositions[12][1], m_scale * 15,
                      m_scale * 15, TouchAreaReaction[9] & 15);
    }

    if (funcs & BUTTON_EXTRA) {
        WINE_DrawImage24Fastest(&I_TouchUI[33], MyOption.record.touchPositions[18][0] - I_TouchUI[33].width / 2,
                                MyOption.record.touchPositions[18][1] - I_TouchUI[33].height / 2, getOffScreen());
        if (TouchAreaReaction[15] & 15)
            WINE_DrawImage24Fastest(&I_TouchUI[34], MyOption.record.touchPositions[18][0] - I_TouchUI[34].width / 2,
                                    MyOption.record.touchPositions[18][1] - I_TouchUI[34].height / 2, getOffScreen());
        DrawCrackReck(MyOption.record.touchPositions[18][0], MyOption.record.touchPositions[18][1], m_scale * 15,
                      m_scale * 15, TouchAreaReaction[15] & 15);
    }

    if (funcs & STATUS) {
        WINE_DrawImage24Fastest(&I_TouchUI[12], MyOption.record.touchPositions[10][0] + m_scale * 2,
                                MyOption.record.touchPositions[10][1] + m_scale * 2, getOffScreen());
        DrawDigit(&I_Default[13], MyOption.record.touchPositions[10][0] + m_scale * 24,
                  MyOption.record.touchPositions[10][1] + m_scale * 14, gEntity.entities[0].level, m_scale * 9 - 3, 10,
                  0, 1);
        DrawUIBox24Width(&I_TouchUI[17], MyOption.record.touchPositions[10][0] + m_scale * 44,
                         MyOption.record.touchPositions[10][1] + m_scale * 8, m_scale * 80);
        DrawUIBox24Width(&I_TouchUI[14], MyOption.record.touchPositions[10][0] + m_scale * 45 + 1,
                         MyOption.record.touchPositions[10][1] + m_scale * 9 + 1,
                         MIN(WINE_DIV_I(gEntity.entities[0].health * BAR_WIDTH, gEntity.entities[0].maximumHealth),
                             BAR_WIDTH));
        DrawDigit24(&I_Default24[28], MyOption.record.touchPositions[10][0] + m_scale * 119,
                    MyOption.record.touchPositions[10][1] + m_scale * 5, gEntity.entities[0].health, m_scale * 5, 10, 0,
                    2);
        DrawUIBox24Width(&I_TouchUI[17], MyOption.record.touchPositions[10][0] + m_scale * 39 + 1,
                         MyOption.record.touchPositions[10][1] + m_scale * 18, m_scale * 80);
        DrawUIBox24Width(&I_TouchUI[15], MyOption.record.touchPositions[10][0] + m_scale * 40 + 1,
                         MyOption.record.touchPositions[10][1] + m_scale * 19 + 1,
                         MIN(WINE_DIV_I(Xion.record.mana * BAR_WIDTH, Xion.record.maxMana), BAR_WIDTH));
        DrawDigit24(&I_Default24[28], MyOption.record.touchPositions[10][0] + m_scale * 114,
                    MyOption.record.touchPositions[10][1] + m_scale * 15, Xion.record.mana, m_scale * 5, 10, 0, 2);
        DrawUIBox24Width(&I_TouchUI[17], MyOption.record.touchPositions[10][0] + m_scale * 34 + 1,
                         MyOption.record.touchPositions[10][1] + m_scale * 28, m_scale * 80);
        DrawUIBox24Width(&I_TouchUI[16], MyOption.record.touchPositions[10][0] + m_scale * 35 + 1,
                         MyOption.record.touchPositions[10][1] + m_scale * 29 + 1,
                         MIN(WINE_DIV_I(Xion.record.levelExperience * BAR_WIDTH, Xion.record.nextLevelExperience),
                             BAR_WIDTH));
        DrawDigit24(&I_Default24[28], MyOption.record.touchPositions[10][0] + m_scale * 101,
                    MyOption.record.touchPositions[10][1] + m_scale * 25,
                    WINE_DIV_I(Xion.record.levelExperience * 100, Xion.record.nextLevelExperience), m_scale * 5, 10, 0,
                    2);
        WINE_DrawImage24(&I_Default24[29], MyOption.record.touchPositions[10][0] + m_scale * 102,
                         MyOption.record.touchPositions[10][1] + m_scale * 25, I_Default24[29].width / 2,
                         I_Default24[29].height, 0, 0, 0, 32, getOffScreen());
        if (Xion.record.attributePoints != 0)
            WINE_DrawImage(&I_Default[43], MyOption.record.touchPositions[10][0] + m_scale * 35,
                           MyOption.record.touchPositions[10][1] + m_scale * 36, I_Default[43].width / 2,
                           I_Default[43].height, 0, 0, 0, 255, Ani8[frame % 8] - 1, ClearVal, getOffScreen());
        if (Xion.record.skillPoints != 0)
            WINE_DrawImage(&I_Default[43], MyOption.record.touchPositions[10][0] + m_scale * 35 + 12,
                           MyOption.record.touchPositions[10][1] + m_scale * 36, I_Default[43].width / 2,
                           I_Default[43].height, I_Default[43].width / 2, 0, 0, 255, Ani8[frame % 8] - 1,
                           ClearVal, getOffScreen());
    }

    if (gEnemyTown.wave != 0xff && GetMenuStateVal(0) == 2)
        BuffUItempPos = DrawEnemyTownUI();
    if (MyDungeon.active != 0 && GetMenuStateVal(0) == 2)
        BuffUItempPos += DrawDungeonUI();
    if (funcs & BUTTON_MENU)
        DrawBuff(BuffUItempPos);

    if (funcs & BUTTON_SWAP) {
        WINE_DrawImage24Fastest(&I_TouchUI[7], MyOption.record.touchPositions[11][0] - I_TouchUI[7].width / 2,
                                MyOption.record.touchPositions[11][1] - I_TouchUI[7].height / 2, getOffScreen());
        DrawCrackReck(MyOption.record.touchPositions[11][0], MyOption.record.touchPositions[11][1], m_scale * 15,
                      m_scale * 15, TouchAreaReaction[8] & 15);
    }

    if (funcs & SHORTCUTS) {
        int page = SelectedShortCut & 1;

        for (i = 0; i < SHORTCUT_SLOTS; i++) {
            int number;
            int cool;

            if (SelectedShortCut >= 100) {
                int t = slide[(SelectedShortCut - 100) / 2 - 1];
                x = (MyOption.record.touchPositions[i][0] * (100 - t) + MyOption.record.touchPositions[11][0] * t) / 100;
                y = ((100 - t) * MyOption.record.touchPositions[i][1] + t * MyOption.record.touchPositions[11][1]) / 100;
            } else {
                x = MyOption.record.touchPositions[i][0];
                y = MyOption.record.touchPositions[i][1];
            }
            WINE_DrawImage24Fastest(sprites.button, x - sprites.button->width / 2 - 1, y - sprites.button->height / 2 - 1, getOffScreen());
            if (TouchAreaReaction[i + 3] != 0) {
                alpha = (TouchAreaReaction[i + 3] & 15) * 65;
                if (alpha >= 255)
                    WINE_DrawImage24Fastest(sprites.buttonLit, MyOption.record.touchPositions[i][0] - sprites.buttonLit->width / 2,
                                            MyOption.record.touchPositions[i][1] - sprites.buttonLit->height / 2,
                                            getOffScreen());
                else
                    WINE_DrawImage24alpha(sprites.buttonLit, MyOption.record.touchPositions[i][0] - sprites.buttonLit->width / 2,
                                          MyOption.record.touchPositions[i][1] - sprites.buttonLit->height / 2,
                                          sprites.buttonLit->width, sprites.buttonLit->height, 0, 0, 0, 32, alpha, getOffScreen());
            }
            if (ShortCutInfoKind[i + page * SHORTCUT_SLOTS] != 0) {
                DrawItemIcon(&I_SHORTCUT[i + page * SHORTCUT_SLOTS], x - m_scale * 10 - 1, y - 1 - m_scale * 10,
                             i + page * SHORTCUT_SLOTS + 100);
                if (ShortCutInfoKind[i + page * SHORTCUT_SLOTS] == 1) {
                    cool = pSkill.groups[ShortCutInfoNumber[i + page * SHORTCUT_SLOTS] / 50][ShortCutInfoNumber[i + page * SHORTCUT_SLOTS] % 50].cooldown;
                    if (cool != 0)
                        DrawCoolDigit(cool, x - 1 - m_scale * 10, y - 1 - m_scale * 10, 1);
                    if (pSkill.groups[ShortCutInfoNumber[i + page * SHORTCUT_SLOTS] / 50][ShortCutInfoNumber[i + page * SHORTCUT_SLOTS] % 50].cooldown == 2)
                        ShortCutState[i + page * SHORTCUT_SLOTS] = 20;
                } else if (ShortCutInfoKind[i + page * SHORTCUT_SLOTS] == 2) {
                    DrawDigit24(&I_Default24[28], m_scale * 21 + x - m_scale * 12, y + m_scale * 14 - m_scale * 12,
                                GetItemCount(32, ShortCutInfoNumber[i + page * SHORTCUT_SLOTS]), m_scale * 5, 10, 0, 2);
                    number = getShortCutItemCoolTimekind(i + page * SHORTCUT_SLOTS);
                    if (number >= 1 && number <= 4) {
                        cool = ItemCoolTime.records[number - 1].cooldown;
                        if (cool != 0)
                            DrawCoolDigit(cool, x - 1 - m_scale * 10, y - 1 - m_scale * 10, 1);
                        if (ItemCoolTime.records[number - 1].cooldown == 2)
                            ShortCutState[i + page * SHORTCUT_SLOTS] = 20;
                    }
                }
                if (ShortCutState[i + page * SHORTCUT_SLOTS] != 0) {
                    if (ShortCutState[i + page * SHORTCUT_SLOTS] <= 10) {
                        ShortCutState[i + page * SHORTCUT_SLOTS]--;
                        if (ShortCutState[i + page * SHORTCUT_SLOTS] < 8)
                            ShortCutState[i + page * SHORTCUT_SLOTS] = 0;
                    } else if (ShortCutState[i + page * SHORTCUT_SLOTS] <= 20) {
                        ShortCutState[i + page * SHORTCUT_SLOTS]--;
                        if (ShortCutState[i + page * SHORTCUT_SLOTS] < 16)
                            ShortCutState[i + page * SHORTCUT_SLOTS] = 0;
                    }
                }
            }
        }
        WINEsetVIew(0);
    }

    if (GetMenuStateVal(0) == 18 || GetMenuStateVal(0) == 19) {
        if (EditingUI == -1) {
            for (i = 0; i < TOUCH_AREAS; i++)
                DrawUIBox24alpha(&I_TouchUI[35], TouchAreaEx[i][0], TouchAreaEx[i][1],
                                 TouchAreaEx[i][2] - TouchAreaEx[i][0], TouchAreaEx[i][3] - TouchAreaEx[i][1],
                                 (Ani12[subframe % 12] + 10) * 4, 0);
            subframe++;
            if (subframe % 20 == 0)
                FormalMessage2("UI EDTING", 0, 5);
            else if (subframe % 20 == 10)
                FormalMessage2("UI EDTING", 0, 4);
        } else {
            DrawUIBox24(&I_TouchUI[35], TouchAreaEx[EditingUI][0], TouchAreaEx[EditingUI][1],
                        TouchAreaEx[EditingUI][2] - TouchAreaEx[EditingUI][0],
                        TouchAreaEx[EditingUI][3] - TouchAreaEx[EditingUI][1], 0);
        }
    }
}

/* ---- DrawCriticalNew 0x23bbc. */
#include "../include/graphics-state.h"

static __inline__ __attribute__((always_inline)) void spark(int lead,int corner,int x,int y) {
 unsigned count=Xion.record.criticalEffectFrames;
 int image=lead-count;
 if((unsigned)(image-49)<5) {
  int px,py,rotation;
  if(corner==0 || corner==3) px=x-I_Default[image].width+((int)count-8)*20;
  else px=x+(8-(int)count)*20;
  if(corner<2) py=y-I_Default[image].height;else py=y;
  if(corner==0)rotation=2;else if(corner==1)rotation=6;else if(corner==2)rotation=0;else rotation=4;
  WINE_DrawImageEffect(&I_Default[image],px,py,I_Default[image].width,I_Default[image].height,0,0,rotation,Blend[3],count*4,0,0,getOffScreen());
 }
}
void DrawCriticalNew(void) {
 int lights[8]={32,26,20,14,8,4,2,0};
 int x=(gEntity.entities[0].x-RelPos.values[0])*m_ScopeRate/100;
 int y=(gEntity.entities[0].y-RelPos.values[1])*m_ScopeRate/100;
 if(Xion.record.criticalEffectFrames==0)return;
 WINE_DrawImageEffect(&I_Default[46],ScreenSize.values[0]/2-I_Default[46].width-20,ScreenSize.values[1]/2-I_Default[46].height-40,I_Default[46].width,I_Default[46].height,0,0,2,Blend[3],lights[8-Xion.record.criticalEffectFrames],0,0,getOffScreen());
 WINE_DrawImageEffect(&I_Default[46],ScreenSize.values[0]/2+20,ScreenSize.values[1]/2-I_Default[46].height-40,I_Default[46].width,I_Default[46].height,0,0,6,Blend[3],lights[8-Xion.record.criticalEffectFrames],0,0,getOffScreen());
 WINE_DrawImageEffect(&I_Default[46],ScreenSize.values[0]/2+20,ScreenSize.values[1]/2+40,I_Default[46].width,I_Default[46].height,0,0,0,Blend[3],lights[8-Xion.record.criticalEffectFrames],0,0,getOffScreen());
 WINE_DrawImageEffect(&I_Default[46],ScreenSize.values[0]/2-I_Default[46].width-20,ScreenSize.values[1]/2+40,I_Default[46].width,I_Default[46].height,0,0,4,Blend[3],lights[8-Xion.record.criticalEffectFrames],0,0,getOffScreen());
 switch(gEntity.entities[0].facing) {
 case 0:spark(56,0,x,y);spark(57,1,x,y);break;
 case 1:spark(57,1,x,y);spark(56,2,x,y);break;
 case 2:spark(57,3,x,y);spark(56,2,x,y);break;
 case 3:spark(57,3,x,y);spark(56,0,x,y);break;
 }
 --Xion.record.criticalEffectFrames;
}
