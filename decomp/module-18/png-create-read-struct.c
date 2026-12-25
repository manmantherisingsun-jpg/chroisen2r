#include "../include/png.h"
/* png_create_read_struct (0x7d01c), initializes the PNG reader's inflate owner. */
#include <stddef.h>

#ifndef C2R_PORT
_Static_assert(offsetof(PngState, stream.next_in) == 40, "PNG inflate owner");
_Static_assert(offsetof(PngState, inputBuffer) == 96, "PNG input buffer");
#endif
extern PngState *png_create_struct(int);
extern void png_set_error_fn(PngState *, void *, void *, void *);
extern void *png_malloc(PngState *, unsigned);
extern void *png_zalloc(void *, unsigned, unsigned);
extern void png_zfree(void *, void *);
extern int inflateInit_(void *, const char *, int);
extern void png_set_read_fn(PngState *, void *, void *);
/* png_create_read_struct 0x7d01c, 108 bytes */
PngState *png_create_read_struct(const char *version, void *error,
                                         void *onError, void *onWarning) {
    PngState *png = png_create_struct(1);
    if (png) {
        png_set_error_fn(png, error, onError, onWarning);
        png->inputBufferSize = 8192;
        png->inputBuffer = png_malloc(png, 8192);
        png->stream.allocate = png_zalloc;
        png->stream.opaque = png;
        png->stream.release = png_zfree;
        inflateInit_(&png->stream, "1.2.3", sizeof(PngStream));
        png->stream.next_out = png->inputBuffer;
        png->stream.avail_out = png->inputBufferSize;
        png_set_read_fn(png, 0, 0);
    }
    return png;
}
