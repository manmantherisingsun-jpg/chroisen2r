#include "../include/frame-buffer.h"
#include "../include/geometry.h"





extern unsigned int  DisplayInfo[9];
extern void MC_grpDestroyOffScreenFrameBuffer(FrameBuffer *);
extern void MC_grpInitContext(void *);
extern FrameBuffer *MC_grpCreateOffScreenFrameBuffer(int, int);
extern void MC_grpGetDisplayInfo(int, void *), MC_grpSetContext(void *, int, int *);
extern int GetScreenSizeX(void), GetScreenSizeY(void);
extern void InitEventDialog(int);

/* WideModeChange 0x1e9d0, 208 bytes */
void WideModeChange(void) {
    unsigned int *full = FullScreenSize.unsignedValues;
    unsigned int saved = full[0];
    full[0] = full[1]; full[1] = saved;
    unsigned int *size = ScreenSize.unsignedValues;
    saved = size[0]; size[0] = size[1]; size[1] = saved;
    FrameBuffer **surface = &offScreenBuffer.buffer;
    MC_grpDestroyOffScreenFrameBuffer(*surface);
    void *context = graphicContext.words;
    MC_grpInitContext(context);
    FrameBuffer *created = MC_grpCreateOffScreenFrameBuffer(size[0], size[1]);
    *surface = created;
    ScreenImage *buffer = &pOffScreenBuffer;
    buffer->width = size[0];
    buffer->height = size[1];
    buffer->pixels = created->pixels;
    size = ScreenSize_Scoped.unsignedValues;
    saved = size[0]; size[0] = size[1]; size[1] = saved;
    created = MC_grpCreateOffScreenFrameBuffer(size[0], size[1]);
    offScreenBuffer_Scoped.buffer = created;
    buffer = &pOffScreenBuffer_Scoped;
    buffer->width = size[0];
    buffer->height = size[1];
    buffer->pixels = created->pixels;
    MC_grpGetDisplayInfo(0, DisplayInfo);
    int rectangle[4];
    rectangle[0] = 0; rectangle[1] = 0;
    rectangle[2] = GetScreenSizeX(); rectangle[3] = GetScreenSizeY();
    MC_grpSetContext(context, 0, rectangle);
    InitEventDialog(1);
}
