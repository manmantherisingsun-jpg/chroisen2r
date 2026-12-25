#ifndef MATCHING_ZLIB_STATE_H
#define MATCHING_ZLIB_STATE_H

/* zlib 1.2.3's code, inflate_state and z_stream, with the same member
   types: retail's uLong is 32-bit. */
typedef struct ZCode {
    unsigned char op;
    unsigned char bits;
    unsigned short val;
} ZCode;

struct ZState {
    int mode;
    int last;
    int wrap;
    int havedict;
    int flags;
    unsigned dmax;
    unsigned long check;
    unsigned long total;
    void *head;
    unsigned wbits;
    unsigned wsize;
    unsigned whave;
    unsigned write;
    unsigned char *window;
    unsigned long hold;
    unsigned bits;
    unsigned length;
    unsigned offset;
    unsigned extra;
    const ZCode *lencode;
    const ZCode *distcode;
    unsigned lenbits;
    unsigned distbits;
    unsigned ncode;
    unsigned nlen;
    unsigned ndist;
    unsigned have;
    ZCode *next;
    unsigned short lens[320];
    unsigned short work[288];
    ZCode codes[2048];
};

struct ZStream {
    unsigned char *next_in;
    unsigned avail_in;
    unsigned total_in;
    unsigned char *next_out;
    unsigned avail_out;
    unsigned total_out;
    char *msg;
    struct ZState *state;
    void *(*zalloc)(void *, unsigned, unsigned);
    void (*zfree)(void *, void *);
    void *opaque;
    int data_type;
    unsigned adler;
    unsigned reserved;
};

#ifndef C2R_PORT
_Static_assert(sizeof(struct ZStream) == 56, "z_stream");
_Static_assert(sizeof(struct ZState) == 0x2530, "inflate_state allocation");
_Static_assert(__builtin_offsetof(struct ZStream, state) == 28, "z_stream state");
_Static_assert(__builtin_offsetof(struct ZState, window) == 52, "inflate window");
_Static_assert(__builtin_offsetof(struct ZState, codes) == 0x530, "inflate code table");
#endif

#endif
