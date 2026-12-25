#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/wine-drawing.h"
#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/language.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"
#include "../include/default-images.h"
#include "../include/player.h"
#include "../include/frame-buffer.h"

/* Same owner model as LoadTitleNameVal: ptitleval is a 12-byte allocation of 8-byte records. */
typedef struct {
    unsigned char kind;
    unsigned char unknown_0001;
    unsigned short value;
    unsigned char fields[4];
} TitleValue;

typedef struct {
    TitleValue *data;
    void *allocation;
    unsigned int byteSize;
} TitleAllocation;

extern TitleAllocation ptitleval;
extern unsigned char *pTitleStr;

enum {
    TITLE_ROWS = 7,
    TITLE_KINDS = 29
};

extern int GetHScreenSizeX(void), GetHScreenSizeY(void), GetMenuStateVal(int), GetMenuStateVal2(int);
extern int GetTitlenameIndex(unsigned title);
extern int getTitleNameLevel(unsigned title);
extern int GetPopup(void);
extern int str_width(const void *input, int scale);
extern void DrawUIBox24alpha(Image24 *, int, int, int, int, int, int);
extern void DrawUIBox24Width3(Image24 *, int, int, int, int);
extern void DrawSelectedTitleName(int, int, int, int);
extern void DrawScrollBar(int, int, int, int, int, int);
extern void TextDrawBold(char *, int, int, int, int, int);
extern void TextDraw_F(char *, int, int, int, int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);
extern void WINESetCursor(int, int, int);



extern void getItemOptionval(int, char *, int, int, int);
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned), *memset(void *, int, unsigned);
extern char *strcpy(char *, const char *);
extern int sprintf(char *, const char *, ...);
#endif

/* DrawTitleName 0x5f960, 1476 bytes: the title list (seven rows of title kinds) with its pager. */
void DrawTitleName(void)
{
    int cursor = GetMenuStateVal(3);
    int scroll = GetMenuStateVal2(3);
    int x = GetHScreenSizeX() - m_scale * 120;
    int y = GetHScreenSizeY() - m_scale * 120;
    int i;
    int kind;
    int first;
    int level;
    unsigned length;
    int offset;
    int rows;
    int stride;
    int contentBase;
    int start;
    unsigned char *entry;
    char name[256];
    char option[256];

    DrawUIBox24alpha(&I_Default24[10], x, y + m_scale * 8, m_scale * 250, m_scale * 230, 225, 0);
    DrawUIBox24Width3(&I_MainUI24[137], x + m_scale * 5, y + m_scale * 14, m_scale * 260, 20);
    TextDrawBold(ppStr.text + 488000, x + m_scale * 20 + RelPos.values[0], y + m_scale * 24 + RelPos.values[1], 0, m_scale, 0);
    DrawSelectedTitleName(x + m_scale * 20 + str_width(ppStr.text + 488000, m_scale) + 10, y + m_scale * 24, 0, 1);

    for (i = 0; i < TITLE_ROWS; i++) {
        DrawUIBox24Width3(&I_MainUI24[104], x + m_scale * 3, y + m_scale * 53 + i * 23 * m_scale, m_scale * 260, 20);
        WINE_DrawRectFix(x + m_scale * 8, y + m_scale * 59 + i * 23 * m_scale, m_scale * 10, m_scale * 10, 0xffff, 200, getOffScreen());
        kind = i + scroll;
        first = GetTitlenameIndex(kind);
        level = getTitleNameLevel(kind);
        if (nLanguage == 0) {
            entry = pTitleStr + (pTitleStr[(first + level - 1) * 4 + 1] + pTitleStr[(first + level - 1) * 4 + 2] * 256);
            length = entry[0] + entry[1] * 256;
            memset(name, 0, 256);
            memcpy(name, entry + 2, length);
        } else {
            memcpy(&rows, pTitleStr, 4);
            stride = (pTitleStr[4] + 1) * 4;
            contentBase = rows * stride + 5;
            memcpy(&length, pTitleStr + (first + level - 1) * stride + 9, 4);
            memcpy(&offset, pTitleStr + (first + level - 1) * stride + 5, 4);
            start = contentBase + offset;
            memset(name, 0, 256);
            memcpy(name, pTitleStr + start, length);
        }
        if (first == 0) {
            strcpy(TEMPchar.text, name);
        } else if (level == 0) {
            sprintf(TEMPchar.text, "%d.???", kind);
        } else {
            getItemOptionval(5, option, ptitleval.data[first + level - 1].fields[2], ptitleval.data[first + level - 1].fields[3], 15);
            sprintf(TEMPchar.text, "%d.|%02d%s| %s", kind, level > 7 ? 7 : level, name, option);
        }
        TextDraw_F(TEMPchar.text, x + m_scale * 21 + RelPos.values[0], y + m_scale * 58 + i * 23 * m_scale + RelPos.values[1], 1, 10, m_scale, 0);
        if (kind == Xion.record.selectedTitle)
            WINE_DrawImage24Fastest(&I_Default24[54], x + m_scale * 8, y + m_scale * 57 + i * 23 * m_scale, getOffScreen());
        if (i == cursor - scroll && GetPopup() == 0)
            WINESetCursor(x + m_scale * 15, y + m_scale * 65 + i * 23 * m_scale, 170);
        SetTouchArea(x + m_scale * 4, y + m_scale * 53 + i * 23 * m_scale, m_scale * 242, m_scale * 23, m_scale * 3, i + 7);
    }

    DrawScrollBar(x + m_scale * 244, y + m_scale * 55, m_scale * 155, 1050, 245, scroll * 35);
    WINE_DrawImage24(&I_Default24[41], x + m_scale * 100, y + m_scale * 215, I_Default24[41].width / 2, I_Default24[41].height, 0, 0, 0, 32, getOffScreen());
    WINE_DrawImage24(&I_Default24[41], x + m_scale * 150, y + m_scale * 215, I_Default24[41].width / 2, I_Default24[41].height, I_Default24[41].width / 2, 0, 0, 32, getOffScreen());
    SetTouchArea(x + m_scale * 84, y + m_scale * 215, m_scale * 40, m_scale * 20, m_scale * 3, 14);
    SetTouchArea(x + m_scale * 134, y + m_scale * 215, m_scale * 40, m_scale * 20, m_scale * 3, 15);
    SetTouchArea(x + m_scale * 190, y + m_scale * 215, m_scale * 40, m_scale * 20, m_scale * 3, 16);
    sprintf(TEMPchar.text, "%d/%d", cursor, TITLE_KINDS);
    TextDraw_F(TEMPchar.text, x + m_scale * 129 + RelPos.values[0], y + m_scale * 217 + RelPos.values[1], 1, 10, m_scale, 1);
    if (GetMenuStateVal(3) != 0)
        TextDrawBold(ppStr.text + 489000, x + m_scale * 230 + RelPos.values[0], y + m_scale * 220 + RelPos.values[1], 0xffff, m_scale, 2);
}
