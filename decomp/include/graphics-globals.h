#ifndef MATCHING_GRAPHICS_GLOBALS_H
#define MATCHING_GRAPHICS_GLOBALS_H

extern int m_ScreenBufferHeight;
extern int m_ScreenBufferWidth;
extern unsigned char Ani30[];
extern unsigned char Font0WASCII;
extern unsigned char Font0WSize;
extern unsigned char Font1HSize;
extern unsigned char Font1WASCII;
extern unsigned char Font1WSize;
extern unsigned char LcdMode;

extern int m_scale;

extern unsigned short ExColor;
#ifdef C2R_PORT
/* Port: the image records hold pointers, so their size follows the target's (include/image.h). */
#include "image.h"
extern Image24 I_Alice, I_ArtWork[2], I_IconTemp, I_XionScale;
#else
extern unsigned char I_Alice[] __attribute__((aligned(4)));
extern unsigned char I_ArtWork[] __attribute__((aligned(4)));
extern unsigned char I_IconTemp[] __attribute__((aligned(4)));
extern unsigned char I_XionScale[] __attribute__((aligned(4)));
#endif

#endif
