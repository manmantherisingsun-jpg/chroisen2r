#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/primitive.h"
#include "../include/geometry.h"
#include "../include/graphics-globals.h"
#include "../include/graphics-state.h"
#include "../include/image.h"
#include "../include/language.h"

enum {
    LINE_SIZE = 255,
    FORCED_BREAK = 10000    /* line length marker set by "\r\n" (as in DrawDescript) */
};

#define IS_UTF8_TRAIL(b) ((unsigned char)(b) >= 0x80 && (unsigned char)(b) < 0xc0)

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

extern DescriptionState Descript;
extern Image24 I_Default24[100];
extern int nAgreeScrollLine[400];   /* 0x4c1f40, 1600 bytes: first text position of each scroll row */

extern void DrawUIBox24alpha(Image24 *, int, int, int, int, int, int);
extern void DrawScrollBar(int, int, int, int, int, int);
extern void DrawDescriptBox(void);
extern unsigned char *getDPtr(uintptr_t);
extern int str_len(unsigned char *, int);
extern int str_widthA(const char *, int, int);
extern int NextWord_width(unsigned char *, int);
extern void TextDraw_F(const char *, int, int, int, int, int, int);
extern void WINEsetGlobalColor(int);
#ifndef C2R_PORT
extern void *memset(void *, int, unsigned);
extern void *memcpy(void *, const void *, unsigned);
extern unsigned strlen(const char *);
extern int sprintf(char *, const char *, ...);
#endif

/* DrawDescriptA 0x1e46c, 1356 bytes: the agreement text panel, scrolled through nAgreeScrollLine. */
void DrawDescriptA(unsigned kind, int mode, int delta)
{
    int x = Descript.x;
    int textX = RelPos.values[0];
    int y = Descript.y;
    int textY = RelPos.values[1];
    int scroll = *Descript.position;
    unsigned char visible;
    int first;
    int maxTop;
    int n;
    int length;
    int threshold;
    unsigned short chars;
    unsigned short pos;
    unsigned short used;
    unsigned short top;
    unsigned short start;
    unsigned short row;
    unsigned char c;
    char line[LINE_SIZE];
    char next[LINE_SIZE];
    char joined[256];

    DrawUIBox24alpha(&I_Default24[10], x - m_scale * 12, y - m_scale * 29, Descript.width + m_scale * 32,
                     Descript.height + m_scale * 69, 208, 2);
    DrawUIBox24alpha(&I_Default24[10], Descript.x - m_scale * 6, Descript.y - m_scale * 2, Descript.width + m_scale * 20,
                     Descript.height, 208, 2);
    if (Descript.lineHeight == 0)
        return;
    Descript.unk_c = kind % 10;
    visible = (Descript.height - 10) / Descript.lineHeight;
    if (visible == 0)
        return;
    first = scroll + delta;
    if (first < 0) {
        first = 0;
    } else {
        maxTop = Descript.lines - visible;
        if (first > maxTop)
            first = maxTop;
    }
    if (visible < Descript.lines)
        DrawScrollBar(Descript.width + Descript.x + m_scale * 8, m_scale * 5 + Descript.y, Descript.height - m_scale * 10,
                      Descript.lines * Descript.lineHeight, visible * Descript.lineHeight,
                      (unsigned short)first * Descript.lineHeight);

    if (Descript.border == 1) {
        DrawDescriptBox();
        return;
    }

    memset(line, 0, LINE_SIZE);
    memset(next, 0, LINE_SIZE);
    getDPtr(Descript.handle);   /* retail calls it twice and drops the first result */
    Descript.text = getDPtr(Descript.handle);
    top = first;
    pos = nAgreeScrollLine[top];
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
    start = first;
    length = str_len(getDPtr(Descript.handle), 1);
    used = 0;
    row = start;

    while (pos < length) {
        memset(next, 0, LINE_SIZE);
        c = Descript.text[pos];
        if (c == '\r' && Descript.text[pos + 1] == '\n') {
            pos += 2;
            n = 0;
            used = FORCED_BREAK;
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
                    next[0] = Descript.text[pos++];
                    n = 1;
                } else if (c >= 0xc0 && c < 0xe0 && IS_UTF8_TRAIL(Descript.text[pos + 1])) {
                    next[0] = Descript.text[pos++];
                    next[1] = Descript.text[pos++];
                    n = 2;
                } else if (c >= 0xe0 && c < 0xf0 && IS_UTF8_TRAIL(Descript.text[pos + 1]) &&
                           IS_UTF8_TRAIL(Descript.text[pos + 2])) {
                    next[0] = Descript.text[pos++];
                    next[1] = Descript.text[pos++];
                    next[2] = Descript.text[pos++];
                    n = 3;
                } else if (c >= 0xf0 && c < 0xf8 && IS_UTF8_TRAIL(Descript.text[pos + 1]) &&
                           IS_UTF8_TRAIL(Descript.text[pos + 2]) && IS_UTF8_TRAIL(Descript.text[pos + 3])) {
                    next[0] = Descript.text[pos++];
                    next[1] = Descript.text[pos++];
                    next[2] = Descript.text[pos++];
                    next[3] = Descript.text[pos++];
                    n = 4;
                } else {
                    next[0] = Descript.text[pos++];
                    n = 1;
                }
            }
        }
        sprintf(joined, "%s%s", line, next);
        if (used == FORCED_BREAK)
            goto newline;
        if (strlen(joined) > threshold) {
            if (str_widthA(joined, 1, 1) + NextWord_width(&Descript.text[pos + 1], 1) >= Descript.width - 16)
                goto newline;
        }
        goto append;

newline:
        if (Descript.text[pos] == '\r' && Descript.text[pos + 1] == '\n' && used != FORCED_BREAK)
            pos += 2;
        if (next[0] == ' ' && pos != 0)
            n = 0;
        if (row >= start && row < visible + top) {
            if (Descript.singleLine == 0)
                TextDraw_F(line, textX + 5, textY + 5 + Descript.lineHeight * (row - top), Descript.kind, Descript.outline, 1, 0);
            else
                TextDraw_F(line, textX + (Descript.width >> 1), textY + 5 + Descript.lineHeight * (row - top), Descript.kind,
                           Descript.outline, 1, 1);
            if (row + 1 == top + visible) {
                WINEsetGlobalColor(-1);
                globalfontcolor = -1;
                return;
            }
        }
        row++;
        memset(line, 0, LINE_SIZE);
        used = 0;
append:
        memcpy(line + used, next, n);
        used += n;
    }

    if (used != 0 && row >= start && row < visible + top) {
        if (Descript.singleLine == 0)
            TextDraw_F(line, textX + 5, textY + 5 + Descript.lineHeight * (row - top), Descript.kind, Descript.outline, 1, 0);
        else
            TextDraw_F(line, textX + (Descript.width >> 1), textY + 5 + Descript.lineHeight * (row - top), Descript.kind,
                       Descript.outline, 1, 1);
    }
    WINEsetGlobalColor(-1);
    globalfontcolor = -1;
}
