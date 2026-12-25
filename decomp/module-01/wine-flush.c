#include "../include/frame-buffer.h"
#include "../include/input-state.h"
#include "../include/options.h"
#include "../include/geometry.h"









extern void ChangeRWide(void);
extern int GetHScreenSizeX(void), GetHScreenSizeY(void), GetScreenSizeX(void), GetScreenSizeY(void);
extern void MC_grpCopyFrameBuffer(FrameBuffer *destination, int x, int y, int width, int height,
    FrameBuffer *source, int sourceX, int sourceY, GraphicContext *context);
extern void MC_grpFlushLcd(int lcd, FrameBuffer *buffer, int x, int y, int width, int height);

/* WINE_Flush 0x13a58, 276 bytes */
void WINE_Flush(void)
{
    int rotated = MyOption.record.rotatedInput;
    FrameBuffer *screen;
    if (rotated == 1) {
        ChangeRWide();
        screen = screenBuffer.buffer;
        int halfX = FullScreenSize.values[1] / 2;
        int x = halfX - GetHScreenSizeY();
        int halfY = FullScreenSize.values[0] / 2;
        int y = halfY - GetHScreenSizeX();
        int width = GetScreenSizeY(), height = GetScreenSizeX();
        MC_grpCopyFrameBuffer(screen, x, y, width, height, offScreenBuffer2.buffer, 0, 0, &graphicContext);
        MC_grpFlushLcd(0, screenBuffer.buffer, 0, 0, FullScreenSize.values[1], FullScreenSize.values[0]);
    } else {
        screen = screenBuffer.buffer;
        int halfX = FullScreenSize.values[0] / 2;
        int x = halfX - GetHScreenSizeX();
        int halfY = FullScreenSize.values[1] / 2;
        int y = halfY - GetHScreenSizeY();
        int width = GetScreenSizeX(), height = GetScreenSizeY();
        MC_grpCopyFrameBuffer(screen, x, y, width, height, offScreenBuffer.buffer, 0, 0, &graphicContext);
        MC_grpFlushLcd(0, screenBuffer.buffer, 0, 0, FullScreenSize.values[0], FullScreenSize.values[1]);
    }
    CantDoubleKey = 0;
}
