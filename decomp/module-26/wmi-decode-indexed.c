#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/primitive.h"
/* png_create_struct allocates 244-byte state and 40-byte info objects (include/png.h).
   Field offsets are corroborated by all three WMI decoders. */
#include "../include/png.h"
#ifndef C2R_PORT
_Static_assert(sizeof(PngState) == 244, "PNG state extent");
_Static_assert(sizeof(PngInfo) == 40, "PNG info extent");
_Static_assert(__builtin_offsetof(PngState, bitDepth) == 0xdb, "PNG bit depth");
_Static_assert(__builtin_offsetof(PngState, channels) == 0xde, "PNG channels");
_Static_assert(__builtin_offsetof(PngInfo, paletteCount) == 0x14, "PNG palette count");
#endif
extern PngState *png_ptr;
extern PngInfo *info_ptr;
extern Byte imgtype, paletcount, rawcount;
extern unsigned short compresswinsize, inwidth, inheight;
extern unsigned length, pixel_depth, nshift, number_passes, chan_offset, pixel_offset;
extern Byte *row_pointers;
extern PngState *png_create_read_struct(const char *, void *, void *, void *);
extern PngInfo *png_create_info_struct(PngState *);
extern unsigned png_get_uint_32(const Byte *);
extern void Make_PLTE(unsigned, unsigned short *, unsigned short *, int, int);
extern void *MC_knlAlloc(unsigned);
extern void MC_knlFree(void *);
extern int inflateEnd(PngStream *);
extern int inflateReset(PngStream *);
extern void png_read_row(PngState *, Byte *, void *);
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned);
#endif
#define ROW_BYTES(depth, width) ((depth) >= 8 ? (width) * ((depth) >> 3) : ((width) * (depth) + 7U) >> 3)

/* Decode a WMI bank into independent indexed images and a shared palette. */
int WMI_Decode_indexed(Byte *data, int unused, Byte *count, Byte ***pixels,
                       unsigned short **colors, unsigned char bank,
                       unsigned short **widths, unsigned short **heights)
{
    unsigned short palette[256];
    Byte depth;
    int shift;
    int image, row;
    Byte *dest;
    png_ptr = png_create_read_struct("1.2.24", 0, 0, 0);
    info_ptr = png_create_info_struct(png_ptr);
    png_ptr->cursor = data + 1;
    imgtype = data[0];
    compresswinsize = data[1] + data[2] * 256;
    png_ptr->cursor = data + 4;
    paletcount = data[3];
    png_ptr->cursor = data + 5;
    rawcount = data[4];
    length = png_get_uint_32(data + 5);
    png_ptr->cursor += 4;
    Make_PLTE(length, palette, &info_ptr->paletteCount, paletcount, bank);
    *count = rawcount;
    *widths = MC_knlAlloc(rawcount * 2);
    *heights = MC_knlAlloc(rawcount * 2);
    *pixels = MC_knlAlloc(rawcount * sizeof **pixels);
    *colors = MC_knlAlloc(info_ptr->paletteCount * 2);
    memcpy(*colors, palette, info_ptr->paletteCount * 2);
    png_ptr->bitDepth = 8;
    png_ptr->interlaced = 0;
    png_ptr->colorType = 3;
    png_ptr->unk_f0 = 0;
    png_ptr->channels = 1;
    info_ptr->channels = 1;
    info_ptr->bitDepth = 8;
    info_ptr->colorType = 3;
    info_ptr->compression = 0;
    info_ptr->filter = 0;
    info_ptr->interlaced = 0;
    for (image = 0; image < rawcount; image++) {
        inwidth = png_ptr->cursor[0] + png_ptr->cursor[1] * 256;
        png_ptr->cursor += 2;
        inheight = png_ptr->cursor[0] + png_ptr->cursor[1] * 256;
        png_ptr->cursor += 2;
        (*widths)[image] = inwidth;
        (*heights)[image] = inheight;
        if ((*widths)[image] * (*heights)[image] == 0) {
            (*pixels)[image] = 0;
        } else {
            png_ptr->width = inwidth;
            png_ptr->height = inheight;
            depth = png_ptr->bitDepth * png_ptr->channels;
            png_ptr->pixelDepth = depth;
            png_ptr->rowbytes = ROW_BYTES(depth, png_ptr->width);
            info_ptr->width = inwidth;
            info_ptr->height = inheight;
            depth = info_ptr->channels * info_ptr->bitDepth;
            info_ptr->pixelDepth = depth;
            info_ptr->rowbytes = ROW_BYTES(depth, (*widths)[image]);
            png_ptr->idatSize = length;
            png_ptr->mode |= 4;
            pixel_depth = 8;
            shift = info_ptr->bitDepth >> 3;
            if (shift != 0)
                shift = (shift - 1) * 8;
            nshift = shift;
            row_pointers = MC_knlAlloc(info_ptr->rowbytes + 8);
            number_passes = 1;
            chan_offset = info_ptr->bitDepth >> 3;
            pixel_offset = info_ptr->pixelDepth >> 3;
            png_ptr->idatSize = png_get_uint_32(png_ptr->cursor);
            png_ptr->cursor += 4;
            (*pixels)[image] = MC_knlAlloc((*widths)[image] * (*heights)[image]);
            dest = (*pixels)[image];
            row = 0;
            do {
                png_read_row(png_ptr, row_pointers, 0);
                memcpy(dest, row_pointers, (*widths)[image]);
                dest += (*widths)[image];
                row++;
            } while (row < (int)info_ptr->height);
            png_ptr->cursor += 4;
            png_ptr->rowNumber = 0;
            inflateReset(&png_ptr->stream);
            png_ptr->stream.avail_out = png_ptr->inputBufferSize;
            png_ptr->stream.next_out = png_ptr->inputBuffer;
            png_ptr->flags = 0;
            MC_knlFree(png_ptr->allocation);
            MC_knlFree(png_ptr->previousRow);
            MC_knlFree(row_pointers);
        }
    }
    MC_knlFree(png_ptr->inputBuffer);
    inflateEnd(&png_ptr->stream);
    MC_knlFree(png_ptr);
    MC_knlFree(info_ptr);
    return 1;
}
