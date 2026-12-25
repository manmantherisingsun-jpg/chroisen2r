#include "../include/player.h"
/* DrawReverse (0x788f4): entity blink rendering reads the next source word. */
typedef struct {
    unsigned *pixels;
    unsigned unk_0004;
    short width, height;
} ReverseImage;
#ifndef C2R_PORT
_Static_assert(sizeof(ReverseImage) == 12, "reverse image guest layout");
_Static_assert(__builtin_offsetof(ReverseImage, width) == 8, "reverse image width");
#endif


/* DrawReverse 0x788f4, 68 bytes */
void DrawReverse(ReverseImage *image) {
    unsigned *pixels = image->pixels;
    if (Xion.record.criticalEffectFrames & 1) {
        int index;
        for (index = 0; index < image->width * image->height / 2; index++) {
            *pixels = ~pixels[1];
            pixels++;
        }
    }
    Xion.record.criticalEffectFrames--;
}
