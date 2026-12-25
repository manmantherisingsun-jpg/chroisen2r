#include "../include/image.h"
#include "../include/port-integer.h"
#include "../include/png.h"
extern unsigned crc32(unsigned, const void *, unsigned);
extern int __aeabi_idiv(int, int);
extern void DrawUIBox24HeightAlpha(intptr_t, int, int, int, int);
extern void DrawUIBox24Height(intptr_t, int, int, int);



/* png_calculate_crc 0x7d10a, 44 bytes */
void png_calculate_crc(PngState *png, const void *ptr, unsigned len) {
    unsigned char name = png->chunkName[0];
    if (name & 0x20) {
        if ((png->flags & 0x300u) == 0x300u) return;
    } else if (png->flags & 0x800u)
        return;
    png->crc = crc32(png->crc, ptr, len);
}

/* DrawScrollBar 0x7160c, 88 bytes */
void DrawScrollBar(int x, int y, int track, int total, int window, int position) {
    int span;
    int along = track;
    along *= position;
    int thumb = __aeabi_idiv(along, total);
    along = track;
    along *= window;
    span = __aeabi_idiv(along, total);
    intptr_t box = (intptr_t)&I_Default24[30];
    DrawUIBox24HeightAlpha(box, x, y, track, 100);
    DrawUIBox24Height(box, x, y + thumb, span);
}

/* getCrossArea 0x85320, 116 bytes */
int getCrossArea(int x, int y, int left, int top, int right, int bottom) {
    int min_x = right <= left ? right : left;
    int min_y = bottom <= top ? bottom : top;
    int max_x = right >= left ? right : left;
    int max_y = bottom >= top ? bottom : top;
    int first = x * (max_y - min_y) + y * (min_x - max_x);
    int diagonal = min_x * max_y - max_x * min_y;
    int direction = first >= diagonal ? 0 : 2;
    int second = x * (max_y - min_y) + y * (max_x - min_x);
    diagonal = max_x * max_y - min_x * min_y;
    if (second < diagonal) direction++;
    else if (direction == 0) return 1;
    return direction == 1 ? 0 : direction;
}
