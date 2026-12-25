#include "../include/wine-drawing.h"
#include "../include/image.h"
#include "../include/geometry.h"
#include "../include/combat-feedback.h"
#include "../include/frame-buffer.h"

extern unsigned char Blend[];


/* DrawAttackecEffect 0x93840, 344 bytes: draw the impact sprite of each live hit effect, centred on its
   position, with the phase picked by the effect's age. */
void DrawAttackecEffect(void)
{
    int i;

    for (i = 0; i < 10; i++) {
        Image24 *image;
        int x;
        int y;
        int width;
        int height;

        if (atteff[i].age == 0)
            continue;
        switch (atteff[i].age) {
        case 4:
            image = &I_Default[20];
            x = atteff[i].xy[0] - image->width / 2 - RelPos.values[0];
            y = atteff[i].xy[1] - image->height / 2 - RelPos.values[1];
            width = image->width;
            height = image->height;
            WINE_DrawImageEffect(image, x, y, width, height, 0, 0, 0, Blend + 0xc00, 32, 0, 0xf81f, getOffScreen());
            break;
        case 2:
            image = &I_Default[22];
            x = atteff[i].xy[0] - image->width / 2 - RelPos.values[0];
            y = atteff[i].xy[1] - image->height / 2 - RelPos.values[1];
            width = image->width;
            height = image->height;
            WINE_DrawImageEffect(image, x, y, width, height, 0, 0, 0, Blend + 0xc00, 32, 0, 0xf81f, getOffScreen());
            break;
        case 3:
            image = &I_Default[21];
            x = atteff[i].xy[0] - image->width / 2 - RelPos.values[0];
            y = atteff[i].xy[1] - image->height / 2 - RelPos.values[1];
            width = image->width;
            height = image->height;
            WINE_DrawImageEffect(image, x, y, width, height, 0, 0, 0, Blend + 0xc00, 32, 0, 0xf81f, getOffScreen());
            break;
        default:
            continue;
        }
    }
}

