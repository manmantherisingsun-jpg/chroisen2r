#include "../include/port-integer.h"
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
extern intptr_t MC_knlAlloc(unsigned);
/* The allocator hands out integer handles; MC_knlFree takes a handle or a pointer. */
extern void MC_knlFree();
extern int inflateEnd(PngStream *);
extern int inflateReset(PngStream *);
extern void png_read_row(PngState *, Byte *, void *);
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned);
#endif
/* A run byte holds its length in the low seven bits; the high bit selects which of
   the two palette entries is transparent. */
/* Decode the single-image WMI stream, retaining indexed data when requested. */
int WMI_AlphaDecode(Byte *data, int unused, void **pixels, unsigned short **colors,
               unsigned short *width, unsigned short *height)
{
    int row, rows;
    int current;
    Byte runLength;
    int channels;
    unsigned imageWidth;
    Byte *indices, *dest;
    intptr_t handle;
    int used;
    unsigned short palette[256];
    Byte runs[1000];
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
    Make_PLTE(length, palette, &info_ptr->paletteCount, paletcount, 0);
    inwidth = png_ptr->cursor[0] + png_ptr->cursor[1] * 256;
    png_ptr->cursor += 2;
    inheight = png_ptr->cursor[0] + png_ptr->cursor[1] * 256;
    png_ptr->cursor += 2;
    *width = inwidth;
    *height = inheight;
    imageWidth = *width;
    png_ptr->width = imageWidth;
    png_ptr->height = *height;
    png_ptr->bitDepth = 8;
    png_ptr->interlaced = 0;
    png_ptr->colorType = 3;
    png_ptr->unk_f0 = 0;
    png_ptr->channels = 1;
    png_ptr->pixelDepth = 8;
    png_ptr->rowbytes = imageWidth;
    info_ptr->width = *width;
    info_ptr->height = *height;
    info_ptr->compression = 0;
    info_ptr->filter = 0;
    info_ptr->interlaced = 0;
    info_ptr->bitDepth = 8;
    info_ptr->colorType = 3;
    info_ptr->pixelDepth = 8;
    info_ptr->channels = 1;
    info_ptr->rowbytes = *width;
    png_ptr->idatSize = length;
    png_ptr->mode |= 4;
    pixel_depth = 8;
    channels = info_ptr->bitDepth >> 3;
    if (channels != 0)
        channels = (channels - 1) * 8;
    nshift = channels;
    row_pointers = (Byte *)MC_knlAlloc(info_ptr->rowbytes + 8);
    number_passes = 1;
    chan_offset = info_ptr->bitDepth >> 3;
    pixel_offset = info_ptr->pixelDepth >> 3;
    png_ptr->idatSize = png_get_uint_32(png_ptr->cursor);
    png_ptr->cursor += 4;
    handle = MC_knlAlloc(*width * *height);
    indices = (Byte *)handle;
    dest = indices;
    row = 0;
    do {
        png_read_row(png_ptr, row_pointers, 0);
        memcpy(dest, row_pointers, *width);
        dest += *width;
        row++;
    } while (row < (int)info_ptr->height);
    used = 0;
    /* The target returns without releasing the reader for larger palettes. */
    if (info_ptr->paletteCount > 2)
        return 0;
    current = indices[0];
    rows = *height;
    runLength = 0;
    for (row = 0; row < rows; row++) {
        int col;
        for (col = 0; col < *width; col++) {
            if (current == indices[col] && runLength < 127) {
                runLength++;
            } else {
                if (palette[1] == 0) {
                    if (current == 0)
                        runs[used++] = runLength + 128;
                    else
                        runs[used++] = runLength;
                } else if (current != 0) {
                    runs[used++] = runLength + 128;
                } else {
                    runs[used++] = runLength;
                }
                runLength = 1;
            }
            current = indices[col];
        }
        indices += *width;
    }
    if (palette[1] == 0) {
        if (current == 0)
            runs[used++] = runLength + 128;
        else
            runs[used++] = runLength;
    } else if (current != 0) {
        runs[used++] = runLength + 128;
    } else {
        runs[used++] = runLength;
    }
    *pixels = (void *)MC_knlAlloc(used);
    memcpy(*pixels, runs, used);
    *colors = 0;
    MC_knlFree(handle);
    MC_knlFree(png_ptr->allocation);
    MC_knlFree(png_ptr->previousRow);
    inflateEnd(&png_ptr->stream);
    MC_knlFree(png_ptr->inputBuffer);
    MC_knlFree(row_pointers);
    MC_knlFree(png_ptr);
    MC_knlFree(info_ptr);
    return 1;
}
