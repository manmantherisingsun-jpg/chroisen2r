#include "../include/geometry.h"
#include "../include/touch-release.h"

/* SetTouchAreaRelease 0x84fa4, 84 bytes */
void SetTouchAreaRelease(short x, short y, short width, short height,
                         unsigned char padding, unsigned char index) {
    TouchAreaRelease[index].left = x - padding - RelPos.values[0];
    TouchAreaRelease[index].top = y - padding - RelPos.values[1];
    TouchAreaRelease[index].right = x + width + padding - RelPos.values[0];
    TouchAreaRelease[index].bottom = y + height + padding - RelPos.values[1];
}
