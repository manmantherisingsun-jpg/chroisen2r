#ifndef MATCHING_IMAGE_LAYOUT_H
#define MATCHING_IMAGE_LAYOUT_H

#include "image.h"

/* Image24 layout as int constants, for code that walks image records by address (16, 4, 8 and 10 on ARM). */
enum Image24Layout {
    IMAGE24_SIZE = sizeof(Image24),
    IMAGE24_PALETTE = __builtin_offsetof(Image24, palette),
    IMAGE24_WIDTH = __builtin_offsetof(Image24, width),
    IMAGE24_HEIGHT = __builtin_offsetof(Image24, height)
};

#endif
