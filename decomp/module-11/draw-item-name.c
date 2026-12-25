#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/text.h"
#include "../include/entity.h"
#include "../include/graphics-globals.h"
#include "../include/item.h"

extern int GetLevelDes(struct Item *);
extern void getPrefix(char *dest, unsigned prefix);
extern void TextDraw_F(char *, int, int, int, int, int, int);
extern int TextDrawSentence(char *, int, int, int, int, int, int, int, int, int, int, int);
extern void TextDrawSlice(char *, int, int, int, int, int, int, int);
extern int str_width(const void *input, int scale);
#ifndef C2R_PORT
extern void *memset(void *, int, unsigned);
extern int sprintf(char *, const char *, ...);
extern char *strcpy(char *, const char *);
extern unsigned strlen(const char *);
#endif

/* DrawItemName 0x4985c, 740 bytes */
int DrawItemName(struct Item *item, int x, int y, int width, int color, int align, int upgradeDelta,
                 int lineHeight, int style)
{
    char text[256];
    int mode;
    int lines;
    int n;

    if (item == 0) {
        return 0;
    }
    if (item->level <= gEntity.entities[0].level + GetLevelDes(item)) {
        mode = 13;
    } else {
        mode = 7;
    }
    memset(TEMPchar.text, 0, 0xff);
    memset(text, 0, 0xff);
    if (item->kind >= 0x20) {
        strcpy(TEMPchar.text, item->name);
    } else {
        if (item->strengthen + upgradeDelta != 0) {
            sprintf(text, "|01+%d| ", item->strengthen + upgradeDelta);
        }
        if (item->prefix != 0) {
            n = strlen(text);
            getPrefix(text + n, item->prefix);
            n = strlen(text);
            text[n] = ' ';
            n = strlen(text);
            text[n] = 0;
        }
        if (style == 2) {
            if (item->prefix != 0) {
                TextDraw_F(text, x, y, 1, color, m_scale, align);
                sprintf(TEMPchar.text, "|%02d%s|[|%02dLv%d|]", item->grade, item->name, mode,
                        item->level);
                lines = TextDrawSentence(TEMPchar.text, x, y + lineHeight, width, 0x19, 1, color,
                                         style, 0xff, 0xff, m_scale, align);
                return lines + 1;
            }
            if (item->strengthen != 0) {
                sprintf(TEMPchar.text, "|01+%d| |%02d%s|[|%02dLv%d|]",
                        item->strengthen + upgradeDelta, item->grade, item->name, mode,
                        item->level);
                return TextDrawSentence(TEMPchar.text, x, y, width, 0x19, 1, color, style, 0xff,
                                        0xff, m_scale, align);
            }
            sprintf(TEMPchar.text, "|%02d%s|[|%02dLv%d|]", item->grade, item->name, mode,
                    item->level);
            return TextDrawSentence(TEMPchar.text, x, y, width, 0x19, 1, color, style, 0xff,
                                    0xff, m_scale, align);
        }
        sprintf(TEMPchar.text, "%s|%02d%s|[|%02dLv%d|]", text, item->grade, item->name, mode,
                item->level);
    }
    if (style != 1) {
        if (style == 3) {
            TextDrawSlice(TEMPchar.text, x, y, width, item->grade, color, m_scale, align);
        } else if (style == 4) {
            if (str_width(TEMPchar.text, m_scale) > width) {
                TextDrawSentence(TEMPchar.text, x, y - 12, width, 0x16, item->grade, color, 2,
                                 0xff, 0xff, m_scale, align);
            } else {
                TextDrawSentence(TEMPchar.text, x, y, width, 0x16, item->grade, color, 2, 0xff,
                                 0xff, m_scale, align);
            }
        } else if (item->kind >= 0x20) {
            TextDrawSentence(TEMPchar.text, x, y, width, 0x19, item->grade, color, 2, 0xff, 0xff,
                             m_scale, align);
        } else {
            TextDrawSentence(TEMPchar.text, x, y, width, 0x19, 1, color, 2, 0xff, 0xff, m_scale,
                             align);
        }
    }
    return str_width(TEMPchar.text, m_scale);
}
