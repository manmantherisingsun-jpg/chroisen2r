#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/graphics-globals.h"
/* DrawJobName (0x17708), called by character and job selection panels. */

extern void getJobName(void *, unsigned, int, int);
extern int DrawAlphabet(unsigned, int, int, int);
#ifndef C2R_PORT
extern unsigned strlen(const char *);
extern void *memset(void *, int, unsigned);
#endif
/* DrawJobName 0x17708, 524 bytes */
void DrawJobName(unsigned job, int tier, int x, int y, int mode) {
    int widths[2] = {0, 0};
    unsigned char text[100];
    int i = 0;
    memset(text, 0, 100);
    getJobName(text, job, tier, 1);
    if (mode < 10) {
        for (; i < (int)strlen((char *)text); i++) {
            widths[0] += DrawAlphabet(text[i], x, y, 0);
        }
    }
    if (mode == 2) {
        x -= widths[0];
        for (i = 0; i < (int)strlen((char *)text); i++) {
            x += DrawAlphabet(text[i], x, y, 1);
        }
        return;
    }
    if (mode == 1) {
        x -= widths[0] / 2;
        for (i = 0; i < (int)strlen((char *)text); i++) {
            x += DrawAlphabet(text[i], x, y, 1);
        }
        return;
    }
    if (mode == 0) {
        for (i = 0; i < (int)strlen((char *)text); i++) {
            x += DrawAlphabet(text[i], x, y, 1);
        }
    } else if (mode == 10) {
        int length = strlen((char *)text);
        int lines = 0;
        int shift;
        int cursor = x;
        for (i = 0; i < length; i++) {
            if ((unsigned char)(text[i] - 65) < 26) {
                lines++;
            }
        }
        shift = lines * -6 - 6;
        for (i = 0; i < (int)strlen((char *)text); i++) {
            unsigned character = text[i];
            if (character - 65 < 26) {
                shift += 12;
                cursor = x;
            }
            cursor += DrawAlphabet(character, cursor, y + shift, 1);
        }
    } else if (mode == 11) {
        int line = -1;
        int cursor = x;
        int last;
        for (i = 0; i < (int)strlen((char *)text); i++) {
            unsigned char character = text[i];
            line += (unsigned char)(character - 65) < 26;
            widths[line] += DrawAlphabet(character, x, y, 0);
        }
        last = line;
        line = -1;
        for (i = 0; i < (int)strlen((char *)text); i++) {
            unsigned character = text[i];
            if (character - 65 < 26) {
                line++;
                cursor = 0;
            }
            cursor += DrawAlphabet(character, x - widths[line] / 2 + cursor,
                                   y + 12 * line * m_scale + last * -6 * m_scale, 1);
        }
    }
}
