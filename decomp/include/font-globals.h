#ifndef MATCHING_FONT_GLOBALS_H
#define MATCHING_FONT_GLOBALS_H

#ifdef C2R_PORT
#include "file.h"
extern FileAllocation HanFont; /* Port: a FileAllocation holds pointers (include/file.h). */
#else
extern unsigned HanFont[];
#endif
extern unsigned char ByteperFontASCII;
extern unsigned char FontHSize;
extern unsigned char FontWASCII;
extern unsigned char FontWSize;
extern unsigned char ppStr5[] __attribute__((aligned(4)));
extern unsigned char ppStr6[2550];

#endif
