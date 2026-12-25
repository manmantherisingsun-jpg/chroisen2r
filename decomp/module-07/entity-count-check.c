#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/wine-drawing.h"
/* ParseScript's 84 command names are the same constant as EntityCountCheck's at anchor + 0, so the block is defined once. */
/* The event-script file's EntityCountCheck (0x3f0a0), getActEvent (0x3f220) and
   DrawDialog (0x4219c), in retail address order. Retail anchors their read-only tables in one block
   (0xa2ba8: the 84 script command names, then getActEvent's 9 ints at +0x540, then DrawDialog's face
   offsets at +0x564), so DrawDialog reaches its table as anchor + 0x500 + 100. */
#include "../include/event.h"
#include "../include/event-state.h"
#include "../include/primitive.h"
#include "../include/geometry.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"
#include "../include/allocation-pointer-api.h"
#include "../include/file.h"
#include "../include/language.h"

#ifndef C2R_PORT
typedef unsigned int size_t;
#endif

extern unsigned char DialogLine;
extern Image24 I_Illust[];

#define DIALOG_RING 50
#define MAX(a, b) ((a) > (b) ? (a) : (b))

#ifndef C2R_PORT
extern size_t strlen(const char *);
#endif
extern int GetScreenSizeX(void), GetScreenSizeY(void), GetHScreenSizeX(void), GetHScreenSizeY(void);
extern int GetEventDialogPosY(void), GetEventDialogWidth(int kind);
extern int str_width(const void *input, int scale);
extern int WINEgetStrWidth(const char *, int, int, int);
extern void DrawBlurAll(void);
extern void DrawSelectBox(int x, int y, int width, int height, signed char border, unsigned char shade, unsigned char alpha);
extern void DrawUIBox24(Image24 *, int, int, int, int, int);
extern void DrawUIBox24Width2(Image24 *, int, int, unsigned char, int);
extern void DrawUIBox24fix(Image24 *, int, int, int, int, int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);
extern void TextDraw_F(const char *, int, int, int, int, int, int);
extern void TextDrawFont(unsigned char *, int, int, int, int, int, int, int);



extern void setAlpha(unsigned char alpha);

#include "../include/player.h"
#include "../include/world-globals.h"
#ifndef C2R_PORT
extern void *memset(void *, int, unsigned);
extern int sprintf(char *, const char *, ...);
#endif
extern void FormalMessage(const char *first, const char *second, int index, int timer, unsigned char color);

/* EntityCountCheck 0x3f0a0, 192 bytes */
int EntityCountCheck(int value, int label)
{
    char names[84][16] = {
    "HIDEUI", "SHOWUI", "FILL", "VIEWSHORTCUT", "FADEIN", "FADEOUT", "ALIGN", "n", "METHOD", "SELECT",
    "BALLOON", "NAME", "EMO", "SIGHTPOS", "SIGHTFIX", "SIGHTMOVE", "HIDE", "SHOW", "POS", "LOAD", "DIRECT",
    "SETHP", "SETZPOS", "NOWEAPON", "SETMOTION", "SKILL", "MOVE", "BACKMOVE", "SKILLNGO", "t", "DELAY",
    "DEFAULT", "QUEST", "", "SQUEST", "CSQUEST", "ENDEVENT", "BGM", "NOBGM", "SFX", "SAVEDATA", "GETITEM",
    "MAPMOVE", "EV", "b", "MENU", "NPCMENU", "SKIPSTOP", "QUESTFAIL", "NOSAVE", "NOMOVE", "NOTALK", "NOREGEN",
    "NOSAVEOFF", "NOMOVEOFF", "NOTALKOFF", "NOREGENOFF", "SELECTRECT", "NONSKIP", "NONSKIPOFF", "EFFSET",
    "SIGHTFIXMOVE", "FADESET", "RELDIRECT", "RELMOVE", "ARTWORK", "FADESTR", "UNLOAD", "FADEHIDE", "FADESHOW",
    "STARTENMTOWN", "SETLEVEL", "NODMG", "NODMGOFF", "FADECOLOR", "FACE", "SWAPENTITY", "UNEFFSET",
    "DEEPHIDE", "SETMOVALEPOS", "BOSSPATTERN", "SETMOTIONS", "SETMP", "LOADACT",
    };
    char message[40];

    if (gEntityCount > value) return 1;
    memset(message, 0, sizeof message);
    sprintf(message, "EV%d %s val:%d", Xion.record.mainQuest, names[label], value);
    FormalMessage("EVENTCOUNT ERROR", message, 1, 50, 6);
    return 0;
}

/* getActEvent 0x3f220, 40 bytes */
int getActEvent(int index)
{
    int table[9] = {0, 0, 19, 35, 62, 81, 109, 135, 150};

    return table[index];
}

/* DrawDialog -- : portrait, dialogue box and text rows of the running event. */
void DrawDialog(void)

{
  int faceOffsets[5][2] = {{0, 0}, {-2, -2}, {5, 8}, {29, 38}, {36, 42}};
  int rows;
  unsigned char *text;
  int nameWidth;
  int line;
  int slot;
  int y;
  unsigned char column;

  rows = 1;
  if (DESet.record.scrollStride != 0) {
    rows = (DESet.record.dialogHeight - 10) / DESet.record.scrollStride;
  }
  if (pDialog[0].allocation == 0) {
    return;
  }
  text = getDPtr(pDialog[0].allocation);
  pDialog[0].data = text;
  if (*text == 0 && DialogLine == 0) {
    return;
  }
  if (WINEgetStrWidth((char *)text,strlen((char *)text),m_scale,0) == 0) {
    return;
  }
  if (DESet.record.text.choices.speakerName[0] != 0) {
    if (DESet.record.portraitMode == 0) {
      if (DESet.record.face == 1 || DESet.record.face == 2) {
        WINE_DrawImage24Fastest(&I_Illust[2],faceOffsets[DESet.record.face][0],
                                GetScreenSizeY() - I_Illust[0].height +
                                faceOffsets[DESet.record.face][1],getOffScreen());
        WINE_DrawImage24(&I_Illust[0],0,
                         GetScreenSizeY() - I_Illust[0].height - DESet.record.dialogHeight + 0x56,
                         I_Illust[0].width,I_Illust[0].height - 0x5a,0,0x5a,0,0x20,getOffScreen());
      }
      else {
        WINE_DrawImage24Fastest(&I_Illust[0],0,GetScreenSizeY() - I_Illust[0].height,
                                getOffScreen());
        if (DESet.record.face != 0 && DESet.record.previousFace <= 4) {
          WINE_DrawImage24Fastest(&I_Illust[2],faceOffsets[DESet.record.face][0],
                                  GetScreenSizeY() - I_Illust[0].height -
                                  DESet.record.dialogHeight - 4 +
                                  faceOffsets[DESet.record.face][1],getOffScreen());
        }
      }
    }
    else if (DESet.record.portraitMode == 1) {
      WINE_DrawImage24Fastest(&I_Illust[1],GetScreenSizeX() - I_Illust[1].width,
                              GetScreenSizeY() - I_Illust[1].height,getOffScreen());
    }
  }
  else {
    if (DESet.record.portraitMode == 0) {
      WINE_DrawImage24Fastest(&I_Illust[0],0,
                              GetScreenSizeY() - I_Illust[0].height - DESet.record.dialogHeight,
                              getOffScreen());
      if (DESet.record.face != 0 && DESet.record.previousFace <= 4) {
        WINE_DrawImage24Fastest(&I_Illust[2],faceOffsets[DESet.record.face][0],
                                GetScreenSizeY() - I_Illust[0].height +
                                faceOffsets[DESet.record.face][1],getOffScreen());
      }
    }
    else if (DESet.record.portraitMode == 1) {
      WINE_DrawImageFaster(&I_Illust[1],GetScreenSizeX() - I_Illust[1].width,
                           GetScreenSizeY() - I_Illust[1].height,I_Illust[1].width,
                           I_Illust[1].height,0,0,0,0xf81f,getOffScreen());
    }
  }
  if (DESet.record.choiceCount != 0) {
    DrawBlurAll();
    DrawUIBox24(&I_Default24[23],GetHScreenSizeX() - 100,GetHScreenSizeY() - 0x46,200,0x8c,0);
    DrawUIBox24(&I_Default24[13],GetHScreenSizeX() - 0x5a,
                GetHScreenSizeY() - 0x32 + (1 - DESet.record.choiceCursor) * 0x3c,0xb4,0x28,0);
    DrawSelectBox(GetHScreenSizeX() - 0x5a,
                  GetHScreenSizeY() - 0x32 + DESet.record.choiceCursor * 0x3c,0xb4,0x28,0,0x20,
                  0xff);
    TextDraw_F(DESet.record.text.choices.choiceLabels[0],GetHScreenSizeX() + RelPos.values[0],
               GetHScreenSizeY() + RelPos.values[1] - 0x23,1,9,m_scale,1);
    TextDraw_F(DESet.record.text.choices.choiceLabels[1],GetHScreenSizeX() + RelPos.values[0],
               GetHScreenSizeY() + RelPos.values[1] + 0x19,1,9,m_scale,1);
    SetTouchArea(GetHScreenSizeX() + RelPos.values[0] - 0x5a,
                 GetHScreenSizeY() + RelPos.values[1] - 0x32,0xb4,0x28,0,0);
    SetTouchArea(GetHScreenSizeX() + RelPos.values[0] - 0x5a,
                 GetHScreenSizeY() + RelPos.values[1] + 10,0xb4,0x28,0,1);
    return;
  }
  if (DESet.record.method == 2) {
    if (DESet.record.scrollSlow == 1) {
      DESet.record.screenHeight = DESet.record.screenHeight - 8;
    }
    else {
      DESet.record.screenHeight = DESet.record.screenHeight - 1;
    }
  }
  else if (DESet.record.text.choices.speakerName[0] != 0) {
    nameWidth = str_width(DESet.record.text.choices.speakerName,m_scale) + m_scale * 0x24;
    DrawUIBox24Width2(&I_Default24[49],GetScreenSizeX() - nameWidth,
                      GetEventDialogPosY() + m_scale * -0x12,nameWidth,m_scale * 0xf);
    TextDraw_F(DESet.record.text.choices.speakerName,
               GetScreenSizeX() - (nameWidth >> 1) + RelPos.values[0] + 5,
               GetEventDialogPosY() + m_scale * -0xf + RelPos.values[1],6,9,m_scale,1);
    DrawUIBox24fix(&I_Default24[44],0,
                   GetScreenSizeY() - (DESet.record.dialogHeight + m_scale * 4),
                   GetEventDialogWidth(0),DESet.record.dialogHeight + m_scale * 4,
                   GetEventDialogWidth(0) - nameWidth,nameWidth,10);
  }
  else {
    /* The width argument is the dialogue top, as shipped. */
    DrawUIBox24(&I_Default24[44],0,GetScreenSizeY() - DESet.record.dialogHeight,
                GetEventDialogPosY(),DESet.record.dialogHeight,0);
  }
  for (line = 0; line <= DialogLine; line++) {
    slot = line % DIALOG_RING;
    if (pDialog[slot].allocation == 0) {
      return;
    }
    pDialog[slot].data = getDPtr(pDialog[slot].allocation);
    if (DESet.record.method == 2) {
      if (DESet.record.screenHeight + line * DESet.record.scrollStride > 0xf &&
          GetScreenSizeY() - DESet.record.screenHeight - line * DESet.record.scrollStride > 0xf) {
        y = DESet.record.screenHeight + line * DESet.record.scrollStride;
        if (y < 0x30) {
          setAlpha(((y - 0x10) & 0x1f) << 3);
        }
        if (GetScreenSizeY() - DESet.record.screenHeight - line * DESet.record.scrollStride < 0x30) {
          setAlpha(((GetScreenSizeY() - DESet.record.screenHeight -
                     line * DESet.record.scrollStride - 0x10) & 0x1f) << 3);
        }
        if (DESet.record.alignment != 1) {
          TextDrawFont(pDialog[slot].data,(unsigned short)DESet.record.textX + RelPos.values[0],
                       DESet.record.screenHeight + RelPos.values[1] +
                       line * DESet.record.scrollStride,0xffff,0,0,m_scale,0);
        }
        else {
          TextDrawFont(pDialog[slot].data,GetHScreenSizeX() + RelPos.values[0],
                       DESet.record.screenHeight + RelPos.values[1] +
                       line * DESet.record.scrollStride,0xffff,0,0,m_scale,1);
        }
        setAlpha(0xff);
      }
    }
    else {
      column = dialogpos;
      if (DESet.record.method == 1) {
        y = GetEventDialogPosY() + DESet.record.dialogHeight +
            (line - DialogLine) * DESet.record.scrollStride;
      }
      else {
        y = GetEventDialogPosY() +
            (line - MAX(DialogLine + 1 - (column == 0) - rows, 0)) * DESet.record.scrollStride;
      }
      if (y >= GetEventDialogPosY() && y < GetEventDialogPosY() + DESet.record.dialogHeight - 10) {
        if (DESet.record.choiceCount != 0) {
          TextDrawFont(pDialog[slot].data,GetHScreenSizeX() + RelPos.values[0] - 10,
                       GetHScreenSizeY() + RelPos.values[1] + (line - DialogLine) * 0x3c + 0x19,
                       0xffff,0,0,m_scale,1);
        }
        else {
          TextDrawFont(pDialog[slot].data,(unsigned short)DESet.record.textX + RelPos.values[0] + 10,
                       y + RelPos.values[1] + m_scale * 7,0,0xf81f,0,m_scale,0);
        }
      }
    }
  }
}

/* ParseScript (0x444c0): steps the event script. Plain text is typed into the current
 * dialogue line one character per call; <COMMAND args> tags run through RunScript (or
 * RunScriptSkip while skipping), and </...> closes the dialogue.
 * Layout notes: the tag state is tested before the text state and the end-of-tag
 * body follows the accumulate arms, as in retail's block order; the locals are declared in
 * the order that gives retail's stack slots and register roles. */

extern FileAllocation pEventScript;
extern FileAllocation pDialog[50];
extern unsigned char DialogLine;
extern EventStorage DESet;
extern int m_scale;

extern void *getDPtr(void *);
extern void DialogNewLine(void);
extern int GetEventDialogWidth(int);
extern void InitEventDialog(int);
extern int RunScript(int, char *);
extern int RunScriptSkip(int, char *);
extern int str_width(const void *input, int scale);
#ifndef C2R_PORT
extern void *memset(void *, int, unsigned);
extern int strcmp(const char *, const char *);
#endif

int ParseScript(int skip) {
    char names[84][16] = {
    "HIDEUI", "SHOWUI", "FILL", "VIEWSHORTCUT", "FADEIN", "FADEOUT", "ALIGN", "n", "METHOD", "SELECT",
    "BALLOON", "NAME", "EMO", "SIGHTPOS", "SIGHTFIX", "SIGHTMOVE", "HIDE", "SHOW", "POS", "LOAD", "DIRECT",
    "SETHP", "SETZPOS", "NOWEAPON", "SETMOTION", "SKILL", "MOVE", "BACKMOVE", "SKILLNGO", "t", "DELAY",
    "DEFAULT", "QUEST", "", "SQUEST", "CSQUEST", "ENDEVENT", "BGM", "NOBGM", "SFX", "SAVEDATA", "GETITEM",
    "MAPMOVE", "EV", "b", "MENU", "NPCMENU", "SKIPSTOP", "QUESTFAIL", "NOSAVE", "NOMOVE", "NOTALK", "NOREGEN",
    "NOSAVEOFF", "NOMOVEOFF", "NOTALKOFF", "NOREGENOFF", "SELECTRECT", "NONSKIP", "NONSKIPOFF", "EFFSET",
    "SIGHTFIXMOVE", "FADESET", "RELDIRECT", "RELMOVE", "ARTWORK", "FADESTR", "UNLOAD", "FADEHIDE", "FADESHOW",
    "STARTENMTOWN", "SETLEVEL", "NODMG", "NODMGOFF", "FADECOLOR", "FACE", "SWAPENTITY", "UNEFFSET",
    "DEEPHIDE", "SETMOVALEPOS", "BOSSPATTERN", "SETMOTIONS", "SETMP", "LOADACT",
    };
    char name[20];
    char args[120];
    int state = 0;
    unsigned char c;
    int closing = 0;
    unsigned char nameLength = 0;
    unsigned char argLength = 0;
    int i;
    int result = 0;

    while (EventScriptPos < EventScriptLength) {
        c = ((unsigned char *)getDPtr(pEventScript.allocation))[EventScriptPos++];
        if (c == '/' && ((unsigned char *)getDPtr(pEventScript.allocation))[EventScriptPos] == '/') {
            /* A // comment runs to the end of the line and is read as a line break. */
            do {
                do {
                    c = ((unsigned char *)getDPtr(pEventScript.allocation))[EventScriptPos++];
                } while (c != '\r');
            } while (((unsigned char *)getDPtr(pEventScript.allocation))[EventScriptPos] != '\n');
        }
        if (state != 0) {
            if (c != '>') {
                if (c == '/' && nameLength == 0) {
                    closing = 1;
                } else if (c == ' ' && state == 1) {
                    state = 2;
                } else if (state == 1) {
                    name[nameLength++] = c;
                } else {
                    args[argLength++] = c;
                }
                continue;
            }
            name[nameLength] = 0;
            args[argLength] = 0;
            for (i = 0; i < 84; i++) {
                if (strcmp(name, names[i]) == 0) {
                    if (skip == 1) {
                        return RunScriptSkip(i, args);
                    }
                    if (closing == 1) {
                        InitEventDialog(i);
                    } else {
                        result = RunScript(i, args);
                        if (result != 0) {
                            return result;
                        }
                    }
                    break;
                }
            }
            argLength = 0;
            nameLength = 0;
            state = 0;
        } else {
            if (c == '<') {
                memset(args, 0, 120);
                memset(name, 0, 20);
                closing = 0;
                state = 1;
                continue;
            }
            if (c == '\r') {
                EventScriptPos++;
            } else if (skip != 1 && DESet.record.skipStop <= 5) {
                if (c == ' ' && dialogpos == 0) {
                    continue;
                }
                pDialog[DialogLine % 50].data = getDPtr(pDialog[DialogLine % 50].allocation);
                pEventScript.data = getDPtr(pEventScript.allocation);
                pDialog[DialogLine % 50].data[dialogpos++] = c;
                if (nLanguage == 0 || nLanguage == 1) {
                    if (c > 0xa0) {
                        pDialog[DialogLine % 50].data[dialogpos++] = pEventScript.data[EventScriptPos++];
                    }
                } else if (nLanguage == 2 || nLanguage == 3) {
                    if (c >= 0xc0 && c <= 0xdf &&
                        pEventScript.data[EventScriptPos] >= 0x80 && pEventScript.data[EventScriptPos] <= 0xbf) {
                        pDialog[DialogLine % 50].data[dialogpos++] = pEventScript.data[EventScriptPos++];
                    } else if (c >= 0xe0 && c <= 0xef &&
                               pEventScript.data[EventScriptPos] >= 0x80 && pEventScript.data[EventScriptPos] <= 0xbf &&
                               pEventScript.data[EventScriptPos + 1] >= 0x80 &&
                               pEventScript.data[EventScriptPos + 1] <= 0xbf) {
                        pDialog[DialogLine % 50].data[dialogpos++] = pEventScript.data[EventScriptPos++];
                        pDialog[DialogLine % 50].data[dialogpos++] = pEventScript.data[EventScriptPos++];
                    } else if (c >= 0xf0 && c <= 0xf7 &&
                               pEventScript.data[EventScriptPos] >= 0x80 && pEventScript.data[EventScriptPos] <= 0xbf &&
                               pEventScript.data[EventScriptPos + 1] >= 0x80 &&
                               pEventScript.data[EventScriptPos + 1] <= 0xbf &&
                               pEventScript.data[EventScriptPos + 2] >= 0x80 &&
                               pEventScript.data[EventScriptPos + 2] <= 0xbf) {
                        pDialog[DialogLine % 50].data[dialogpos++] = pEventScript.data[EventScriptPos++];
                        pDialog[DialogLine % 50].data[dialogpos++] = pEventScript.data[EventScriptPos++];
                        pDialog[DialogLine % 50].data[dialogpos++] = pEventScript.data[EventScriptPos++];
                    }
                }
                if (GetEventDialogWidth(1) - 39 <= str_width((char *)pDialog[DialogLine % 50].data, m_scale)) {
                    if (nLanguage == 0 || nLanguage == 1) {
                        if (pEventScript.data[EventScriptPos + 1] < 0xa0 && pEventScript.data[EventScriptPos] != '<') {
                            pDialog[DialogLine % 50].data[dialogpos++] = pEventScript.data[EventScriptPos++];
                        }
                    } else if (nLanguage == 2 || nLanguage == 3) {
                        if (pEventScript.data[EventScriptPos + 1] < 0x80 && pEventScript.data[EventScriptPos] != '<') {
                            pDialog[DialogLine % 50].data[dialogpos++] = pEventScript.data[EventScriptPos++];
                        }
                    }
                    if (pEventScript.data[EventScriptPos] == '<' &&
                        pEventScript.data[EventScriptPos + 1] == 'n' &&
                        pEventScript.data[EventScriptPos + 2] == '>') {
                        EventScriptPos += 3;
                    }
                    DialogNewLine();
                    dialogpos = 0;
                    result = DESet.record.method != 2 ? 1 : 2;
                    break;
                }
                if (DESet.record.method == 2 || DESet.record.textFastForward == 1) {
                    continue;
                }
                return 1;
            }
        }
    }
    if (EventScriptPos >= EventScriptLength) {
        result = 1;
    }
    return result;
}
