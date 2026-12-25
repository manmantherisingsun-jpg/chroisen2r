#include "../include/graphics-globals.h"
/* Touch-area rectangle getters/setters.
   GetTouchAreaEx        (72 bytes)
   GetTouchAreaNewEx     (72 bytes)
   SetTouchAreaEx        (72 bytes)
   SetTouchAreaNewEx     (72 bytes)
   GetTouchAreaRelease   (64 bytes)
   All rectangles are four int16 left/top/right/bottom, inclusive on every edge.
   No callers are modelled here; these are matched for byte equality only. */

extern short TouchAreaEx[19][4];
extern short TouchAreaNewEx[4][4];
extern short TouchAreaRelease[3][8];


/* GetTouchAreaRelease 0x84ff8, 64 bytes */
int GetTouchAreaRelease(int x, int y) {
    int i;
    for (i = 0;; i++) {
        if (TouchAreaRelease[i][3] < y) continue;
        if (TouchAreaRelease[i][1] > y) continue;
        if (TouchAreaRelease[i][2] < x) continue;
        if (TouchAreaRelease[i][0] <= x) break;
    }
    return i;
}

/* SetTouchAreaEx 0x85710, 72 bytes */
void SetTouchAreaEx(int x, int y, int width, int height, int padding, int index) {
    unsigned short px = (unsigned short)x;
    /* pp is declared before py so the bottom-edge sum keeps the original
       (py + height * scale) + pp association. */
    unsigned short pp = (unsigned short)padding;
    unsigned short py = (unsigned short)y;
    TouchAreaEx[index][0] = px - pp;
    TouchAreaEx[index][1] = py - pp;
    TouchAreaEx[index][2] = px + (pp + width * (unsigned short)m_scale);
    TouchAreaEx[index][3] = pp + (py + height * (unsigned short)m_scale);
}

/* SetTouchAreaNewEx 0x85758, 72 bytes */
void SetTouchAreaNewEx(int x, int y, int width, int height, int padding, int index) {
    unsigned short px = (unsigned short)x;
    unsigned short pp = (unsigned short)padding;
    unsigned short py = (unsigned short)y;
    TouchAreaNewEx[index][0] = px - pp;
    TouchAreaNewEx[index][1] = py - pp;
    TouchAreaNewEx[index][2] = px + (pp + width * (unsigned short)m_scale);
    TouchAreaNewEx[index][3] = pp + (py + height * (unsigned short)m_scale);
}

/* GetTouchAreaEx 0x85d78, 72 bytes */
signed char GetTouchAreaEx(int x, int y) {
    int i;
    for (i = 0; i < 19; i++) {
        if (TouchAreaEx[i][3] < y) continue;
        if (TouchAreaEx[i][1] > y) continue;
        if (TouchAreaEx[i][2] < x) continue;
        if (TouchAreaEx[i][0] <= x) goto found;
    }
    return -1;
found:
    return (unsigned char)i;
}

/* GetTouchAreaNewEx 0x85dc0, 72 bytes */
signed char GetTouchAreaNewEx(int x, int y) {
    int i;
    for (i = 0; i < 4; i++) {
        if (TouchAreaNewEx[i][3] < y) continue;
        if (TouchAreaNewEx[i][1] > y) continue;
        if (TouchAreaNewEx[i][2] < x) continue;
        if (TouchAreaNewEx[i][0] <= x) goto found;
    }
    return -1;
found:
    return (unsigned char)i;
}
