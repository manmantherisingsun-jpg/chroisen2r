#include "../include/primitive.h"



struct png_filter_row_info {
    UInt width;
    UInt rowbytes;
    Byte color_type;
    Byte bit_depth;
    Byte channels;
    Byte pixel_depth;
};

/* png_read_filter_row 0x7d1d8, 254 bytes */
void png_read_filter_row(void *png, struct png_filter_row_info *info,
                         Byte *row, const Byte *previous, int filter) {
    (void)png;
    switch (filter) {
    case 0:
        break;
    case 1: {
        UInt bpp = (info->pixel_depth + 7) >> 3;
        UInt count = info->rowbytes;
        Byte *out = row + bpp;
        UInt i;
        for (i = bpp; i < count; ++i)
            out[i - bpp] += row[i - bpp];
        break;
    }
    case 2: {
        UInt count = info->rowbytes;
        UInt i;
        for (i = 0; i != count; ++i)
            row[i] += previous[i];
        break;
    }
    case 3: {
        UInt bpp = (info->pixel_depth + 7) >> 3;
        UInt count = info->rowbytes;
        count -= bpp;
        UInt i, j;
        Byte *out = row;
        const Byte *above = previous;
        for (i = 0; i != bpp; ++i)
            *out++ += *above++ >> 1;
        for (j = 0; j != count; ++j)
            out[j] += ((int)above[j] + row[j]) >> 1;
        break;
    }
    case 4: {
        UInt bpp = (info->pixel_depth + 7) >> 3;
        UInt count = info->rowbytes;
        count -= bpp;
        UInt i, j;
        Byte *out = row;
        const Byte *above = previous;
        for (i = 0; i != bpp; ++i)
            *out++ += *above++;
        for (j = 0; j != count; ++j) {
            int a = row[j];
            int b = above[j];
            int c = previous[j];
            int pa = b - c;
            int pb = a - c;
            int pc;
            int predictor;
            pa = pa < 0 ? -pa : pa;
            pb = pb < 0 ? -pb : pb;
            pc = (b - c) + (a - c);
            pc = pc < 0 ? -pc : pc;
            if (pa <= pb && pa <= pc) predictor = a;
            else if (pb <= pc) predictor = b;
            else predictor = c;
            out[j] += predictor;
        }
        break;
    }
    default:
        row[0] = 0;
        break;
    }
}
