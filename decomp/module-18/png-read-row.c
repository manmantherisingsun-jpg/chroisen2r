#include "../include/primitive.h"
#include "../include/png.h"
/* png_read_row (0x7d680): original-informed ARM32 PNG reader prefix. */



extern void png_read_start_row(PngState *);
extern int png_crc_finish(PngState *, UInt);
extern void png_read_data(PngState *, Byte *, UInt);
extern UInt png_get_uint_31(PngState *, const Byte *);
extern void png_crc_read(PngState *, Byte *, UInt);
extern int inflate(PngStream *, int);
extern void png_read_filter_row(PngState *,
                                PngRowInfo *, Byte *,
                                const Byte *, int);
extern void png_memcpy_check(PngState *, Byte *, const Byte *, UInt);
extern void png_do_read_transformations(PngState *);
extern void png_combine_row(PngState *, Byte *, int);
extern void png_read_finish_row(PngState *);

/* png_read_row 0x7d680, 350 bytes */
void png_read_row(PngState *png, Byte *row, Byte *display_row) {
    Byte chunk_length[4];
    UInt available;
    UInt width;
    Byte pixel_depth;
    int status;

    if (png == 0)
        return;
    if ((png->flags & 0x40) == 0)
        png_read_start_row(png);
    png->stream.next_out = png->row;
    png->stream.avail_out = png->inputRowBytes;
    do {
        if (png->stream.avail_in == 0) {
            while (png->idatSize == 0) {
                png_crc_finish(png, 0);
                png_read_data(png, chunk_length, 4);
                png->idatSize = png_get_uint_31(png, chunk_length);
            }
            available = png->idatSize;
            png->stream.avail_in = png->inputBufferSize;
            png->stream.next_in = png->inputBuffer;
            if (!(png->inputBufferSize <= available))
                png->stream.avail_in = available;
            png_crc_read(png, png->inputBuffer, png->stream.avail_in);
            png->idatSize -= png->stream.avail_in;
        }
        status = inflate(&png->stream, 1);
        if (status == 1) {
            png->mode |= 8;
            png->flags |= 0x20;
            break;
        }
    } while (png->stream.avail_out != 0);

    png->rowInfo.colorType = png->colorType;
    width = png->inputWidth;
    png->rowInfo.width = width;
    png->rowInfo.channels = png->channels;
    png->rowInfo.bitDepth = png->bitDepth;
    pixel_depth = png->pixelDepth;
    png->rowInfo.pixelDepth = pixel_depth;
    png->rowInfo.rowbytes = pixel_depth > 7
        ? width * (pixel_depth >> 3)
        : (width * pixel_depth + 7) >> 3;
    if (png->row[0] != 0)
        png_read_filter_row(png, &png->rowInfo, png->row + 1,
                            png->previousRow + 1, png->row[0]);
    png_memcpy_check(png, png->previousRow, png->row, png->rowbytes + 1);
    if (png->transformations != 0 || (png->flags & 0x400000) != 0)
        png_do_read_transformations(png);
    if (row != 0)
        png_combine_row(png, row, 255);
    if (display_row != 0)
        png_combine_row(png, display_row, 255);
    png_read_finish_row(png);
    if (png->readRowCallback != 0)
        png->readRowCallback(png, png->rowNumber, png->pass);
}
