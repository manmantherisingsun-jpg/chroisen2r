#include "../include/wine-drawing.h"
/* DrawDigit24alpha (0x1654a), used by image-based numeric UI labels. */



/* DrawDigit24alpha 0x1654a, 296 bytes */
int DrawDigit24alpha(Image24 *image, int x, int y, unsigned value, int advance, int divisor,
    int count, int alpha, int mode) {
    unsigned number;
    int remaining;
    int total;
    if (!count) {
        number = value;
        while (number) {
            number /= 10;
            count++;
        }
        if (!count) count = 1;
    }
    if (mode == 1) x += count * advance / 2;
    else if (!mode) x += count * advance;
    if (!value) {
        unsigned short cell_width = image->width / divisor;
        WINE_DrawImage24alpha(image, x - advance, y, cell_width, image->height, 0, 0, 0, 32, alpha, getOffScreen());
    }
    total = count * advance;
    remaining = count;
    do {
        WINE_DrawImage24alpha(image, x - (unsigned char)(count + 1 - remaining) * advance,
            y, (unsigned short)(image->width / divisor), image->height,
            (unsigned short)((image->width * (value % 10)) / (unsigned)divisor),
            0, 0, 32, alpha, getOffScreen());
        value /= 10;
        remaining--;
    } while (remaining);
    return total;
}
