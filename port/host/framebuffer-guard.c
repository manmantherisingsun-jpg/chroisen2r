/* one spare row after every offscreen frame buffer. Host code.

   The original 200% interpolation and full-screen alpha fill read the next RGB565 pixel even at the very end
   of the buffer (DrawImageScale_MyInterpolation in decomp/module-24/color-change0.c and WINE_DrawHorLine in
   decomp/module-25/wine-sin.c). On Android, bionic put a guard page
   right there and the game crashed with every mod off; on desktop it reads heap garbage, so
   two corner pixels at 200% zoom changed between runs. The matched source stays as it is: the link
   wraps the allocator (-Wl,--wrap, tools/src/port-build.ts LINK_WRAPS) and asks for one more row, defined as black.
   The descriptor keeps the real width and height. Android has its own copy in port/android/jni/android-main.c. */
#ifndef __ANDROID__
#ifndef C2R_PORT
#define C2R_PORT 1 /* the port's layout of the matched types (host files are built without it) */
#endif
#include "../../decomp/include/frame-buffer.h"

extern FrameBuffer *__real_MC_grpCreateOffScreenFrameBuffer(int width, int height);
FrameBuffer *__wrap_MC_grpCreateOffScreenFrameBuffer(int width, int height);

FrameBuffer *__wrap_MC_grpCreateOffScreenFrameBuffer(int width, int height) {
    FrameBuffer *buffer = __real_MC_grpCreateOffScreenFrameBuffer(width, height + 1);
    if (buffer && buffer->pixels) buffer->pixels[width * height] = 0;
    return buffer;
}
#else
typedef int c2r_framebuffer_guard_unused; /* ISO C forbids an empty translation unit */
#endif
