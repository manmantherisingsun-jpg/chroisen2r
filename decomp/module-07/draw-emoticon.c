#include "../include/wine-drawing.h"
#include "../include/menu-state.h"
#include "../include/image.h"
#include "../include/frame-buffer.h"

extern Image24 I_EMO[7];




/* DrawEmoticon -- , 2920 bytes: an entity's emoticon bubble for the
   animation countdown (counts down from 10, or from 15 for kinds 6 and 7). */
void DrawEmoticon(int x, int y, unsigned kind, int countdown)
{
    if (kind == 0 || kind == 1 || kind == 4 || kind == 5) {
        /* The speech bubble behind kinds 0, 1, 4 and 5: three frames side by side. */
        if (countdown == 10) {
            WINE_DrawImageFaster(&I_EMO[0], x, y, I_EMO[0].width / 3, I_EMO[0].height, 0, 0, 0, ClearVal, getOffScreen());
        } else if (countdown == 8) {
            WINE_DrawImageFaster(&I_EMO[0], x, y, I_EMO[0].width / 3, I_EMO[0].height, I_EMO[0].width * 2 / 3, 0, 0, ClearVal, getOffScreen());
        } else {
            WINE_DrawImageFaster(&I_EMO[0], x, y, I_EMO[0].width / 3, I_EMO[0].height, I_EMO[0].width / 3, 0, 0, ClearVal, getOffScreen());
        }
    }
    switch (kind) {
    case 0:
        if (countdown == 10) {
            return;
        }
        if (countdown == 9) {
            WINE_DrawImageFaster(&I_Default[6], x + 9, y + 10, 5, 4, 0, 0, 0, ClearVal, getOffScreen());
            WINE_DrawImageFaster(&I_Default[6], x + 9, y + 16, 5, 4, 0, 0, 0, ClearVal, getOffScreen());
        } else if (countdown == 8) {
            WINE_DrawImageFaster(&I_Default[1], x + 9, y - 7, 8, I_Default[1].height, 0, 0, 0, ClearVal, getOffScreen());
            WINE_DrawImageFaster(&I_Default[6], x + 9, y + 16, 5, 4, 0, 0, 0, ClearVal, getOffScreen());
        } else if (countdown == 7) {
            WINE_DrawImageFaster(&I_Default[1], x + 9, y - 2, 7, I_Default[1].height, 8, 0, 0, ClearVal, getOffScreen());
            WINE_DrawImageFaster(&I_Default[6], x + 9, y + 16, 5, 4, 0, 0, 0, ClearVal, getOffScreen());
        } else {
            WINE_DrawImageFaster(&I_Default[1], x + 9, y - 3, 8, I_Default[1].height, 8, 0, 0, ClearVal, getOffScreen());
            WINE_DrawImageFaster(&I_Default[6], x + 9, y + 16, 5, 4, 0, 0, 0, ClearVal, getOffScreen());
        }
        break;
    case 6:
        if (countdown == 15) {
            WINE_DrawImageFaster(&I_Default[6], x + 9, y + 10, 5, 4, 0, 0, 0, ClearVal, getOffScreen());
            WINE_DrawImageFaster(&I_Default[6], x + 9, y + 16, 5, 4, 0, 0, 0, ClearVal, getOffScreen());
        } else if (countdown == 14) {
            WINE_DrawImageFaster(&I_Default[1], x + 9, y - 7, 8, I_Default[1].height, 0, 0, 0, ClearVal, getOffScreen());
            WINE_DrawImageFaster(&I_Default[6], x + 9, y + 16, 5, 4, 0, 0, 0, ClearVal, getOffScreen());
        } else if (countdown == 13) {
            WINE_DrawImageFaster(&I_Default[1], x + 9, y - 2, 7, I_Default[1].height, 8, 0, 0, ClearVal, getOffScreen());
            WINE_DrawImageFaster(&I_Default[6], x + 9, y + 16, 5, 4, 0, 0, 0, ClearVal, getOffScreen());
        } else if (countdown <= 7) {
            return;
        } else {
            WINE_DrawImageFaster(&I_Default[1], x + 9, y - 3, 8, I_Default[1].height, 8, 0, 0, ClearVal, getOffScreen());
            WINE_DrawImageFaster(&I_Default[6], x + 9, y + 16, 5, 4, 0, 0, 0, ClearVal, getOffScreen());
        }
        break;
    case 7:
        if (countdown == 15) {
            WINE_DrawImage(&I_Default[45], x - 3, y + 6, 30, 33, 0, 0, 0, 125, 32, 0xf81f, getOffScreen());
            WINE_DrawImage(&I_Default[44], x + 9, y + 10, 7, 15, 0, 0, 0, 125, 32, 0xf81f, getOffScreen());
            WINE_DrawImage(&I_Default[44], x + 9, y + 25, 7, 4, 0, 15, 0, 125, 32, 0xf81f, getOffScreen());
        } else if (countdown == 14) {
            WINE_DrawImage(&I_Default[45], x - 3, y + 6, 30, 33, 0, 0, 0, 255, 32, 0xf81f, getOffScreen());
            WINE_DrawImage(&I_Default[44], x + 9, y + 9, 7, 15, 0, 0, 0, 255, 32, 0xf81f, getOffScreen());
            WINE_DrawImage(&I_Default[44], x + 9, y + 25, 7, 4, 0, 15, 0, 255, 32, 0xf81f, getOffScreen());
        } else if (countdown == 13) {
            WINE_DrawImage(&I_Default[45], x - 3, y + 6, 30, 33, 0, 0, 0, 125, 32, 0xf81f, getOffScreen());
            WINE_DrawImage(&I_Default[44], x + 9, y + 7, 7, 15, 0, 0, 0, 125, 32, 0xf81f, getOffScreen());
            WINE_DrawImage(&I_Default[44], x + 9, y + 26, 7, 4, 0, 15, 0, 125, 32, 0xf81f, getOffScreen());
        } else if (countdown == 12 || countdown == 11) {
            WINE_DrawImage(&I_Default[45], x - 3, y + 6, 30, 33, 0, 0, 0, 255, 50, 0xf81f, getOffScreen());
            WINE_DrawImage(&I_Default[44], x + 9, y + 6, 7, 15, 0, 0, 0, 255, 32, 0xf81f, getOffScreen());
            WINE_DrawImage(&I_Default[44], x + 9, y + 29, 7, 4, 0, 15, 0, 255, 32, 0xf81f, getOffScreen());
        } else if (countdown == 10) {
            WINE_DrawImage(&I_Default[45], x - 3, y + 6, 30, 33, 0, 0, 0, 200, 32, 0xf81f, getOffScreen());
            WINE_DrawImage(&I_Default[44], x + 9, y + 7, 7, 15, 0, 0, 0, 200, 32, 0xf81f, getOffScreen());
            WINE_DrawImage(&I_Default[44], x + 9, y + 28, 7, 4, 0, 15, 0, 200, 32, 0xf81f, getOffScreen());
        } else if (countdown == 9) {
            WINE_DrawImage(&I_Default[45], x - 3, y + 6, 30, 33, 0, 0, 0, 150, 32, 0xf81f, getOffScreen());
            WINE_DrawImage(&I_Default[44], x + 9, y + 8, 7, 15, 0, 0, 0, 150, 32, 0xf81f, getOffScreen());
            WINE_DrawImage(&I_Default[44], x + 9, y + 27, 7, 4, 0, 15, 0, 150, 32, 0xf81f, getOffScreen());
        } else if (countdown == 8) {
            WINE_DrawImage(&I_Default[45], x - 3, y + 6, 30, 33, 0, 0, 0, 100, 32, 0xf81f, getOffScreen());
            WINE_DrawImage(&I_Default[44], x + 9, y + 9, 7, 15, 0, 0, 0, 100, 32, 0xf81f, getOffScreen());
            WINE_DrawImage(&I_Default[44], x + 9, y + 26, 7, 4, 0, 15, 0, 100, 32, 0xf81f, getOffScreen());
        } else if (countdown == 7) {
            WINE_DrawImage(&I_Default[45], x - 3, y + 6, 30, 33, 0, 0, 0, 50, 32, 0xf81f, getOffScreen());
            WINE_DrawImage(&I_Default[44], x + 9, y + 10, 7, 15, 0, 0, 0, 50, 32, 0xf81f, getOffScreen());
            WINE_DrawImage(&I_Default[44], x + 9, y + 25, 7, 4, 0, 15, 0, 50, 32, 0xf81f, getOffScreen());
        }
        break;
    case 1:
        if (countdown == 10) {
            return;
        }
        if (countdown == 9) {
            WINE_DrawImageFaster(&I_EMO[2], x + 9, y - 4, I_EMO[2].width / 3, I_EMO[2].height, 0, 0, 0, ClearVal, getOffScreen());
        } else if (countdown == 8) {
            WINE_DrawImageFaster(&I_EMO[2], x + 8, y - 1, I_EMO[2].width / 3, I_EMO[2].height, I_EMO[2].width / 3, 0, 0, ClearVal, getOffScreen());
        } else if (countdown == 7) {
            WINE_DrawImageFaster(&I_EMO[2], x + 7, y, I_EMO[2].width / 3, I_EMO[2].height, I_EMO[2].width * 2 / 3, 0, 0, ClearVal, getOffScreen());
        } else {
            WINE_DrawImageFaster(&I_EMO[2], x + 7, y + 1, I_EMO[2].width / 3, I_EMO[2].height, I_EMO[2].width * 2 / 3, 0, 0, ClearVal, getOffScreen());
        }
        break;
    case 2:
        if (countdown == 10) {
            WINE_DrawImageFaster(&I_EMO[3], x, y, I_EMO[3].width / 4, I_EMO[3].height, 0, 0, 0, ClearVal, getOffScreen());
        } else if (countdown == 9) {
            WINE_DrawImageFaster(&I_EMO[3], x, y, I_EMO[3].width / 4, I_EMO[3].height, I_EMO[3].width / 4, 0, 0, ClearVal, getOffScreen());
        } else if (countdown % 2) {
            WINE_DrawImageFaster(&I_EMO[3], x, y, I_EMO[3].width / 4, I_EMO[3].height, I_EMO[3].width / 2, 0, 0, ClearVal, getOffScreen());
        } else {
            WINE_DrawImageFaster(&I_EMO[3], x, y, I_EMO[3].width / 4, I_EMO[3].height, I_EMO[3].width * 3 / 4, 0, 0, ClearVal, getOffScreen());
        }
        break;
    case 3:
        if (countdown == 10) {
            WINE_DrawImageFaster(&I_EMO[4], x - 14, y + 10, I_EMO[4].width / 3, I_EMO[4].height, 0, 0, 0, ClearVal, getOffScreen());
        } else if (countdown == 9) {
            WINE_DrawImageFaster(&I_EMO[4], x - 14, y + 10, I_EMO[4].width / 3, I_EMO[4].height, I_EMO[4].width / 3, 0, 0, ClearVal, getOffScreen());
        }
        break;
    case 4:
        if (countdown == 10) {
            return;
        }
        if (countdown == 9) {
            WINE_DrawImageFaster(&I_Default[6], x + 2, y + 11, 5, 4, 0, 0, 0, ClearVal, getOffScreen());
        } else if (countdown == 8) {
            WINE_DrawImageFaster(&I_Default[6], x + 2, y + 10, 5, 4, 0, 0, 0, ClearVal, getOffScreen());
            WINE_DrawImageFaster(&I_Default[6], x + 9, y + 11, 5, 4, 0, 0, 0, ClearVal, getOffScreen());
        } else {
            WINE_DrawImageFaster(&I_Default[6], x + 2, y + 10, 5, 4, 0, 0, 0, ClearVal, getOffScreen());
            WINE_DrawImageFaster(&I_Default[6], x + 9, y + 10, 5, 4, 0, 0, 0, ClearVal, getOffScreen());
            WINE_DrawImageFaster(&I_Default[6], x + 16, y + 10, 5, 4, 0, 0, 0, ClearVal, getOffScreen());
        }
        break;
    case 5:
        if (countdown == 10) {
            WINE_DrawImageFaster(&I_Default[6], x + 9, y + 10, 5, 4, 0, 0, 0, ClearVal, getOffScreen());
            WINE_DrawImageFaster(&I_Default[6], x + 9, y + 16, 5, 4, 0, 0, 0, ClearVal, getOffScreen());
        } else if (countdown == 9) {
            WINE_DrawImageFaster(&I_EMO[6], x + 10, y - 1, 13, I_EMO[6].height, 0, 0, 0, ClearVal, getOffScreen());
            WINE_DrawImageFaster(&I_Default[6], x + 9, y + 16, 5, 4, 0, 0, 0, ClearVal, getOffScreen());
        } else if (countdown == 8) {
            WINE_DrawImageFaster(&I_EMO[6], x + 4, y - 2, 13, I_EMO[6].height, 13, 0, 0, ClearVal, getOffScreen());
            WINE_DrawImageFaster(&I_Default[6], x + 9, y + 16, 5, 4, 0, 0, 0, ClearVal, getOffScreen());
        } else if (countdown == 7) {
            WINE_DrawImageFaster(&I_EMO[6], x + 7, y - 2, 13, I_EMO[6].height, 26, 0, 0, ClearVal, getOffScreen());
            WINE_DrawImageFaster(&I_Default[6], x + 9, y + 16, 5, 4, 0, 0, 0, ClearVal, getOffScreen());
        } else {
            WINE_DrawImageFaster(&I_EMO[6], x + 5, y - 2, 13, I_EMO[6].height, 39, 0, 0, ClearVal, getOffScreen());
            WINE_DrawImageFaster(&I_Default[6], x + 9, y + 16, 5, 4, 0, 0, 0, ClearVal, getOffScreen());
        }
        break;
    }
}
