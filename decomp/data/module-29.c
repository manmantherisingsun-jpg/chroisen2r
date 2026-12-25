/* WINE_printf). */
#include "../include/frame-buffer.h"
#include "../include/graphics-globals.h"
#include "../include/graphics-state.h"

FrameBuffer *st_ScreenGrpFrameBuffer = 0;
ScreenPointer pt_screenbuffer = { 0 };
int m_ScreenBufferWidth = 0;
int m_ScreenBufferHeight = 0;
int m_Carrier = 0;

