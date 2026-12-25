#include "../include/frame-buffer.h"
#include "../include/player.h"
/* Blend565 -- average two packed RGB565 pixels. */
static unsigned short Blend565(unsigned short first, unsigned short second) {
    int firstChannels = (((unsigned)first << 16 | first) & 0x07e0f81f);
    int secondChannels = (((unsigned)second << 16 | second) & 0x07e0f81f);
    int mixed = (firstChannels + secondChannels) >> 1;
    return ((mixed & 0x07e00000) >> 16) | (mixed & 0xfffff81f);
}
extern int GetScreenSizeX(void), GetScreenSizeY(void), WINE_RAND(int);


void DrawMotionBlurAll(void) {
    ScreenImage *screen=getOffScreen();
    unsigned char kind=Xion.record.criticalEffectFrames;
    /* Only blur states 1 through 3 initialize the native gap. */
    int gap;
    if (kind==1||kind==3) gap=5;
    else if (kind==2) gap=15;
    int y;
    for (y=0;y<GetScreenSizeY();y++) {
        unsigned short *pixels=screen->pixels;
        unsigned short *row=pixels+GetScreenSizeX()*y;
        int x;
        for (x=gap;x<GetScreenSizeX();x+=3) {
            int length=WINE_RAND(10)+gap;
            int step;
            for (step = 0; step < length; step++) {
                int current = x - step;
                if (current >= 0 && current < GetScreenSizeX()) {
                    unsigned short *destination = row + current;
                    *destination = Blend565(destination[0], destination[1]);
                }
            }
        }
    }
    Xion.record.criticalEffectFrames++;
}
