#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/frame-buffer.h"
#include "../include/menu-state.h"
#include "../include/options.h"
#include "../include/primitive.h"
#include "../include/geometry.h"
#include "../include/graphics-state.h"

/* WIPI screen frame buffer as App_Main reads it (16-bit width at +0, height at +4). */
typedef struct ScreenFrameBuffer {
    unsigned short width;
    unsigned short unk_2;
    unsigned short height;
} ScreenFrameBuffer;

/* Device header: phone number and model from the system properties. */
typedef struct DeviceHeader {
    char phoneNumber[40];
    char phoneModel[11];
} DeviceHeader;

/* Typed here; runtime-globals.h / menu-globals.h declare these as byte blobs or not at all. */
extern int freememory, totalmemory, FrameDelay;
extern unsigned char WCDMA, NonVibe, VolumeOnOff, PAUSEPOP, EffectPerfor;
extern DeviceHeader MyHeader;
extern unsigned char DisplayInfo[], ttm[];
extern void TimerCB(void *);

extern int MC_mdaSetMuteState(int, int);
extern int GetScreenSizeX(void), GetScreenSizeY(void), MC_knlGetFreeMemory(void), MC_knlGetTotalMemory(void);
extern ScreenFrameBuffer *MC_grpGetScreenFrameBuffer(int);
extern FrameBuffer *MC_grpCreateOffScreenFrameBuffer(int, int);
extern void MC_grpInitContext(GraphicContext *), MC_grpSetContext(GraphicContext *, int, int *);
extern void MC_grpGetDisplayInfo(int, void *), MC_miscBackLight(int, int, int, int);
extern int MC_knlGetSystemProperty(const char *, char *, int);
extern void MC_knlDefTimer(void *, void (*)(void *));
extern void InitGame(void), SetMenuStateVal(int, int), WINE_SetTimer(void *, long long, int);
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned), *memset(void *, int, unsigned);
extern int strcmp(const char *, const char *);
extern unsigned strlen(const char *);
#endif

/* App_Main: application entry: screen buffers and graphics context, device identification, InitGame and
   the frame timer. */
void App_Main(void) {
    int rect[4];
    char model[20];
    char number[40];
    unsigned length;
    int interval;
    ScreenFrameBuffer *screen;

    freememory = MC_knlGetFreeMemory();
    screen = MC_grpGetScreenFrameBuffer(0);
    screenBuffer.pointer = screen;
    ScreenSize.values[0] = screen->width;
    ScreenSize.values[1] = screen->height;
    FullScreenSize.values[0] = GetScreenSizeX();
    FullScreenSize.values[1] = GetScreenSizeY();
    offScreenBuffer2.buffer = MC_grpCreateOffScreenFrameBuffer(GetScreenSizeX(), GetScreenSizeY());
    MC_grpInitContext(&graphicContext);
    offScreenBuffer.buffer = MC_grpCreateOffScreenFrameBuffer(GetScreenSizeX(), GetScreenSizeY());
    pOffScreenBuffer.pixels = offScreenBuffer.buffer->pixels;
    pOffScreenBuffer.width = GetScreenSizeX();
    pOffScreenBuffer.height = GetScreenSizeY();
    m_ScopeRate = 150;
    ScreenSize_Scoped.values[0] = (GetScreenSizeX() * 100 + m_ScopeRate - 1) / m_ScopeRate;
    ScreenSize_Scoped.values[1] = (GetScreenSizeY() * 100 + m_ScopeRate - 1) / m_ScopeRate;
    offScreenBuffer_Scoped.buffer =
        MC_grpCreateOffScreenFrameBuffer(ScreenSize_Scoped.values[0], ScreenSize_Scoped.values[1]);
    pOffScreenBuffer_Scoped.pixels = offScreenBuffer_Scoped.buffer->pixels;
    pOffScreenBuffer_Scoped.width = ScreenSize_Scoped.values[0];
    pOffScreenBuffer_Scoped.height = ScreenSize_Scoped.values[1];
    MC_grpGetDisplayInfo(0, DisplayInfo);
    rect[0] = 0;
    rect[1] = 0;
    rect[2] = GetScreenSizeX();
    rect[3] = GetScreenSizeY();
    MC_grpSetContext(&graphicContext, 0, rect);
    MC_mdaSetMuteState(3, 1);
    memset(MyHeader.phoneNumber, 0, 40);
    MC_knlGetSystemProperty("PHONENUMBER", number, 40);
    memcpy(MyHeader.phoneNumber, number, 40);
    memset(MyHeader.phoneModel, 0, 11);
    MC_knlGetSystemProperty("PHONEMODEL", model, 10);
    length = strlen(model);
    if (length > 9) length = 10;
    memcpy(MyHeader.phoneModel, model, length);
    totalmemory = MC_knlGetTotalMemory();
    WCDMA = 0;
    NonVibe = 0;
    VolumeOnOff = 0;
    PAUSEPOP = 0;
    if (!strcmp("SCH-B590", MyHeader.phoneModel))
        NonVibe = 1;
    else if (!strcmp("SCH-C230", MyHeader.phoneModel))
        NonVibe = 1;
    else if (!strcmp("MS700T", MyHeader.phoneModel))
        PAUSEPOP = 1;
    else if (!strcmp("Z6M", MyHeader.phoneModel))
        PAUSEPOP = 1;
    MC_miscBackLight(0, 2, 0, 0);
    if (freememory <= 1299)
        EffectPerfor = 255;
    else if (freememory > 3000)
        EffectPerfor = 1;
    InitGame();
    SetMenuStateVal(0, 0);
    FrameDelay = 0;
    cutimer = 0;
    MC_knlDefTimer(ttm, TimerCB);
    interval = 100 - MyOption.record.gameSpeed * 15;
    WINE_SetTimer(ttm, interval, 0);
}
