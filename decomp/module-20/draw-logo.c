#include "../include/wine-drawing.h"
#include "../include/image.h"
#include "../include/menu-state.h"
#include "../include/graphics-state.h"
#include "../include/frame-buffer.h"
extern Image24 I_Logo[6];
extern int frame;
extern unsigned char Ani20[20];
extern int GetScreenSizeX(void),GetScreenSizeY(void),GetHScreenSizeX(void),GetHScreenSizeY(void);
extern void WINESetCursor(), SetTouchArea();
extern void setAlpha(int value);

extern void SetSound(unsigned char value);
extern int LoadTitle(), LoadOptionImage(), SetMenuStateVal(), FreeLogo();
/* DrawLogo -- timed logo sequence, then transition to the title menu. */
void DrawLogo(void)
{
    short width,height;
    int x,y;
    WINESetCursor(0,0,0);
    width = GetScreenSizeX();
    height = GetScreenSizeY();
    WINE_FillRect(0,0,width,height,65503,255,getOffScreen());
    x = GetScreenSizeX();
    y = GetScreenSizeY();
    SetTouchArea(0,0,x,y,0,0);
    setAlpha((unsigned char)((Ani20[frame % 20] - 20) * 21));
    if (frame < 20) {
        x = GetHScreenSizeX() - I_Logo[0].width / 2;
        y = GetHScreenSizeY() - I_Logo[0].height / 2;
        WINE_DrawImage(
            &I_Logo[0], x, y, I_Logo[0].width, I_Logo[0].height, 0, 0, 0, My_Alpha, 32, ClearVal,
            getOffScreen());
        x = GetHScreenSizeX() - I_Logo[1].width / 2;
        y = GetHScreenSizeY() - I_Logo[1].height / 2;
        WINE_DrawImage(
            &I_Logo[1], x, y, I_Logo[1].width, I_Logo[1].height, 0, 0, 0, My_Alpha, 32, ClearVal,
            getOffScreen());
        frame = 20;
    } else if (frame < 40) {
        x = GetHScreenSizeX() - I_Logo[1].width / 2;
        y = GetHScreenSizeY() - I_Logo[1].height / 2;
        WINE_DrawImage(
            &I_Logo[1], x, y, I_Logo[1].width, I_Logo[1].height, 0, 0, 0, My_Alpha, 32, ClearVal,
            getOffScreen());
    } else if (frame < 85) {
        x = GetScreenSizeX() - I_Logo[2].width;
        WINE_DrawImageFaster(
            &I_Logo[2], x, 0, I_Logo[2].width, I_Logo[2].height, 0, 0, 0, ClearVal, getOffScreen());
        x = GetHScreenSizeX() - I_Logo[3].width / 2;
        y = GetHScreenSizeY() - I_Logo[3].height / 2 - 15;
        WINE_DrawImageFaster(
            &I_Logo[3], x, y, I_Logo[3].width, I_Logo[3].height / 2, 0, 0, 0, ClearVal, getOffScreen());
        x = GetHScreenSizeX() - I_Logo[3].width / 2;
        y = GetHScreenSizeY() - I_Logo[3].height / 2 + 15;
        WINE_DrawImageFaster(
            &I_Logo[3], x, y, I_Logo[3].width, I_Logo[3].height / 2, 0, I_Logo[3].height / 2, 0,
            ClearVal, getOffScreen());
    } else {
        setAlpha(255);
        x = GetHScreenSizeX() - I_Logo[4].width / 2;
        y = GetHScreenSizeY() - I_Logo[4].height / 2;
        WINE_DrawImageFaster(
            &I_Logo[4], x, y, I_Logo[4].width, I_Logo[4].height, 0, 0, 0, ClearVal, getOffScreen());
    }
    setAlpha(255);
    frame++;
    if (frame == 40) {
        nViewVal = 0;
        nViewFlag = 1;
        LoadTitle();
        LoadOptionImage();
        frame = 125;
    }
    if (frame == 125) {
        SetMenuStateVal(1,0);
        FreeLogo();
        SetSound(0);
        frame = 0;
    }
}
