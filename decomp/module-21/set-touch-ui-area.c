#include "../include/options.h"
#include "../include/primitive.h"
#include "../include/graphics-globals.h"


typedef unsigned int size_t;



typedef long long longlong;
typedef _Bool bool;
typedef int code();
#define true 1
#define false 0
#define CONCAT22(a,b) (((UInt)(a)<<16)|(unsigned short)(b))
#define CONCAT44(a,b) (((unsigned long long)(UInt)(a)<<32)|(UInt)(b))
#define CONCAT11(a,b) (((unsigned short)(Byte)(a)<<8)|(Byte)(b))

extern int GetDpadFuncVal(int menu);
extern int GetMenuStateVal();
extern int SetTouchAreaEx();
extern int SetTouchAreaNewEx();

void SetTouchUIArea(void)

{
  short (*touchPos)[2];
  int buttonSize;
  int pad;
  int btnSpan;
  UInt dpad;

  dpad = GetDpadFuncVal(GetMenuStateVal(0));
  touchPos = MyOption.record.touchPositions;
  buttonSize = (MyOption.record.uiSide == 0) ? 10 : 12;
  for (pad = 0; pad < 19; pad++) {
    SetTouchAreaEx(0,0,0,0,0,pad);
  }
  for (pad = 0; pad < 4; pad++) {
    SetTouchAreaNewEx(0,0,0,0,0,pad);
  }
  if ((dpad & 1) != 0) {
    pad = m_scale * 0x32 * buttonSize / -10;
    SetTouchAreaEx(touchPos[6][0] + pad,touchPos[6][1] + pad,buttonSize * 10,buttonSize * 10,0x14,0);
  }
  if ((dpad & 0x4000) != 0) {
    pad = m_scale * 0x32 * buttonSize / -10;
    SetTouchAreaEx(touchPos[19][0] + pad,touchPos[19][1] + pad,buttonSize * 10,buttonSize * 10,0,0);
  }
  if ((dpad & 0x2) != 0) {
    pad = m_scale * 0x19 * buttonSize / -10;
    SetTouchAreaEx(touchPos[8][0] + pad,touchPos[8][1] + pad,buttonSize * 5,buttonSize * 5,0,1);
  }
  if ((dpad & 0x8000) != 0) {
    pad = m_scale * -0x19;
    SetTouchAreaEx(touchPos[20][0] + pad,touchPos[20][1] + pad,0x32,0x32,0,1);
  }
  if ((dpad & 0x4) != 0) {
    pad = m_scale * -0x14;
    SetTouchAreaEx(touchPos[9][0] + pad,touchPos[9][1] + pad,0x28,0x28,0,2);
  }
  if ((dpad & 0x10000) != 0) {
    pad = m_scale * -0x14;
    SetTouchAreaEx(touchPos[21][0] + pad,touchPos[21][1] + pad,0x28,0x28,0,2);
  }
  if ((dpad & 0x8) != 0) {
    pad = m_scale * 0xf * buttonSize / -10;
    btnSpan = buttonSize * 3;
    SetTouchAreaEx(touchPos[0][0] + pad,touchPos[0][1] + pad,btnSpan,btnSpan,0,3);
    pad = m_scale * 0xf * buttonSize / -10;
    SetTouchAreaEx(touchPos[1][0] + pad,touchPos[1][1] + pad,btnSpan,btnSpan,0,4);
    pad = m_scale * 0xf * buttonSize / -10;
    SetTouchAreaEx(touchPos[2][0] + pad,touchPos[2][1] + pad,btnSpan,btnSpan,0,5);
    pad = m_scale * 0xf * buttonSize / -10;
    SetTouchAreaEx(touchPos[3][0] + pad,touchPos[3][1] + pad,btnSpan,btnSpan,0,6);
    pad = m_scale * 0xf * buttonSize / -10;
    SetTouchAreaEx(touchPos[4][0] + pad,touchPos[4][1] + pad,btnSpan,btnSpan,0,7);
  }
  if ((dpad & 0x10) != 0) {
    pad = m_scale * -0x14;
    SetTouchAreaEx(touchPos[11][0] + pad,touchPos[11][1] + pad,0x28,0x28,0,8);
  }
  if ((dpad & 0x20) != 0) {
    pad = m_scale * -0x14;
    SetTouchAreaEx(touchPos[12][0] + pad,touchPos[12][1] + pad,0x28,0x28,0,9);
  }
  if ((dpad & 0x40) != 0) {
    pad = m_scale * -0x14;
    SetTouchAreaEx(touchPos[14][0] + pad,touchPos[14][1] + pad,0x28,0x28,0,10);
  }
  if ((dpad & 0x100) != 0) {
    SetTouchAreaEx(touchPos[10][0],touchPos[10][1],0x32,0x2d,0,0xb);
  }
  if ((dpad & 0x200) != 0) {
    SetTouchAreaEx(touchPos[13][0],touchPos[13][1],0x6e,0x5a,0,0xc);
  }
  if ((dpad & 0x400) != 0) {
    SetTouchAreaEx(touchPos[5][0],touchPos[5][1],0x78,0x16,0,0xd);
  }
  if ((dpad & 0x2000) != 0) {
    SetTouchAreaEx(touchPos[7][0] + m_scale * -0x26,
                   touchPos[7][1] + m_scale * -0x32,0x4c,100,0,0xe);
  }
  if ((dpad & 0x800) != 0) {
    pad = m_scale * -0x14;
    SetTouchAreaEx(touchPos[18][0] + pad,touchPos[18][1] + pad,0x28,0x28,0,0xf);
  }
  if ((dpad & 0x80) != 0) {
    pad = m_scale * -0x14;
    SetTouchAreaEx(touchPos[15][0] + pad,touchPos[15][1] + pad,0x28,0x28,0,0x10);
  }
  if ((dpad & 0x20000) != 0) {
    pad = m_scale * -0x12;
    SetTouchAreaEx(touchPos[16][0] + pad,touchPos[16][1] + pad,0x24,0x24,0,0x11);
  }
  if ((dpad & 0x40000) != 0) {
    pad = m_scale * -0x12;
    SetTouchAreaEx(touchPos[17][0] + pad,touchPos[17][1] + pad,0x24,0x24,0,0x12);
  }
  if ((dpad & 1) != 0) {
    pad = m_scale * 0x32 * buttonSize / -10;
    SetTouchAreaNewEx(touchPos[6][0] + pad,touchPos[6][1] + pad,buttonSize * 10,buttonSize * 10,100,1);
  }
  if ((dpad & 0x4000) != 0) {
    pad = m_scale * 0x32 * buttonSize / -10;
    SetTouchAreaNewEx(touchPos[6][0] + pad,touchPos[6][1] + pad,buttonSize * 10,buttonSize * 10,100,1);
  }
  return;
}
