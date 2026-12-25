#include "../include/wine-drawing.h"
#include "../include/primitive.h"
#include "../include/image.h"
#include "../include/graphics-globals.h"
#include "../include/graphics-state.h"
#include "../include/menu-state.h"
#include "../include/network-state.h"
#include "../include/options.h"
#include "../include/world-state.h"
#include "../include/frame-buffer.h"

/* Title screen: logo fade-in on subframe 0..15, title fade 16..47, version
   fade 48..79, then the steady screen with the blinking "touch" prompt. */

extern Image24 I_Title[18];             /* 0x4c6200, 288 bytes */
extern Image24 I_Title24[6];            /* 0x4c7618, 96 bytes */
extern unsigned short Blend[10][512];   /* 0x4b4500 */
extern unsigned char Ani12[12];
extern unsigned char NetProcessing;
extern int frame;

extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern int GetScreenSizeX(void), GetScreenSizeY(void);
extern int GetMenuStateVal(int);
extern int GetTerms(void);
extern void WINESetCursor(int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);
extern void FillRectShiftAll(int);
extern void DrawVersion(int, int, int);
extern void SaveOption(void);
extern void NetRequest(int, int, int);






/* 27720 is lcm(1..12), so every frame % n animation wraps cleanly; the
   counter stands still while a network request is running (Main ticks its
   counters the same way). */
#define FRAME_CYCLE 27720
#define TICK_FRAME(counter) \
    ((counter) = NetProcessing ? (counter) : (counter) < FRAME_CYCLE ? (counter) + 1 : 0)

/* DrawTitle 0x8102c, 1032 bytes */
void DrawTitle(void)
{
    TICK_FRAME(frame);
    WINESetCursor(0, 0, 0);
    if (nAgreeState.signedValue == 0)
        SetTouchArea(0, 0, GetScreenSizeX(), GetScreenSizeY(), 0, 0);
    if (GetMenuStateVal(1) == 0) {
        WINE_DrawImageFaster(&I_Title[0], GetHScreenSizeX() - I_Title[0].width / 2, GetHScreenSizeY() - I_Title[0].height / 2, I_Title[0].width, I_Title[0].height, 0, 0, 0, ClearVal, getOffScreen());
        if (subframe < 16) {
            FillRectShiftAll((15 - subframe) * 16);
            subframe++;
        } else if (subframe < 48) {
            WINE_DrawImage24alpha(&I_Title24[5], GetHScreenSizeX() - I_Title24[5].width / 2, GetHScreenSizeY() - I_Title24[5].height / 2, I_Title24[5].width, I_Title24[5].height, 0, 0, 0, 32, (subframe - 16) * 8, getOffScreen());
            subframe++;
        } else if (subframe < 80) {
            WINE_DrawImage24Fastest(&I_Title24[5], GetHScreenSizeX() - I_Title24[5].width / 2, GetHScreenSizeY() - I_Title24[5].height / 2, getOffScreen());
            WINE_DrawImage24alpha(&I_Title24[0], GetHScreenSizeX() - I_Title24[0].width / 2, GetScreenSizeY() - m_scale * 15, I_Title24[0].width, I_Title24[0].height, 0, 0, 0, 32, (subframe - 48) * 8, getOffScreen());
            if (GetScreenSizeX() < GetScreenSizeY())
                DrawVersion(3, 3, (subframe - 48) * 8);
            else
                DrawVersion(GetScreenSizeX() - m_scale * 51, GetScreenSizeY() - m_scale * 14, (subframe - 48) * 8);
            subframe++;
        } else {
            WINE_DrawImage24Fastest(&I_Title24[5], GetHScreenSizeX() - I_Title24[5].width / 2, GetHScreenSizeY() - I_Title24[5].height / 2, getOffScreen());
            WINE_DrawImageEffect(&I_Title[1], GetHScreenSizeX() - I_Title[1].width / 2, GetHScreenSizeY() + 75, I_Title[1].width, I_Title[1].height, 0, 0, 0, Blend[3], Ani12[frame % 12], 0, ClearVal, getOffScreen());
            WINE_DrawImage24test(&I_Title24[0], GetHScreenSizeX() - I_Title24[0].width / 2, GetScreenSizeY() - m_scale * 15, I_Title24[0].width, I_Title24[0].height, 0, 0, 0, 32, getOffScreen());
            if (GetScreenSizeX() < GetScreenSizeY())
                DrawVersion(3, 3, (subframe - 48) * 8);
            else
                DrawVersion(GetScreenSizeX() - m_scale * 51, GetScreenSizeY() - m_scale * 14, (subframe - 48) * 8);
        }
    }
    if (nAgreeState.signedValue > 0 && GetTerms() == 1) {
        nAgreeState.signedValue = 0;
        nMapFontFlag = 0;
        MyOption.record.termsAccepted = 1;
        SaveOption();
        NetRequest(31, 0, 0);
    }
}
