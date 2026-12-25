#ifdef C2R_PORT
#include <stdio.h>
#endif

#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/graphics-globals.h"
#include "../include/item.h"



extern int StrengthenAtt(unsigned short, int), StrengthenDef(unsigned short, int), StrengthenVal(unsigned short, int);
#ifndef C2R_PORT
extern int sprintf(char *, const char *, ...);
#endif
extern void TextDraw_F(const char *, int, int, int, int, int, int);
/* DrawItemFirstOption 0x49e24, 460 bytes */
void DrawItemFirstOption(struct Item *item, int x, int y, int extra) {
    if (item) {
        unsigned kind = item->kind;
        if (kind - 1 < 12) {
            int low = StrengthenAtt(item->stats.values[ITEM_STAT_PRIMARY], item->strengthen + extra);
            int high = StrengthenAtt(item->stats.values[ITEM_STAT_SECONDARY], item->strengthen + extra);
            sprintf(TEMPchar.text, "%s %d~%d", ppStr.text + 0x57288, low, high);
        } else {
            if (kind - 13 < 14) {
                int value = StrengthenDef(item->stats.values[ITEM_STAT_PRIMARY], item->strengthen + extra);
                sprintf(TEMPchar.text, "%s %d", ppStr.text + 0x57670, value);
            } else if (kind == 27) {
                int value = StrengthenVal(item->stats.values[ITEM_STAT_PRIMARY], item->strengthen + extra);
                sprintf(TEMPchar.text, "%s+%d", ppStr.text + 0x57a58, value);
            } else if (kind == 28) {
                int value = StrengthenVal(item->stats.values[ITEM_STAT_PRIMARY], item->strengthen + extra);
                sprintf(TEMPchar.text, "%s+%d", ppStr.text + 0x57e40, value);
            } else if (kind == 29) {
                int value = StrengthenVal(item->stats.values[ITEM_STAT_PRIMARY], item->strengthen + extra);
                sprintf(TEMPchar.text, "%s+%d", ppStr.text + 0x58228, value);
            } else if (kind == 30) {
                int value = StrengthenVal(item->stats.values[ITEM_STAT_PRIMARY], item->strengthen + extra);
                sprintf(TEMPchar.text, "%s+%d", ppStr.text + 0x58610, value);
            } else {
                if (kind != 31) return;
                int value = StrengthenVal(item->stats.values[ITEM_STAT_PRIMARY], item->strengthen + extra);
                sprintf(TEMPchar.text, "%s+%d", ppStr.text + 0x589f8, value);
            }
        }
        TextDraw_F(TEMPchar.text, x + RelPos.values[0], y + RelPos.values[1], 1, 9, m_scale, 0);
    }
}
