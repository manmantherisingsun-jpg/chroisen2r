#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/frame-buffer.h"
#include "../include/menu-state.h"
#include "../include/input-state.h"
#include "../include/graphics-state.h"
#include "../include/primitive.h"
#include "../include/geometry.h"
#include "../include/player.h"
#include "../include/runtime-globals.h"




typedef long long longlong;

extern int FrameDelay;




extern unsigned char TouchArea[400];
extern unsigned char TouchAreaCount;

extern unsigned char debugint[80];



extern int FillRectBitBlack();
extern int GetScreenSizeX();
extern int GetScreenSizeY();
extern void SelectBeffer(void *buffer);
extern int SetTouchUIArea();
extern int WINEsetGlobalColor();
#ifndef C2R_PORT
extern void *memset();
#endif

/* InitFrame 0x20a58, 232 bytes */
void InitFrame(void)

{
  UInt screenWidth;
  UInt screenHeight;
  void *clearTarget;
  
  *(Byte *)&IOProcessing = 0;
  *(UInt *)&CHECKcount = 0;
  *(Byte *)&InGmaeBlackOut = 0;
  *(Byte *)&InGmaeWhiteOut = 0;
  WINEsetGlobalColor(0xffffffff);
  *(UInt *)&globalfontcolor = 0xffffffff;
  *(UInt *)&globalbold = 0;
  clearTarget = (void *)&debugint;
  memset(clearTarget,0,0x50);
  *(Byte *)&TouchAreaCount = 0xff;
  screenWidth = GetScreenSizeX();
  screenHeight = GetScreenSizeY();
  FillRectBitBlack(0,0,screenWidth,screenHeight);
  *(Byte *)((intptr_t)&Xion.bytes + 0x8829) = 0;
  *(UInt *)&FrameDelay = 0;
  memset(pOffScreenBuffer_Scoped.pixels,0,
         *(int *)&ScreenSize_Scoped.values * ((int *)&ScreenSize_Scoped.values)[1] * 2);
  SelectBeffer(0);
  clearTarget = (void *)&TouchArea;
  memset(clearTarget,0,400);
  SetTouchUIArea();
  return;
}

