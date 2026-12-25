#include "../include/port-integer.h"
/* png_read_palette (0x45530), substitutes the ten requested RGB palette colors
   (before/after are ten packed RGB triples each). */
extern unsigned char *getDPtr(uintptr_t);
void png_read_palette(unsigned handle, int offset, int count,
                      const unsigned char *before, const unsigned char *after) {
    int index;
    int color;
    unsigned char blue;
    unsigned char green;
    unsigned char red;
    unsigned char *entry;
    unsigned char *data;
    data = getDPtr(handle);
    offset += 8;
    for (index = 0; index < count; index++) {
        entry = data + offset;
        red = entry[0];
        green = entry[1];
        blue = entry[2];
        data = getDPtr(handle);
        /* A replacement can match a later source color, so keep scanning. */
        for (color = 0; color < 10; color++) {
            if (before[color * 3] == red && before[color * 3 + 1] == green && before[color * 3 + 2] == blue) {
                red = after[color * 3];
                green = after[color * 3 + 1];
                blue = after[color * 3 + 2];
                entry = data + offset;
                entry[1] = green;
                entry[0] = red;
                entry[2] = blue;
                data = getDPtr(handle);
            }
        }
        offset += 3;
    }
}
