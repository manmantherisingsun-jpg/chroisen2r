#ifndef MATCHING_FRAME_BUFFER_H
#define MATCHING_FRAME_BUFFER_H

#include "primitive.h"

typedef struct FrameBuffer {
    int width;
    int height;
    int clipX;
    int clipY;
    unsigned short *pixels;
} FrameBuffer;

typedef union FrameBufferPointer {
    FrameBuffer *buffer;
    void *pointer;
    int value;
    int *words;
    Byte bytes[4];
} FrameBufferPointer;

typedef struct ScreenImage {
    void *pixels;
    __INTPTR_TYPE__ handle; /* pointer-sized (intptr_t, spelled without port-integer.h so no declarations are
                               added): width/height sit where Image24 has them, as render targets are images */
    short width;
    short height;
} ScreenImage;

typedef union GraphicContext {
    int values[16];
    unsigned words[16];
    Byte bytes[64];
    char text[64];
} GraphicContext;

typedef union ScreenPointer {
    void *pointer;
    int value;
} ScreenPointer;

#ifndef C2R_PORT
_Static_assert(sizeof(FrameBuffer) == 20, "frame buffer allocation");
#endif
_Static_assert(__builtin_offsetof(FrameBuffer, pixels) == 16, "frame buffer pixels");
#ifndef C2R_PORT
_Static_assert(sizeof(FrameBufferPointer) == 4, "frame buffer pointer cell");
_Static_assert(sizeof(ScreenImage) == 12, "screen image descriptor");
_Static_assert(__builtin_offsetof(ScreenImage, width) == 8, "screen image width");
_Static_assert(__builtin_offsetof(ScreenImage, height) == 10, "screen image height");
#endif
_Static_assert(sizeof(GraphicContext) == 64, "graphics context");
#ifndef C2R_PORT
_Static_assert(sizeof(ScreenPointer) == 4, "screen pointer cell");
#endif

extern FrameBufferPointer screenBuffer;
extern FrameBufferPointer offScreenBuffer;
extern FrameBufferPointer offScreenBuffer2;
extern FrameBufferPointer offScreenBuffer3;
extern FrameBufferPointer offScreenBuffer_Scoped;
extern FrameBuffer *st_ScreenGrpFrameBuffer;
extern ScreenImage pOffScreenBuffer;
extern ScreenImage pOffScreenBuffer_Scoped;
extern GraphicContext graphicContext;
extern ScreenPointer SelectedSceenberffer;
extern ScreenPointer pt_screenbuffer;

/* Defined in decomp/module-07/alloc.c: the scoped or the plain off-screen descriptor. */
extern ScreenImage *getOffScreen(void);

#endif
