#include "../include/options.h"
#include "../include/geometry.h"
#include "../include/graphics-globals.h"

/* Proposed header type (runtime-globals.h declares FM_getItem as unsigned char[]): one 104-byte
   formal-message entry. */
typedef struct FormalMessage {
    unsigned char unk_0;
    unsigned char timer; /* frames left; 40 = just posted */
    unsigned char unk_2;
    unsigned char color;
    char text[100];
} FormalMessage;
extern FormalMessage FM_getItem[];

extern int str_width(const void *input, int scale);
extern void FillOctagon(int, int, int, int, int, int, int, int);
extern void TextDraw_F(char *, int, int, int, int, int, int);

/* DrawFormalMessage2 0x18558, 480 bytes: draw the five formal-message banners, newest at the top. */
void DrawFormalMessage2(void) {
    unsigned char start = 0, i, row = 0, age;
    unsigned char j;
    int x, y;

    for (j = 5; j > 0; j--)
        if (FM_getItem[j - 1].timer > 37) {
            start = j - 1;
            break;
        }
    age = 40 - FM_getItem[start].timer;
    x = MyOption.record.touchPositions[13][0];
    y = MyOption.record.touchPositions[13][1] + m_scale * 80;
    i = start;
    do {
        if (FM_getItem[i].timer) {
            signed char shifts[3];
            shifts[0] = -20;
            shifts[1] = -6;
            shifts[2] = 1;
            int width = str_width(FM_getItem[i].text, m_scale) + m_scale * 14;
            unsigned char timer = FM_getItem[i].timer;
            int scale = m_scale, height, offset, motion, bx, by;
            switch (timer) {
            case 1: case 2: case 3: case 38: case 39: case 40:
                height = scale * 2;
                break;
            case 4: case 37:
                height = scale * 11;
                break;
            default:
                height = scale * 8;
            }
            offset = row * 18 * scale;
            if (i != start && age < 3) offset += scale * shifts[age];
            switch (timer) {
            case 1: case 40:
                motion = -40 * scale;
                break;
            case 2: case 39:
                motion = -10 * scale;
                break;
            case 3: case 38:
                motion = 10 * scale;
                break;
            default:
                motion = 5 * scale;
            }
            if (motion < 0) {
                width += motion;
                motion = 0;
            }
            bx = x + motion;
            by = y - offset;
            FillOctagon(bx + RelPos.values[0], by + RelPos.values[1] - (height >> 1), width, height, 0, 0, 0, 128);
            if ((unsigned)(FM_getItem[i].timer - 3) < 35)
                TextDraw_F(FM_getItem[i].text, bx + RelPos.values[0] + m_scale * 6, by + RelPos.values[1] + m_scale * -9,
                           FM_getItem[i].color, 9, m_scale, 0);
            FM_getItem[i].timer--;
            row++;
        }
        i++;
    } while (i != 5);
}
