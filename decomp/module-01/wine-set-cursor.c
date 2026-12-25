typedef struct {
    unsigned short x;
    unsigned short y;
    unsigned short alpha;
} CursorPosition;
extern CursorPosition CursorTarget;
extern CursorPosition Cursor;

/* WINESetCursor 0x16924, 64 bytes */
void WINESetCursor(int x, int y, int alpha)
{
    if (x > 0) {
        CursorTarget.x = Cursor.x = x;
    }
    if (y > 0) {
        Cursor.y = y;
        Cursor.alpha = alpha;
    }
    /* The target y update is gated by alpha. */
    if (alpha > 0) {
        CursorTarget.y = y;
        CursorTarget.alpha = alpha;
    } else {
        CursorTarget.alpha = 0;
    }
}
