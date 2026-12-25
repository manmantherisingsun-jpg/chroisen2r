#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/event.h"
#include "../include/primitive.h"
#include "../include/graphics-globals.h"
#ifndef C2R_PORT
typedef unsigned int size_t;
#endif



extern int GetMenuStateVal();
extern int GetScreenSizeY();
#ifndef C2R_PORT
extern void *memset(void *,int,size_t);
#endif

/* Reset one event-script slot. Every entry clears the state the script engine
   is about to read; unmapped indices leave the record untouched. */
void InitEventDialog(UInt index,int slotBase)
{
  switch(index) {
  case 0:
    if (GetMenuStateVal(0) == 7)
      DESet.record.hideUI = 1;
    else
      DESet.record.hideUI = 0;
    break;
  case 2:
    DESet.record.fillState = 0;
    break;
  case 3:
    if (GetMenuStateVal(0) == 7)
      DESet.record.viewShortcut = 0;
    else
      DESet.record.viewShortcut = 1;
    break;
  case 4:
    DESet.record.fadeSecond = 0;
    DESet.record.fadeTicks = 0;
    DESet.record.fadeStep = 0;
    DESet.record.fadeArgument2 = 0;
    break;
  case 6:
    DESet.record.alignment = 0;
    break;
  case 8:
    DESet.record.method = 0;
    break;
  case 9:
    DESet.record.choiceCount = 0;
    break;
  case 10:
    {
      int i;

      for (i = 0; i != 25; i++)
        DESet.record.balloonTicks[i] = 0;
    }
    break;
  case 0xb:
    DESet.record.emptySpeaker = 0;
    DESet.record.unk_49b = 0xff;
    DESet.record.portraitId = 0xff;
    DESet.record.portraitMode = 0xff;
    break;
  case 0xc:
    {
      int i;

      for (i = 0; i != 25; i++)
        DESet.record.emotionTicks[i] = 0;
    }
    break;
  case 0xd:
    DESet.record.sightMark = 0;
    DESet.record.sightFix = 0;
    DESet.record.sightTicks = 0;
    break;
  case 0x10:
    {
      int i;

      for (i = 0; i != 25; i++)
        DESet.record.hidden[i] = 0;
    }
    break;
  case 0x16:
    {
      int i;

      for (i = 0; i != 25; i++)
        DESet.record.zPosition[i] = 0;
    }
    break;
  case 0x17:
    DESet.record.noWeapon = 0;
    break;
  case 0x18:
    DESet.record.shapeOverride = 0;
    break;
  case 0x19:
    {
      int i;

      for (i = 0; i != 25; i++)
        DESet.record.motionRepeats[i] = 0;
    }
    break;
  case 0x1a:
    {
      int i;

      for (i = 0; i != 25; i++)
        DESet.record.moveTicks[i] = 0;
    }
    break;
  case 0x1d:
    DESet.record.wait = 0;
    break;
  case 0x2c:
    DESet.record.dialogueContinue = 0;
    break;
  case 0x2d:
    DESet.record.mainMenu = 0;
    break;
  case 0x2e:
    DESet.record.strenthenOpen = 0;
    DESet.record.magicGiveOpen = 0;
    DESet.record.npcMenu = 0;
    break;
  case 0x2f:
    DESet.record.skipStop = 0;
    break;
  case 0x39:
    memset(DESet.record.unk_72 + 4,0,8);
    DESet.record.highlightTicks = 0;
    break;
  case 0x3a:
    DESet.record.nonSkip = 0;
    break;
  case 0x41:
    DESet.record.artworkId[0] = 0xff;
    DESet.record.artworkFrame[0] = 0;
    DESet.record.artworkId[1] = 0xff;
    DESet.record.artworkFrame[1] = 0;
    break;
  case 0x42:
    memset(DESet.record.fadeText[0],0,100);
    memset(DESet.record.fadeText[1],0,100);
    DESet.record.fadeTextTicks[0] = 0;
    DESet.record.fadeTextTicks[1] = 0;
    break;
  case 0x44:
    {
      int i;

      for (i = 0; i != 25; i++)
        DESet.record.fadePhase[i] = 0;
    }
    break;
  case 0x4a:
    DESet.record.fadeColor = 0;
    break;
  case 0x4b:
    DESet.record.face = 0;
    DESet.record.previousFace = 0;
    break;
  case 0x51:
    DESet.record.motions[0] = -1;
    DESet.record.motions[1] = -1;
    DESet.record.motions[2] = -1;
    DESet.record.motions[3] = -1;
    break;
  case 0x54:
    DESet.record.textX = 0;
    DESet.record.dialogHeight = (short)(m_scale * 0x3c);
    DESet.record.textBudget = 1;
    DESet.record.scrollStride = (char)(m_scale << 4);
    DESet.record.unk_584 = 0;
    DESet.record.screenHeight = GetScreenSizeY();
    DESet.record.textFastForward = 0;
    break;
  }
}
