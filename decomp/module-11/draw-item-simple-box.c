#include "../include/wine-drawing.h"
#include "../include/geometry.h"
#include "../include/graphics-globals.h"
#include "../include/frame-buffer.h"
/* DrawItemSimpleBox (0x4db88), item icon/name/options in compact menu rows. */



extern void DrawItemIcon(void *, int, int, int);
extern void DrawItemName(void *, int, int, int, int, int, int, int, int);
extern void DrawItemFirstOption(void *, int, int, int);
/* DrawItemSimpleBox 0x4db88, 176 bytes */
void DrawItemSimpleBox(void *item, void *image, int x, int y, int color) {
    int scale = m_scale;
    int left = x + scale * -3;
    void *screen = getOffScreen();
    WINE_DrawImage24Fastest(&I_MainUI24[45], left, y, screen);
    DrawItemIcon(image, x + m_scale * 6, y + m_scale * 8, 0);
    DrawItemName(item, x + m_scale * 40 + RelPos.values[0],
                 y + RelPos.values[1] + m_scale * 2, 340, 17, 0, color, 0, 4);
    DrawItemFirstOption(item, x + m_scale * 40,
                        y + m_scale * 5 + m_scale * 17, color);
}
