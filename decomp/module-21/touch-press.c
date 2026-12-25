#include "../include/primitive.h"
#include "../include/entity.h"
#include "../include/input-globals.h"
#include "../include/input-state.h"
#include "../include/network-state.h"
#include "../include/menu-state.h"
#include "../include/event-state.h"
#include "../include/audio-state.h"
#include "../include/world-state.h"
#include "../include/graphics-globals.h"
#include "../include/options.h"
#include "../include/menu-globals.h"

/* .dynsym sizes: TouchAreaEx 152 bytes (19 touch rectangles of left, top, right, bottom),
   NetNotice 12 bytes, nAgreeVal 8 bytes, nAgreeScroll 4 bytes, nAdViewFlag 1 byte. */
extern short TouchAreaEx[19][4];
extern struct NetNoticeState {
    int unk_0;
    int unk_4;
    unsigned char open;
} NetNotice;
extern int nAgreeVal[2];
extern int nAgreeScroll;

extern int GetMenuStateVal(int depth);
extern void SetMenuStateVal(int value, int depth);
extern int GetDpadFuncVal(int menu);
extern signed char GetTouchAreaEx(int x, int y);
extern signed char GetTouchAreaNewEx(int x, int y);
extern int GetTouchArea(int x, int y);
extern unsigned char getCrossArea(int x, int y, int x1, int y1, int x2, int y2);
extern void InputDirect(int mode, int direction);
/* called with three arguments here (retail passes r2 = 0) */
extern void KeyProc(int event, int key, int value);
extern void RunShortCut(int slot);
extern void TouchBuff(int x, int y);
extern int NetOK(int kind), CanSave(void), GetPopup(void);
extern void NetRequest(int kind, int first, int second);
extern void CallPopup(int kind, int first, int second);
extern void SetChroShopItemDetailData(int index);
extern int SetValENCODE(int *value, int key);
extern void ChangeScope(int scope);
extern void SaveOption(void);
extern void LoadTerms(void);
extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern void setDescriptA(int kind, int index, int x, int y, int width, int height, int lineHeight,
                         int a8, int a9, unsigned short *a10, int *position);
extern void setIDInput(int value);
extern int IscorrectID(unsigned char *id);
extern void TouchNetNotice(int x, int y), TouchPopup(int x, int y), TouchSpecialPopup(int x, int y);
extern void TouchCharacterSelect(int x, int y), TouchTitleMenu(int x, int y), TouchMainMenu(int x, int y);
extern void TouchOptions(int x, int y), TouchNpcMenu(int x, int y), TouchXionDead(int x, int y);
extern void TouchUIEdit(int x, int y), TouchChroShop(int x, int y);
extern void TouchMagicGive(int area), TouchStrenthen(int area);
extern void vibration(int strength, int time);

/* Touch_Press -- : a touch went down at (x, y). */
void Touch_Press(int x, int y)

{
  int func;
  int area;
  int touched;
  int net;
  int button;

  func = GetDpadFuncVal(GetMenuStateVal(0));
  area = GetTouchAreaEx(x,y);
  touched = GetTouchAreaNewEx(x,y);
  if (area == 0) {
    TouchState = 0;
  }
  if (touched == 0) {
    KeyProc(2,35,0);
    return;
  }
  if (touched == 2) {
    gEntity.entities[0].emoteTimer = 15;
  }
  if (area >= 0) {
    TouchAreaReaction[area] |= 0x10;
  }
  if ((GetMenuStateVal(0) == 18 || GetMenuStateVal(0) == 19) &&
      (GetTouchArea(x,y) < 0 || GetTouchArea(x,y) == 50)) {
    EditingUI = area;
    EditingUIPos[0] = x;
    EditingUIPos[1] = y;
    return;
  }
  if (GetMenuStateVal(0) != 7 || area == 18) {
    /* retail range-checks the area unsigned and dispatches through the table */
    switch ((unsigned)area) {
    case 0:
      if (func & 0x4001) {
        DpadPos[0] = x;
        DpadPos[1] = y;
        InputDirect(1,getCrossArea(x,y,TouchAreaEx[0][0],TouchAreaEx[0][1],TouchAreaEx[0][2],
                                   TouchAreaEx[0][3]));
        return;
      }
      /* fall through (retail shares area 14's test) */
    case 14:
      if (func & 0x2000) {
        DpadPos[0] = x;
        DpadPos[1] = y;
        InputDirect(1,getCrossArea(x,y,TouchAreaEx[14][0],TouchAreaEx[14][1],TouchAreaEx[14][2],
                                   TouchAreaEx[14][3]));
        return;
      }
      break;
    case 1:
      if (func & 0x8002) {
        KeyProc(2,-5,0);
        return;
      }
      break;
    case 2:
      if (func & 0x10004) {
        if (GetMenuStateVal(0) == 7) KeyProc(2,35,0);
        else KeyProc(2,-16,0);
        return;
      }
      break;
    case 3:
      if (func & 8) {
        RunShortCut(0);
        return;
      }
      break;
    case 4:
      if (func & 8) {
        RunShortCut(1);
        return;
      }
      break;
    case 5:
      if (func & 8) {
        RunShortCut(2);
        return;
      }
      break;
    case 6:
      if (func & 8) {
        RunShortCut(3);
        return;
      }
      break;
    case 7:
      if (func & 8) {
        RunShortCut(4);
        return;
      }
      break;
    case 8:
      if (func & 0x10) {
        KeyProc(2,35,0);
        return;
      }
      break;
    case 9:
      if (func & 0x20) {
        KeyProc(2,-10,0);
        return;
      }
      break;
    case 10:
    case 16:
      if (func & 0xc0) {
        KeyProc(2,42,0);
        return;
      }
      break;
    case 11:
      if (func & 0x100) {
        KeyProc(2,-16,0);
        return;
      }
      break;
    case 12:
      break;
    case 13:
      if (func & 0x400) {
        TouchBuff(x - TouchAreaEx[13][0],y - TouchAreaEx[13][1]);
        return;
      }
      /* fall through */
    case 15:
      if (func & 0x800) {
        if (NetOK(4) == 0) return;
        switch (CanSave()) {
        case 1:
          CallPopup(95,16,0);
          return;
        case 2:
          CallPopup(95,17,0);
          return;
        case 3:
          CallPopup(95,18,0);
          return;
        }
        SetMenuStateVal(20,0);
        SetChroShopItemDetailData(0);
        SetMenuStateVal(0,1);
        SetMenuStateVal(0,2);
        MyCHROKey = SetValENCODE(&MyCHRO,0);
        NetRequest(4,0,0);
        nViewVal = 4;
        nViewFlag = 1;
        nEventVal = 0;
        nEventVal_D = 0;
        nEventFlag = 1;
        return;
      }
      break;
    case 17:
      if (func & 0x20000) {
        if (++MyOption.record.zoomLevel > 2) MyOption.record.zoomLevel = 0;
        ChangeScope(MyOption.record.zoomLevel);
        SaveOption();
        return;
      }
      break;
    case 18:
      KeyProc(2,35,0);
      break;
    }
  }
  if (GetTouchArea(x,y) == -2) {
    if (GetMenuStateVal(0) == 7) KeyProc(2,-5,0);
    return;
  }
  if (CantDoubleKey == 1) return;
  if (CantDoubleKey == 0) CantDoubleKey = 1;
  if (NetNotice.open == 1) {
    TouchNetNotice(x,y);
    return;
  }
  if (Pause != 0) {
    Pause = 0;
    return;
  }
  if (GetPopup()) {
    TouchPopup(x,y);
    return;
  }
  if (nSecialPopupKind != -1 && nSecialPopupKind != 999) {
    TouchSpecialPopup(x,y);
    return;
  }
  switch (GetMenuStateVal(0)) {
  case 1:
    net = NetOK(1);
    if (net == 1) {
      if (nAgreeState.signedValue == 0) {
        if (MyOption.record.termsAccepted == 0) {
          LoadTerms();
          nAgreeState.signedValue = 1;
          nAgreeVal[0] = 0;
          nAgreeVal[1] = 0;
          break;
        }
        SetMenuStateVal(6,0);
        break;
      }
      else {
        button = GetTouchArea(x,y);
        if (button == 0) {
          if (nAgreeState.signedValue != 2) break;
          nAgreeState.signedValue = 1;
          nAgreeScroll = 0;
          nAgreeScrollNext = 0;
          setDescriptA(3,0,GetHScreenSizeX() + m_scale * -135,GetHScreenSizeY() + m_scale * -90,
                       m_scale * 260,m_scale * 170,m_scale * 10,1,9,0,&nAgreeScroll);
        }
        else if (button == 1) {
          if (nAgreeState.signedValue != 1) break;
          nAgreeState.signedValue = 2;
          nAgreeScroll = 0;
          nAgreeScrollNext = 0;
          setDescriptA(6,0,GetHScreenSizeX() + m_scale * -135,GetHScreenSizeY() + m_scale * -90,
                       m_scale * 260,m_scale * 170,m_scale * 10,1,9,0,&nAgreeScroll);
        }
        else if (button == 2) {
          if (nAgreeVal[0] == 0) nAgreeVal[0] = 1;
          else nAgreeVal[0] = 0;
        }
        else if (button == 3) {
          if (nAgreeVal[1] == 0) nAgreeVal[1] = 1;
          else nAgreeVal[1] = 0;
        }
        else if (button == 4) {
          nAgreeState.signedValue = 0;
          nMapFontFlag = 0;
          MyOption.record.termsAccepted = 1;
          SaveOption();
          NetRequest(31,0,0);
        }
        else if (button == 5) {
          nAgreeTouchPos[0] = y;
          nAgreeScrollNext = 0;
          return;
        }
        break;
      }
    }
    else if (net == 3) {
      button = GetTouchArea(x,y);
      if (button == 0) setIDInput(0);
      else if (button == 1) {
        if (IscorrectID(MyOption.record.userId) == 1) NetRequest(1,0,0);
        else CallPopup(95,16,0);
      }
      break;
    }
    else if (net == 5) {
      if (MyOption.record.adViewEnabled == 0) SetMenuStateVal(6,0);
      else if (nAdViewFlag == 0) NetRequest(32,0,0);
      else if (nAdViewFlag == 1) SetMenuStateVal(6,0);
    }
    break;
  case 6:
    TouchTitleMenu(x,y);
    break;
  case 3:
    TouchCharacterSelect(x,y);
    break;
  case 9:
    TouchMainMenu(x,y);
    break;
  case 22:
    TouchStrenthen(GetTouchArea(x,y));
    break;
  case 21:
    TouchMagicGive(GetTouchArea(x,y));
    break;
  case 10:
  case 11:
    TouchOptions(x,y);
    break;
  case 12:
    TouchNpcMenu(x,y);
    break;
  case 16:
    TouchXionDead(x,y);
    break;
  case 18:
  case 19:
    TouchUIEdit(x,y);
    break;
  case 20:
    TouchChroShop(x,y);
    break;
  }
  vibration(15,30);
}
