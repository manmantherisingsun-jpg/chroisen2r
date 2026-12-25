#include "../include/graphics-globals.h"

extern int GetMagicGiveCount(const unsigned char *);
extern int TextDrawSentence(const unsigned char *, int, int, int, int, int, int, int, int, int, int, int);

/* GetItemDescriptLine 0x4b624, 192 bytes */
int GetItemDescriptLine(unsigned char *item, int y, int flag, int extra) {
    int lines;
    int *scale;
    if (item == 0) return 0;
    if (item[0x104] <= 31) {
        lines = item[0x10e] == 0 ? 3 : 5;
        if (*(unsigned short *)(item + 10)) lines++;
        if(extra) lines++;
        if (item[0x111] != 255) lines += 2;
        return lines + GetMagicGiveCount(item);
    }
    lines = 1;
    scale = &m_scale;
    if (flag == 0)
        lines = TextDrawSentence(item + 20, 0, 0, y - 28 * *scale, 15, 10, 10, 999, 255, 0, *scale, 0);
    return lines + TextDrawSentence(item + 60, 0, 0, y - 8 * *scale, 15, 10, 10, 999, 255, 0, *scale, 0) +
           (extra != 0);
}
