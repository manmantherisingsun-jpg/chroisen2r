/* uncompress (0x98410), zmemcpy (0x970d0): PNG inflation support. */
#include <stddef.h>
struct InflateStream {
    const unsigned char *next_in;
    unsigned avail_in, total_in;
    unsigned char *next_out;
    unsigned avail_out, total_out;
    char *message;
    void *internal;
    void *allocate, *release, *opaque;
    int data_type;
    unsigned checksum, reserved;
};
#ifndef C2R_PORT
_Static_assert(sizeof(struct InflateStream) == 56, "guest inflate stream size");
_Static_assert(offsetof(struct InflateStream, total_out) == 20, "inflate output count");
#endif
extern int inflateInit_(struct InflateStream *, const char *, int);
extern int inflate(struct InflateStream *, int), inflateEnd(struct InflateStream *);
/* uncompress 0x98410, 100 bytes */
int uncompress(unsigned char *out, unsigned *outSize, const unsigned char *input, unsigned size) {
    struct InflateStream stream;
    int result;
    stream.next_in = input;
    stream.avail_in = size;
    stream.next_out = out;
    stream.avail_out = *outSize;
    stream.allocate = 0;
    stream.release = 0;
    result = inflateInit_(&stream, "1.2.3", sizeof stream);
    if (result != 0) {
        return result;
    }
    result = inflate(&stream, 4);
    if (result != 1) {
        inflateEnd(&stream);
        if (result == 2 || (result == -5 && stream.avail_in == 0)) {
            return -3;
        }
        return result;
    }
    *outSize = stream.total_out;
    return inflateEnd(&stream);
}
/* zmemcpy 0x970d0, 18 bytes */
void zmemcpy(unsigned char *out, const unsigned char *input, int size) {
    int index = 0;
    if (size != 0) {
        do {
            out[index] = input[index];
            index++;
        } while (size != index);
    }
}
