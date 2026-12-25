#include "../include/options.h"
#include "../include/graphics-globals.h"
/* Reusing mode for the lower bound preserves its argument-register lifetime. */



#define EDIT_PAIR(offset) \
    x = MyOption.signedHalves[(offset) / 2] - dx; \
    MyOption.signedHalves[(offset) / 2] = minimum < x ? x : minimum; \
    y = MyOption.signedHalves[(offset) / 2 + 1] - dy; \
    MyOption.signedHalves[(offset) / 2 + 1] = minimum < y ? y : minimum; \
    break

/* EditTouchAreaEx 0x85038, 744 bytes */
void EditTouchAreaEx(unsigned id, int dx, int dy, int mode)
{
    int x, y, minimum;
    if (mode != 1)
        mode = 0;
    else
        mode = -100;
    minimum = mode;
    switch (id) {
    case 0: EDIT_PAIR(0x18);
    case 1: EDIT_PAIR(0x20);
    case 2: EDIT_PAIR(0x24);
    case 3: EDIT_PAIR(0x00);
    case 4: EDIT_PAIR(0x04);
    case 5: EDIT_PAIR(0x08);
    case 6: EDIT_PAIR(0x0c);
    case 7: EDIT_PAIR(0x10);
    case 8: EDIT_PAIR(0x2c);
    case 9: EDIT_PAIR(0x30);
    case 10:
        minimum += m_scale * 15;
        EDIT_PAIR(0x38);
    case 11: EDIT_PAIR(0x28);
    case 12: EDIT_PAIR(0x34);
    case 13: EDIT_PAIR(0x14);
    case 14: EDIT_PAIR(0x1c);
    case 15: EDIT_PAIR(0x48);
    case 17: EDIT_PAIR(0x40);
    }
}

#undef EDIT_PAIR
