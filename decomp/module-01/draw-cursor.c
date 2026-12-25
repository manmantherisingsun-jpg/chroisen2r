#include "../include/wine-drawing.h"
#include "../include/frame-buffer.h"
#include "../include/default-images.h"

struct CursorPosition {
    unsigned short x;
    unsigned short y;
    unsigned short alpha;
};


extern struct CursorPosition Cursor;
extern void FrameGoCursor(void);


/*
====================
DrawCursor
====================
*/
void DrawCursor(void)
{
    FrameGoCursor();
    WINE_DrawImage24alpha(&I_Default24[21], Cursor.x, Cursor.y,
                          I_Default24[21].width, I_Default24[21].height,
                          0, 0, 0, 32, Cursor.alpha, getOffScreen());
}
