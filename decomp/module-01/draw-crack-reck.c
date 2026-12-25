#include "../include/wine-drawing.h"
#include "../include/image.h"

struct Screen;

extern Image24 I_TouchUI[51];



/* DrawCrackReck 0x14f94, 548 bytes */
void DrawCrackReck(int x, int y, int dx, int dy, int gap)
{
    Image24 *image = &I_TouchUI[10];
    WINE_DrawImage24(image, x - dx - gap, y - dy - gap, image->width,
                     image->height, 0, 0, 6, 32, getOffScreen());
    WINE_DrawImage24(image, x - dx - gap, y + dy + gap - image->height,
                     image->width, image->height, 0, 0, 0, 32, getOffScreen());
    WINE_DrawImage24(image, x + dx + gap - image->width, y - dy - gap,
                     image->width, image->height, 0, 0, 2, 32, getOffScreen());
    WINE_DrawImage24(image, x + dx + gap - image->width,
                     y + dy + gap - image->height, image->width,
                     image->height, 0, 0, 4, 32, getOffScreen());
    if (gap) {
        dx += 4;
        dy += 4;
        image = &I_TouchUI[11];
        WINE_DrawImage24(image, x - dx - gap, y - dy - gap, image->width,
                         image->height, 0, 0, 6, gap << 3, getOffScreen());
        WINE_DrawImage24(image, x - dx - gap, y + dy + gap - image->height,
                         image->width, image->height, 0, 0, 0, gap << 3, getOffScreen());
        WINE_DrawImage24(image, x + dx + gap - image->width, y - dy - gap,
                         image->width, image->height, 0, 0, 2, gap << 3, getOffScreen());
        WINE_DrawImage24(image, x + dx + gap - image->width,
                         y + dy + gap - image->height, image->width,
                         image->height, 0, 0, 4, gap << 3, getOffScreen());
    }
}
