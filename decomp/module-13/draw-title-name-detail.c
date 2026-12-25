#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/language.h"
#include "../include/menu-globals.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"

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

extern int GetHScreenSizeX(void), GetHScreenSizeY(void), GetMenuStateVal(int);
extern int GetTitlenameIndex(unsigned title);
extern int getTitleNameLevel(unsigned title);
extern void DrawUIBox24(Image24 *, int, int, int, int, int);
extern void DrawUIBox24alpha(Image24 *, int, int, int, int, int, int);
extern void TextDrawBold(char *, int, int, int, int, int);
extern void TextDraw_F(char *, int, int, int, int, int, int);
extern void SetTouchAreaNewEx(int, int, int, int, int, int);
extern void WINESetCursor(int, int, int);
extern void getItemOptionval(int, char *, int, int, int);
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned), *memset(void *, int, unsigned);
#endif

/* DrawTitleNameDetail: the list of titles of the selected title kind, with the effect of each one. */
void DrawTitleNameDetail(void) {
    char name[256];
    char option[256];
    int width = m_scale * 240;
    int x = GetHScreenSizeX() - (width >> 1);
    int y;
    int height;
    int count = 0;
    int kind, first, level;
    int i;
    unsigned length;
    int offset;
    int rows;
    int stride;
    int contentBase;
    int start;
    unsigned char *entry;

    GetHScreenSizeY();
    WINESetCursor(0, 0, 0);
    for (i = 0; i < TitleCount; i++)
        if (ptitleval.data[i].kind == GetMenuStateVal(3))
            count++;
    height = count * m_scale * 17 + 60;
    y = GetHScreenSizeY() - height / 2;
    DrawUIBox24(&I_Default24[10], x, y, width, height, 1);
    DrawUIBox24alpha(&I_Default24[10], x, y, width, height, 100, 1);
    TextDrawBold(ppStr.text + 490000, RelPos.values[0] + GetHScreenSizeX(), y + RelPos.values[1] + m_scale * 10, 0xffff,
                 m_scale, 1);
    kind = GetMenuStateVal(3);
    first = GetTitlenameIndex(kind);
    level = getTitleNameLevel(kind);
    SetTouchAreaNewEx(x + m_scale * 207, y - m_scale * 8, m_scale * 15, m_scale * 15, 0, 0);
    for (i = 0; i < count; i++) {
        if (nLanguage == 0) {
            entry = pTitleStr + (pTitleStr[(first + i) * 4 + 1] + pTitleStr[(first + i) * 4 + 2] * 256);
            length = entry[0] + entry[1] * 256;
            memset(name, 0, 256);
            memcpy(name, entry + 2, length);
        } else {
            memcpy(&rows, pTitleStr, 4);
            stride = (pTitleStr[4] + 1) * 4;
            contentBase = rows * stride + 5;
            memcpy(&length, pTitleStr + (i + first) * stride + 9, 4);
            memcpy(&offset, pTitleStr + (i + first) * stride + 5, 4);
            start = contentBase + offset;
            memset(name, 0, 256);
            memcpy(name, pTitleStr + start, length);
        }
        if (level <= i) {
            TextDraw_F(name, x + m_scale * 5 + RelPos.values[0], y + m_scale * 30 + i * 17 * m_scale + RelPos.values[1],
                       16, 10, m_scale, 0);
            getItemOptionval(5, option, ptitleval.data[first + i].fields[2], ptitleval.data[first + i].fields[3], 16);
        } else {
            TextDraw_F(name, x + m_scale * 5 + RelPos.values[0], y + m_scale * 30 + i * 17 * m_scale + RelPos.values[1],
                       i > 7 ? 7 : i, 10, m_scale, 0);
            getItemOptionval(5, option, ptitleval.data[first + i].fields[2], ptitleval.data[first + i].fields[3], 15);
        }
        TextDraw_F(option, x + m_scale * 107 + RelPos.values[0], y + m_scale * 30 + i * 17 * m_scale + RelPos.values[1],
                   1, 10, m_scale, 0);
    }
}
