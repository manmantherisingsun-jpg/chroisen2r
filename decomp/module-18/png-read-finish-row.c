#include "../include/png.h"
#include "../include/primitive.h"







extern UInt png_pass_inc[7];
extern UInt png_pass_start[7];
extern UInt png_pass_yinc[7];
extern UInt png_pass_ystart[7];
extern void png_memset_check(PngState *, Byte *, int, UInt);
extern int png_crc_finish(PngState *, UInt);
extern void png_read_data(PngState *, Byte *, UInt);
extern UInt png_get_uint_31(PngState *, const Byte *);
extern void png_crc_read(PngState *, Byte *, UInt);
extern int inflate(PngStream *, int);
extern int inflateReset(PngStream *);

/* png_read_finish_row 0x7d374, 392 bytes */
void png_read_finish_row(PngState *png) {
    Byte chunkLength[4];
    Byte extra;
    Byte pixelDepth;
    UInt width;
    UInt available;
    int status;

    png->rowNumber++;
    if (png->rowNumber < png->rowCount)
        return;
    if (png->interlaced != 0) {
        png->rowNumber = 0;
        png_memset_check(png, png->previousRow, 0, png->rowbytes + 1);
        for (;;) {
            png->pass++;
            if (png->pass > 6) {
                break;
            }
            width = (png->width - 1 + png_pass_inc[png->pass] -
                     png_pass_start[png->pass]) / png_pass_inc[png->pass];
            png->inputWidth = width;
            pixelDepth = png->pixelDepth;
            png->inputRowBytes = (pixelDepth > 7
                ? width * (pixelDepth >> 3)
                : (width * pixelDepth + 7) >> 3) + 1;
            png->rowCount = (png->height - 1 + png_pass_yinc[png->pass] -
                             png_pass_ystart[png->pass]) / png_pass_yinc[png->pass];
            if (width != 0) {
                return;
            }
        }
    }
    if ((png->flags & 0x20) == 0) {
        png->stream.next_out = &extra;
        png->stream.avail_out = 1;
        do {
            if (png->stream.avail_in == 0) {
                while (png->idatSize == 0) {
                    png_crc_finish(png, 0);
                    png_read_data(png, chunkLength, 4);
                    png->idatSize = png_get_uint_31(png, chunkLength);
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
                png->stream.avail_out = 0;
                goto resetStream;
            }
        } while (png->stream.avail_out != 0);
        png->mode |= 8;
        png->flags |= 0x20;
        png->stream.avail_out = 0;
    }
resetStream:
    inflateReset(&png->stream);
    png->mode |= 8;
}
