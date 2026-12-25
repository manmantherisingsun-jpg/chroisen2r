#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/text.h"
#include "../include/entity.h"
#include "../include/graphics-globals.h"
#include "../include/item.h"





extern void getPrefix(char *, unsigned);
extern void TextDraw_F(char *, int, int, int, int, int, int);
extern int str_width(const void *input, int scale);
#ifndef C2R_PORT
extern void *memset(void *, int, unsigned);
extern int sprintf(char *, const char *, ...);
extern unsigned strlen(const char *);
#endif

/* DrawItemNameWithGold 0x49cfc, 296 bytes */
int DrawItemNameWithGold(struct Item *item, int x, int y, int color, int align, int upgradeDelta) {
    char text[256];
    int mode = 13;
    if ((int)item->level > (int)gEntity.entities[0].level) {
        mode = 7;
    }
    memset(TEMPchar.text, 0, 0xff);
    memset(text, 0, 0xff);
    if (item->kind >= 0x20) {
        sprintf(TEMPchar.text, "%s |03(%d Gold)|", item->name, item->signedPrice);
    } else {
        int suffix = item->strengthen + upgradeDelta;
        if (suffix != 0) {
            /* The original upgrade suffix repeats the gold shown after the item name. */
            sprintf(text, "|01+%d| |03%d Gold| ", suffix, item->signedPrice);
        }
        if (item->prefix != 0) {
            int n = strlen(text);
            getPrefix(text + n, item->prefix);
            n = strlen(text);
            text[n] = ' ';
            n = strlen(text);
            text[n] = 0;
        }
        sprintf(TEMPchar.text, "%s|%02d%s|[|%02dLv%d|] |03%d Gold|", text, item->grade,
                item->name, mode, item->level, item->signedPrice);
    }
    TextDraw_F(TEMPchar.text, x, y, 1, color, m_scale, align);
    return str_width(TEMPchar.text, m_scale);
}
