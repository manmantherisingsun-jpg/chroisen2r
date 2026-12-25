#ifndef MATCHING_PNG_H
#define MATCHING_PNG_H

#include "primitive.h"

typedef struct PngStream {
    Byte *next_in;
    unsigned avail_in;
    unsigned total_in;
    Byte *next_out;
    unsigned avail_out;
    unsigned total_out;
    char *message;
    void *internal;
    void *(*allocate)(void *, unsigned, unsigned);
    void (*release)(void *, void *);
    void *opaque;
    int data_type;
    unsigned checksum;
    unsigned reserved;
} PngStream;

/* libpng's row_info: the row being read (png_read_row fills it, the filters and transforms read it). */
typedef struct PngRowInfo {
    unsigned width;
    unsigned rowbytes;
    Byte colorType;
    Byte bitDepth;
    Byte channels;
    Byte pixelDepth;
} PngRowInfo;

typedef struct PngState {
    void *errorFunction;
    void *warningFunction;
    void *errorContext;
    void *writeFunction;
    union {
        void *readFunction;
        void (*read)(struct PngState *, void *, int);
    };
    void *ioContext;
    Byte *cursor;
    unsigned mode;
    unsigned flags;
    unsigned transformations;
    PngStream stream;
    Byte *inputBuffer;
    unsigned inputBufferSize;
    Byte unk_68[20];
    unsigned width;
    unsigned height;
    unsigned rowCount;
    Byte unk_88[4];
    unsigned rowbytes;
    unsigned inputRowBytes;
    unsigned inputWidth;
    unsigned rowNumber;
    Byte *previousRow;
    Byte *row;
    Byte unk_a4[16];
    PngRowInfo rowInfo;
    unsigned idatSize;
    unsigned crc;
    Byte unk_c8[8];
    Byte chunkName[5];
    Byte unk_d5[2];
    Byte interlaced;
    Byte pass;
    Byte unk_d9;
    Byte colorType;
    Byte bitDepth;
    Byte unk_dc;
    Byte pixelDepth;
    Byte channels;
    Byte unk_df[5];
    void (*readRowCallback)(struct PngState *, unsigned, int);
    Byte unk_e8[4];
    Byte *allocation;
    Byte unk_f0;
    Byte unk_f1[3];
} PngState;

typedef struct PngInfo {
    unsigned width;
    unsigned height;
    unsigned unk_8;
    unsigned rowbytes;
    void *palette;
    unsigned short paletteCount;
    unsigned short unk_16;
    Byte bitDepth;
    Byte colorType;
    Byte compression;
    Byte filter;
    Byte interlaced;
    Byte channels;
    Byte pixelDepth;
    Byte unk_1f;
    Byte unk_20[8];
} PngInfo;

#ifndef C2R_PORT
_Static_assert(sizeof(PngStream) == 56, "PNG inflate stream");
_Static_assert(sizeof(PngState) == 244, "PNG reader allocation");
_Static_assert(sizeof(PngInfo) == 40, "PNG info allocation");
_Static_assert(__builtin_offsetof(PngState, read) == 16, "PNG read callback");
_Static_assert(__builtin_offsetof(PngState, cursor) == 24, "PNG source cursor");
_Static_assert(__builtin_offsetof(PngState, flags) == 32, "PNG flags");
_Static_assert(__builtin_offsetof(PngState, stream) == 40, "PNG inflate owner");
_Static_assert(__builtin_offsetof(PngState, inputBuffer) == 96, "PNG input allocation");
_Static_assert(__builtin_offsetof(PngState, width) == 0x7c, "PNG width");
_Static_assert(__builtin_offsetof(PngState, previousRow) == 0x9c, "PNG previous row");
_Static_assert(__builtin_offsetof(PngState, row) == 0xa0, "PNG current row");
_Static_assert(__builtin_offsetof(PngState, rowInfo.pixelDepth) == 0xbf, "PNG row depth");
_Static_assert(__builtin_offsetof(PngState, readRowCallback) == 0xe4, "PNG row callback");
_Static_assert(__builtin_offsetof(PngState, allocation) == 0xec, "PNG allocation");
_Static_assert(__builtin_offsetof(PngState, idatSize) == 0xc0, "PNG IDAT extent");
_Static_assert(__builtin_offsetof(PngState, crc) == 0xc4, "PNG CRC");
_Static_assert(__builtin_offsetof(PngState, chunkName) == 0xd0, "PNG chunk name");
_Static_assert(__builtin_offsetof(PngState, pixelDepth) == 0xdd, "PNG maximum pixel depth");
_Static_assert(__builtin_offsetof(PngState, allocation) == 0xec, "PNG row allocation");
#endif

#endif
