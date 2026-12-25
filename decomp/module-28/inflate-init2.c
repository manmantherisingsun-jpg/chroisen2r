#include "../include/primitive.h"
#include "../include/zlib-state.h"
/* inflateInit2_ (0x98368): original-informed ARM32 layout. */


extern void *zcalloc(void *, unsigned, unsigned);
extern void zcfree(void *, void *);
extern int inflateReset(void *);

/* inflateInit2_ 0x98368, 152 bytes */
int inflateInit2_(struct ZStream *stream, int bits,
                  const char *version, int stream_size) {
    struct ZState *state;

    if (version == 0 || version[0] != '1' || stream_size != sizeof(struct ZStream))
        return -6;
    if (stream == 0)
        return -2;
    void *(*allocate)(void *, UInt, UInt) = stream->zalloc;
    stream->msg = 0;
    if (allocate == 0) {
        stream->zalloc = zcalloc;
        stream->opaque = 0;
    }
    if (stream->zfree == 0)
        stream->zfree = zcfree;
    state = stream->zalloc(stream->opaque, 1, sizeof(struct ZState));
    if (state == 0)
        return -4;
    stream->state = state;
    if (bits < 0) {
        state->wrap = 0;
        bits = (int)(0U - (unsigned)bits);
    } else {
        state->wrap = (bits >> 4) + 1;
    }
    if ((unsigned)bits - 8U > 7U) {
        stream->zfree(stream->opaque, state);
        stream->state = 0;
        return -2;
    }
    state->wbits = bits;
    state->window = 0;
    return inflateReset(stream);
}
