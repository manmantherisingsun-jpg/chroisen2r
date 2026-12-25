/* the Java-side text callbacks (Native.DrawText, GetStrLen, GetStrWidth). Host code. */
#ifndef C2R_PORT_TEXT_H
#define C2R_PORT_TEXT_H
#include <stddef.h>
int text_open(const unsigned char *font, long size);
/* DrawText([BIIIII)[B: returns a malloc'd premultiplied RGBA (R,G,B,A bytes) bitmap of width x 24, the
   width being *length / 96; NULL when nothing is drawn. Sets the value GetStrLen returns.
   maxWidth > 0 caps the bitmap width (the game's textBmp holds m_ScreenBufferWidth * 96 bytes); a wider
   line is clipped and GetStrLen reports at most maxWidth - 20, so TextDrawFont blits inside the bitmap. */
unsigned char *text_draw(const unsigned char *bytes, int size, int x, int color, int background, int alignment,
                         int kind, int maxWidth, int *length);
/* GetStrLen()I: the last DrawText length, cleared by the read. */
int text_strlen(void);
/* GetStrWidth([BII)I */
int text_width(const unsigned char *bytes, int size, int kind, int flag);
/* the in-game menu's UTF-8 text at scale (see text.c); the game's text state is untouched. */
unsigned char *text_menu_draw(const char *utf8, int color, int kind, float scale, int *w, int *h, int *length);
/* The 1x width (GetStrLen's) of menu text in the game font kind. */
int text_menu_width(const char *utf8, int kind);
#endif
