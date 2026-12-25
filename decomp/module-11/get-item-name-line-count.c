#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/text.h"
#include "../include/entity.h"
#include "../include/item.h"
#include "../include/graphics-globals.h"

extern int GetLevelDes(Item *), str_width(char *, int);
extern void getPrefix(char *dest, unsigned prefix);
#ifndef C2R_PORT
extern void *memset(void *, int, unsigned);
extern char *strcpy(char *, const char *);
extern unsigned strlen(const char *);
extern int sprintf(char *, const char *, ...);
#endif

/* GetItemNameLineCount 0x49b40, 444 bytes */
/* Builds the item's display name in TEMPchar.text and returns the number of
 * extra lines it needs at `width`. Colour 13 = usable level, 7 = too high.
 * flag 2 measures the shop form against width - 15; flag 1 skips measuring. */
int GetItemNameLineCount(Item *item, int width, int count, int flag) {
    char text[256];
    int lines;
    int color;
    int length;

    if (!item) return 0;
    if (item->level <= gEntity.entities[0].level + GetLevelDes(item)) color = 13;
    else color = 7;
    memset(TEMPchar.text, 0, 255);
    memset(text, 0, 255);
    if (item->kind >= 32) {
        strcpy(TEMPchar.text, item->name);
    } else {
        if (item->strengthen + count) sprintf(text, "|01+%d| ", item->strengthen + count);
        if (item->prefix) {
            getPrefix(text + strlen(text), item->prefix);
            text[strlen(text)] = ' ';
            text[strlen(text)] = 0;
        }
        if (flag == 2) {
            if (item->prefix) {
                sprintf(TEMPchar.text, "|%02d%s|[|%02dLv%d|]", item->grade, item->name, color, item->level);
                length = str_width(TEMPchar.text, m_scale);
            } else if (item->strengthen) {
                sprintf(TEMPchar.text, "|01+%d| |%02d%s|[|%02dLv%d|]", item->strengthen + count, item->grade,
                        item->name, color, item->level);
                length = str_width(TEMPchar.text, m_scale);
            } else {
                sprintf(TEMPchar.text, "|%02d%s|[|%02dLv%d|]", item->grade, item->name, color, item->level);
                length = str_width(TEMPchar.text, m_scale);
            }
            lines = length / (width - 15);
            if (length % (width - 15) > 10) lines++;
            return lines - 1;
        }
        sprintf(TEMPchar.text, "%s|%02d%s|[|%02dLv%d|]", text, item->grade, item->name, color, item->level);
    }
    length = 0;
    if (flag != 1) length = str_width(TEMPchar.text, m_scale);
    lines = length / width;
    if (length % width > 0) lines++;
    return lines - 1;
}
