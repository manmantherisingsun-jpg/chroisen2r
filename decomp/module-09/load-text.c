#ifdef C2R_PORT
#include <string.h>
#endif

/* original obj09, all functions in retail address order. */
extern int WINEgetStrLen(void);
void LoadFont(void);
/* getNormalColor (0x45a48), getNormalColor4 (0x45b18).
 * Text renderers use the palette selector and its inverse. */
/* getNormalColor 0x45a48, 208 bytes */
unsigned getNormalColor(unsigned color);
/* getNormalColor4 0x45b18, 288 bytes */
int getNormalColor4(int color);
/* TextDrawFont 0x45c38, 268 bytes */
void TextDrawFont(const char *text,int x,int y,int foreground,int background,int unused,int vertical,int horizontal);
/* Draw one 12-row Korean glyph at (x, y), each bit as a scale x scale block
   of color (blended by the context alpha; ExColor shades the rows towards it),
   with a one-pixel outline around the set bits when scale is 1. Pixels of
   colour TRANSPARENT are not drawn; an outline of TRANSPARENT is none. */
void PutHan(int x, int y, const unsigned char *glyph, int color, int outline, int scale);
/* Draw ASCII glyph ch at (x, y) like PutHan: each bit as a scale x scale
   block of color (context alpha, ExColor row shading) with a one-pixel outline
   when scale is 1. Glyphs 0x1d and 0x1f get no left outline, and the outline
   right of column 5 is always drawn. */
void PutEng(int x, int y, int ch, int color, int outline, int scale);
int str_len(const void *input, int flag);
extern int str_width(const void *input, int scale);
/* TextDraw 0x46a5c, 168 bytes */
void TextDraw(const char * text, int x, int y, int color, int outline, int font, int align);
void TextDrawBold(const char *text, int x, int y, int color, int scale, int align);
/* TextDrawSentence 0x46b1c, 1620 bytes: draws text wrapped to width, one
   TextDraw per line, skipping lines outside the visible range, and returns
   the number of lines.  With center set to 1 the text is first measured so it
   can be centred on y as well as on x.  "|NN" colour codes are copied whole. */
int TextDrawSentence(char *text, int x, int y, int width, int lineHeight, int color,
                     int outline, int hideCode, int windowEnd, int windowOffset, int scale,
                     int center);
/* TextDraw_OL 0x47170, 176 bytes */
void TextDraw_OL(const char * text, int x, int y, int color, int outline, unsigned char mode, int font, int align);
void TextDraw_S(const char *text, int x, int y, int unused);
/* TextDraw_F 0x47254, 54 bytes */
void TextDraw_F(const char *x, int y, int text, int color, int color2, int extra, int tail);
extern int TextDrawSlice(char *text, int x, int y, int width, int grade, int color, int scale);
int str_widthA(char *text, int scale, int extra);
/* NextWord_width 0x4770c, 4 bytes */
int NextWord_width(const void *text, int scale);
/* TextDrawMultiLine 0x47710, 668 bytes: draws text wrapped to width, one
   TextDraw per line, and returns the number of lines drawn. */
int TextDrawMultiLine(char *text, int x, int y, int width, int lineHeight, int color,
                      int outline, unsigned char nextWordFactor, unsigned unusedArg, char center);
/* Copy one display line; the caller supplies a zeroed output buffer. */
char *getNextLine(const char *input, int width, char *output);
/* getLineCount 0x47bfc, 80 bytes */
int getLineCount(const char *text, int width);
/* getBottomletter 0x47c4c, 120 bytes */
int getBottomletter(unsigned char *text);
/* original object 9 (0x455c0-0x47cc4) as one unit: 22 functions in retail address order, each body
   unchanged from its registered exact unit, with those units' declarations (identical repeats dropped). */
#include "../include/file.h"
#include "../include/text.h"
#include "../include/language.h"
#include "../include/font-bank.h"
#include "../include/graphics-state.h"
#include "../include/file-state.h"
#include "../include/menu-state.h"
#include "../include/event-state.h"
#include "../include/world-state.h"
#include "../include/graphics-globals.h"
#include "../include/menu-globals.h"
#include "../include/wine-drawing.h"
#include "../include/frame-buffer.h"
#include "../include/geometry.h"
#include "../include/image.h"
#include "../include/item-banks.h"
#include "../include/map.h"
#include "../include/options.h"
#include "../include/player.h"
#include "../include/allocation-pointer-api.h"
#include "../include/buff.h"
#include "../include/item-tables.h"
#include "../include/menu.h"
#include "../include/entity.h"
#include "../include/popup.h"
#include "../include/network-globals.h"
#include "../include/primitive.h"

/* LoadText (0x455c0), initializes the four localized game-text tables. */
extern int FileOpen(const char *, int);
extern void FileClose(void);
#ifndef C2R_PORT
extern char *strcpy(char *, const char *);
extern void *memcpy(void *, const void *, unsigned), *memset(void *, int, unsigned);
#endif

void LoadText(void) {
    int count;
    unsigned length;
    int offset;
    unsigned char *data;
    int columns;
    int stride;
    int contentBase;
    int rowCount;
    int row;
    int field;
    int consumed;
    char *scratch = TEMPchar.text;
    char *text0 = ppStr.text;
    char *text1 = ppStr1.text;
    char *text2 = ppStr2.text;
    char *text3 = ppStr3.text;
    if (nLanguage == 0) {
        strcpy(scratch, "data/gametext.dat");
        FileOpen(scratch, 1);
        data = FilePoint.data;
        memcpy(&count, data, 4);
        columns = data[4];
        rowCount = count;
        stride = (columns + 1) * 4;
        contentBase = rowCount * stride + 5;
        memset(text0, 0, 800000);
        memset(text1, 0, 800000);
        memset(text2, 0, 800000);
        memset(text3, 0, 800000);
        for (row = 0; row < rowCount; row++) {
            consumed = 0;
            for (field = 0; field < columns; field++) {
                memcpy(&length, data + row * stride + 9 + field * 4, 4);
                memcpy(&offset, data + row * stride + 5, 4);
                offset = contentBase + offset + consumed;
                if (field == 0) {
                    memcpy(text0 + row * 1000, data + offset, length);
                } else if (field == 1) {
                    memcpy(text1 + row * 1000, data + offset, length);
                } else if (field == 2) {
                    memcpy(text2 + row * 1000, data + offset, length);
                } else if (field == 3) {
                    memcpy(text3 + row * 1000, data + offset, length);
                }
                consumed += length;
            }
        }
        FileClose();
        return;
    }
    if (nLanguage == 1) {
        strcpy(scratch, "data/ko/gametext.dat");
    } else if (nLanguage == 2) {
        strcpy(scratch, "data/jp/gametext.dat");
    } else if (nLanguage == 4) {
        strcpy(scratch, "data/ch1/gametext.dat");
    } else if (nLanguage == 5) {
        strcpy(scratch, "data/ch2/gametext.dat");
    } else if (nLanguage == 3) {
        strcpy(scratch, "data/tha/gametext.dat");
    }
    FileOpen(scratch, 1);
    data = FilePoint.data;
    memcpy(&count, data, 4);
    columns = data[4];
    rowCount = count;
    stride = (columns + 1) * 4;
    contentBase = rowCount * stride + 5;
    memset(text0, 0, 800000);
    memset(text1, 0, 800000);
    memset(text2, 0, 800000);
    memset(text3, 0, 800000);
    for (row = 0; row < rowCount; row++) {
        consumed = 0;
        for (field = 0; field < columns; field++) {
            memcpy(&length, data + row * stride + 9 + field * 4, 4);
            memcpy(&offset, data + row * stride + 5, 4);
            offset = contentBase + offset + consumed;
            if (field == 0) {
                memcpy(text0 + row * 1000, data + offset, length);
            } else if (field == 1) {
                memcpy(text1 + row * 1000, data + offset, length);
            } else if (field == 2) {
                memcpy(text2 + row * 1000, data + offset, length);
            } else if (field == 3) {
                memcpy(text3 + row * 1000, data + offset, length);
            }
            consumed += length;
        }
    }
    FileClose();
}
/* LoadFont (0x45868), called during shared text-system initialization. */
extern FileAllocation KStbl, EngFont, textBmp;
extern void FileClose(void);
extern int FileRead();

/* LoadFont 0x45868, 480 bytes */
void LoadFont(void) {
    unsigned size;
    FileAllocation *font;
    int count;
    FileOpen("data/font.dat", 1);
    FileRead(&count, 4);
    FileRead(&size, 4);
    FileRead(&FilePos, 4);
    FilePos = count * 8 + FilePos;
    font = &KStbl;
    Alloc(size, font);
    FileRead(font->data, size);
    FilePos = 12;
    FileRead(&size, 4);
    FileRead(&FilePos, 4);
    FilePos = count * 8 + FilePos;
    font = &EngFont;
    Alloc(size, font);
    FileRead(font->data, size);
    FilePos = 20;
    FileRead(&size, 4);
    FileRead(&FilePos, 4);
    FilePos = count * 8 + FilePos;
    font = &HanFont;
    Alloc(size, font);
    FileRead(font->data, size);
    FileClose();
    Font0HSize = 12;
    Font0WSize = 10;
    Font0WASCII = 6;
    Font1HSize = 12;
    Font1WSize = 8;
    Font1WASCII = 5;
    Alloc(m_ScreenBufferWidth * 96, &textBmp);
    LoadText();
    nSliceStPos = 0;
    nSliceFlag = 0;
    nSliceTimer = 0;
    nMapFontFlag = 0;
    nTipTimer = 0;
    nViewVal = 999;
    nViewFlag = 0;
    nEventVal = 999;
    nEventVal_D = 999;
    nEventFlag = 0;
    nAdColonyFlag = 0;
    nAdColonyRtVal = 0;
    nAdColony2Flag = 0;
    nAdColony2RtVal = 0;
}

/* getNormalColor (0x45a48), getNormalColor4 (0x45b18).
 * Text renderers use the palette selector and its inverse. */
/* getNormalColor 0x45a48, 208 bytes */
unsigned getNormalColor(unsigned color) {
    switch (color) {
    case 0: return 0xedef;
    case 1: return 0xffff;
    case 2: return 0x4f9f;
    case 3: return 0xff8d;
    case 4: return 0xf483;
    case 5: return 0x9fc1;
    case 6: return 0xcc1f;
    case 7: return 0xfa80;
    case 8: return 0xf4d3;
    case 9: return 0x0;
    case 10: return 0xf81f;
    case 11: return 0x9111;
    case 12: return 0xfd4b;
    case 13: return 0x1f54;
    case 14: return 0x6152;
    case 15: return 0xff80;
    case 16: return 0xad55;
    case 17: return 0x3942;
    case 18: return 0x7b0f;
    case 19: return 0xcfd3;
    case 20: return 0xcfd4;
    case 21: return 0x633f;
    }
    return color;
}

/* getNormalColor4 0x45b18, 288 bytes */
int getNormalColor4(int color) {
    switch (color) {
    case 0xedef: return 0;
    case 0xffff: return 1;
    case 0x4f9f: return 2;
    case 0xff8d: return 3;
    case 0xf483: return 4;
    case 0x9fc1: return 5;
    case 0xcc1f: return 6;
    case 0xfa80: return 7;
    case 0xf4d3: return 8;
    case 0x0: return 9;
    case 0xf81f: return 10;
    case 0x9111: return 11;
    case 0xfd4b: return 12;
    case 0x1f54: return 13;
    case 0x6152: return 14;
    case 0xff80: return 15;
    case 0xad55: return 16;
    case 0x3942: return 17;
    case 0x7b0f: return 18;
    case 0xcfd3: return 19;
    case 0xcfd4: return 20;
    case 0x633f: return 21;
    }
    return color;
}
typedef struct { void *pixels; void *unknown; short width, height; }
 Image;
#ifndef C2R_PORT
extern char *strcpy(char *,const char *);
extern unsigned strlen(const char *);
#endif
extern int WINEsetString(const void *,int,int,int,int,int,int,void *);


/* TextDrawFont 0x45c38, 268 bytes */
void TextDrawFont(const char *text,int x,int y,int foreground,int background,int unused,int vertical,int horizontal) {
    char buffer[255];
    if (text) {
        strcpy(buffer,text);
        int size = strlen(buffer);
        int color = getNormalColor4(foreground);
        int shadow = getNormalColor4(background);
        int count = WINEsetString(buffer,size,0,color,shadow,horizontal,vertical,textBmp.data);
        if (count > 0) {
            int width = WINEgetStrLen();
            if (width > 0) {
                if (horizontal == 1) x -= width / 2;
                else if (horizontal == 2) x -= width;
            }
            if (vertical == 1) y -= 10;
            int cx = RelPos.values[0], cy = RelPos.values[1];
            if (width > 0) {
                void *image = textBmp.data;
                int alpha = graphicContext.words[8];
                void *screen = getOffScreen();
                WINE_DrawImageFaster_Buf4(image,x-cx+1,y-cy,width+20,24,0,0,0,count/96,alpha,screen);
            }
        }
    }
}
extern int GetScreenSizeX(void);
extern int GetScreenSizeY(void);
extern IntPair RelPos;
extern GraphicContext graphicContext;
extern unsigned char Font0HSize;
  /* glyph rows drawn; PutHan forces 12 */
extern unsigned char FontHSize;
   /* glyph height */
extern unsigned char FontWSize;
   /* glyph width */
extern unsigned short ExColor;
    /* gradient end colour, 0 = none */

#define TRANSPARENT 0xf81f
/* Bit n of a packed 1-bit glyph, least significant bit first. */
#define GLYPH_BIT(glyph, n) ((glyph)[(n) / 8] >> ((n) % 8) & 1)
/* Mix colour c into screen pixel old: channel * inverse + c's channel * alpha, / 256.
   old is evaluated once per channel. */
#define BLEND565(old, c, alpha, inverse) \
    (((((old) >> 11) * (inverse) + ((c) >> 11 & 31) * (alpha)) >> 8 & 31) << 11 \
     | (((old) >> 6 & 31) * (inverse) + ((c) >> 6 & 31) * (alpha)) >> 8 << 6 \
     | (((old) & 31) * (inverse) + ((c) & 31) * (alpha)) >> 8)

/* Draw one 12-row Korean glyph at (x, y), each bit as a scale x scale block
   of color (blended by the context alpha; ExColor shades the rows towards it),
   with a one-pixel outline around the set bits when scale is 1. Pixels of
   colour TRANSPARENT are not drawn; an outline of TRANSPARENT is none. */
void PutHan(int x, int y, const unsigned char *glyph, int color, int outline, int scale)
{
    unsigned short base = color;
    int offsetY;
    unsigned context;
    unsigned short *dest;
    unsigned char alpha, inverse;
    int red, green, pixel;
    int i, j, bit, dx, dy;

    x -= RelPos.values[0];
    offsetY = RelPos.values[1];
    context = graphicContext.words[8];
    if (x > GetScreenSizeX())
        return;
    y -= offsetY;
    if (y > GetScreenSizeY() + 12 || x < -12 || y < -12)
        return;
    dest = getOffScreen()->pixels;
    if (Font0HSize != 12)
        Font0HSize = 12;
    alpha = context;
    red = base >> 11;
    inverse = ~alpha;
    green = base >> 6 & 31;
    for (j = 0; j < Font0HSize; j++) {
        dy = j * scale;
        if (y + dy + 1 < GetScreenSizeY() && y + dy > 0) {
            if (ExColor != 0) {
                /* shade this row towards ExColor; blue comes from the original colour */
                color = (red + j * ((ExColor >> 11) - red) / FontHSize) << 11
                    | (green + j * ((ExColor >> 6 & 31) - green) / FontHSize) << 6;
                color |= (base & 31) + j * ((ExColor & 31) - (base & 31)) / FontHSize;
            }
            for (i = 0; i < FontWSize; i++) {
                dx = i * scale;
                if (x + dx + 1 < GetScreenSizeX() && x + dx > 0) {
                    bit = j * FontWSize + i;
                    if (GLYPH_BIT(glyph, bit)) {
                        if (color != TRANSPARENT) {
                            if (alpha != 255) {
                                dest[GetScreenSizeX() * (y + dy) + x + dx] =
                                    BLEND565(dest[(y + dy) * GetScreenSizeX() + x + dx], color, alpha, inverse);
                                if (scale > 1) {
                                    dest[(y + dy) * GetScreenSizeX() + x + dx + 1] =
                                        dest[(y + dy) * GetScreenSizeX() + x + dx];
                                    dest[(y + dy + 1) * GetScreenSizeX() + x + dx] =
                                        dest[(y + dy) * GetScreenSizeX() + x + dx];
                                    dest[(y + dy + 1) * GetScreenSizeX() + x + dx + 1] =
                                        dest[(y + dy) * GetScreenSizeX() + x + dx];
                                }
                            } else {
                                dest[(y + dy) * GetScreenSizeX() + x + dx] = color;
                                if (scale > 1) {
                                    dest[(y + dy) * GetScreenSizeX() + x + dx + 1] = color;
                                    dest[(y + dy + 1) * GetScreenSizeX() + x + dx] = color;
                                    dest[(y + dy + 1) * GetScreenSizeX() + x + dx + 1] = color;
                                }
                            }
                        }
                        if (outline == TRANSPARENT)
                            continue;
                        /* the same blend as BLEND565 but without masking the red term */
                        if (alpha == 255)
                            pixel = outline;
                        else
                            pixel = ((dest[(y + j) * GetScreenSizeX() + x + i] >> 11) * inverse + (outline >> 11 & 31) * alpha) >> 8 << 11
                                | ((dest[(y + j) * GetScreenSizeX() + x + i] >> 6 & 31) * inverse + (outline >> 6 & 31) * alpha) >> 8 << 6
                                | ((dest[(y + j) * GetScreenSizeX() + x + i] & 31) * inverse + (outline & 31) * alpha) >> 8;
                        if (scale < 2) {
                            if (i == 0)
                                dest[(y + j) * GetScreenSizeX() + x + i - 1] = pixel;
                            else if (!GLYPH_BIT(glyph, bit - 1))
                                dest[(y + j) * GetScreenSizeX() + x + i - 1] = pixel;
                            if (i == FontWSize - 1)
                                dest[(y + j) * GetScreenSizeX() + x + i + 1] = pixel;
                            else if (!GLYPH_BIT(glyph, bit + 1))
                                dest[(y + j) * GetScreenSizeX() + x + i + 1] = pixel;
                            if (j == 0)
                                dest[(y - 1) * GetScreenSizeX() + x + i] = pixel;
                            else if (!GLYPH_BIT(glyph, bit - FontWSize))
                                dest[(y + j - 1) * GetScreenSizeX() + x + i] = pixel;
                            if (j == FontHSize - 1)
                                dest[(y + j + 1) * GetScreenSizeX() + x + i] = pixel;
                            else if (!GLYPH_BIT(glyph, bit + FontWSize))
                                dest[(y + j + 1) * GetScreenSizeX() + x + i] = pixel;
                        }
                    }
                }
            }
        }
    }
}
extern void *getDPtr(void *allocation);
#ifndef C2R_PORT
extern void *memcpy(void *dest, const void *src, unsigned n);
#endif
   /* glyph height */
extern unsigned char FontWASCII;
  /* ASCII glyph width */
extern unsigned char ByteperFontASCII;
  /* bytes per ASCII glyph */

/* A loaded font: the resolved data pointer and the allocation it comes from. */
typedef struct FontData {
    void *data;
    void *allocation;
}
 FontData;


/* Draw ASCII glyph ch at (x, y) like PutHan: each bit as a scale x scale
   block of color (context alpha, ExColor row shading) with a one-pixel outline
   when scale is 1. Glyphs 0x1d and 0x1f get no left outline, and the outline
   right of column 5 is always drawn. */
void PutEng(int x, int y, int ch, int color, int outline, int scale)
{
    unsigned short base = color;
    unsigned char glyph[16];
    unsigned context;
    unsigned short *dest;
    unsigned char alpha, inverse;
    int red, green, pixel;
    int i, j, bit, dx, dy;

    EngFont.data = getDPtr(EngFont.allocation);
    memcpy(glyph, (unsigned char *)getDPtr(EngFont.allocation) + ch * ByteperFontASCII, ByteperFontASCII);
    x -= RelPos.values[0];
    y -= RelPos.values[1];
    if (Font0HSize != 12)
        Font0HSize = 12;
    context = graphicContext.words[8];
    alpha = context;
    inverse = ~alpha;
    dest = getOffScreen()->pixels;
    red = base >> 11;
    green = base >> 6 & 31;
    for (j = 0; j < FontHSize; j++) {
        dy = j * scale;
        if (ExColor != 0) {
            /* shade this row towards ExColor; blue comes from the original colour */
            color = (red + j * ((ExColor >> 11) - red) / FontHSize) << 11
                | (green + j * ((ExColor >> 6 & 31) - green) / FontHSize) << 6;
            color |= (base & 31) + j * ((ExColor & 31) - (base & 31)) / FontHSize;
        }
        if (y + dy + 1 < GetScreenSizeY() && y + dy > 0) {
            for (i = 0; i < FontWASCII; i++) {
                dx = i * scale;
                bit = j * FontWASCII + i;
                if (x + dx + 1 < GetScreenSizeX() && x + dx > 0) {
                    if (GLYPH_BIT(glyph, bit)) {
                        if (color != TRANSPARENT) {
                            if (alpha != 255) {
                                dest[GetScreenSizeX() * (y + dy) + x + dx] =
                                    BLEND565(dest[(y + dy) * GetScreenSizeX() + x + dx], color, alpha, inverse);
                                if (scale > 1) {
                                    dest[(y + dy) * GetScreenSizeX() + x + dx + 1] =
                                        dest[(y + dy) * GetScreenSizeX() + x + dx];
                                    dest[(y + dy + 1) * GetScreenSizeX() + x + dx] =
                                        dest[(y + dy) * GetScreenSizeX() + x + dx];
                                    dest[(y + dy + 1) * GetScreenSizeX() + x + dx + 1] =
                                        dest[(y + dy) * GetScreenSizeX() + x + dx];
                                }
                            } else {
                                dest[(y + dy) * GetScreenSizeX() + x + dx] = color;
                                if (scale > 1) {
                                    dest[(y + dy) * GetScreenSizeX() + x + dx + 1] = color;
                                    dest[(y + dy + 1) * GetScreenSizeX() + x + dx] = color;
                                    dest[(y + dy + 1) * GetScreenSizeX() + x + dx + 1] = color;
                                }
                            }
                        }
                        if (outline == TRANSPARENT)
                            continue;
                        /* the same blend as BLEND565 but without masking the red term */
                        if (alpha == 255)
                            pixel = outline;
                        else
                            pixel = ((dest[(y + j) * GetScreenSizeX() + x + i] >> 11) * inverse + (outline >> 11 & 31) * alpha) >> 8 << 11
                                | ((dest[(y + j) * GetScreenSizeX() + x + i] >> 6 & 31) * inverse + (outline >> 6 & 31) * alpha) >> 8 << 6
                                | ((dest[(y + j) * GetScreenSizeX() + x + i] & 31) * inverse + (outline & 31) * alpha) >> 8;
                        if (scale < 2) {
                            if (ch != 0x1d && ch != 0x1f) {
                                if (i == 0)
                                    dest[(y + j) * GetScreenSizeX() + x + i - 1] = pixel;
                                else if (!GLYPH_BIT(glyph, bit - 1))
                                    dest[(y + j) * GetScreenSizeX() + x + i - 1] = pixel;
                            }
                            if (i == 5)
                                dest[(y + j) * GetScreenSizeX() + x + i + 1] = pixel;
                            else if (!GLYPH_BIT(glyph, bit + 1))
                                dest[(y + j) * GetScreenSizeX() + x + i + 1] = pixel;
                            if (j == 0)
                                dest[(y - 1) * GetScreenSizeX() + x + i] = pixel;
                            else if (!GLYPH_BIT(glyph, bit - FontWASCII))
                                dest[(y + j - 1) * GetScreenSizeX() + x + i] = pixel;
                            if (j == 11)
                                dest[(y + j + 1) * GetScreenSizeX() + x + i] = pixel;
                            else if (!GLYPH_BIT(glyph, bit + FontWASCII))
                                dest[(y + j + 1) * GetScreenSizeX() + x + i] = pixel;
                        }
                    }
                }
            }
        }
    }
}
/* New leaves in ..0x70000. Layouts follow the Thumb bodies. */
extern unsigned char DropItem[];
/* Direct record subscripts keep the target's in-loop index * 0x114 multiply;
   a pointer walk lets ivopts strength-reduce the address instead. */


extern unsigned char TempSavedItem[];
extern unsigned char I_OBJ[];
extern unsigned char *ptitleval;
extern int tempsaveditemcount;
extern int GetItCount(const unsigned char *item);
extern void SetItCount(const unsigned char *item, int count);
extern void CallPopup(int kind, int first, int second);
extern void ImageFree(Image24 *image);
extern Image24 I_MapUI[];
struct TempKindRow {
    unsigned char gap[4];
    unsigned char kind;
    unsigned char pad;
    unsigned char number;
};

int str_len(const void *input, int flag) {
    const unsigned char *text = input;
    int index = 0;
    int removed = 0;
    int next;
    unsigned char ch;
    /* next stays live across the null test, so the scan computes it before the branch. */
    while (ch = text[index], next = index + 1, ch != 0) {
        unsigned char mark = text[next - 1];
        if (mark == 124) {
            unsigned char code = text[next];
            unsigned digit = (unsigned)code - 48;
            if (digit <= 9) {
                unsigned second = (unsigned)text[next + 1] - 48;
                if (second <= 9) {
                    next = index + 3;
                    removed += 3;
                } else {
                    removed += 1;
                }
            } else if (code == 99) {
                unsigned second = (unsigned)text[next + 1] - 48;
                if (second <= 9) {
                    unsigned third = (unsigned)text[next + 2] - 48;
                    if (third <= 9) {
                        next = index + 4;
                        removed += 4;
                    } else {
                        removed += 1;
                    }
                } else {
                    removed += 1;
                }
            } else {
                removed += 1;
            }
        }
        index = next;
    }
    if (flag == 1) return index;
    return index - removed;
}
extern int WINEgetStrWidth(const char *, unsigned, int, int);

/* str_width (0x468ac, 432 B): pixel width of a string in the map font. `|N`/`|cNN` colour codes and
 * `<b>`/`</b>` tags take no width; UTF-8 sequences (languages 2 and 3) or bytes >= 160 count as wide. */
int str_width(const void *input, int scale) {
    const unsigned char *text = input;
    if (nMapFontFlag == 1) {
        if (text) {
            if (scale == 3) scale = 2;
            int i = 0, width = 0;
            unsigned language = (unsigned)nLanguage;
            unsigned wide = Font0WSize;
            unsigned ascii = Font0WASCII;
            unsigned char c;
            int next;
            for (; next = i + 1, text[i]; i = next) {
                if (text[next] == '|' && (unsigned)(text[next + 1] - '0') < 10) next = i + 3;
                c = text[next - 1];
                if (c == '|') {
                    if ((unsigned)(text[next] - '0') < 10) {
                        if ((unsigned)(text[next + 1] - '0') < 10) next += 2;
                    } else if (text[next] == 'c' && (unsigned)(text[next + 1] - '0') < 10 &&
                               (unsigned)(text[next + 2] - '0') < 10) {
                        next += 3;
                    }
                    continue;
                }
                if (c == '<') {
                    unsigned char tail;
                    if (text[next] == 'b') {
                        tail = text[next + 1];
                        if (tail == '>') {
                            next += 2;
                            continue;
                        }
                    } else {
                        if (text[next] != '/') goto normal_char;
                        if (text[next + 1] == 'b' && text[next + 2] == '>') {
                            next += 3;
                            continue;
                        }
                        tail = text[1 + next];
                        if (tail == 'b') {
                            if (text[next + 2]) goto normal_char;
                            goto skip2;
                        }
                    }
                    if (tail) goto normal_char;
                    next++;
                    continue;
                }
            normal_char:
                /* Unmatched '<' tags land here as plain characters. Jump threading copies the language test
                 * for that path (c == '<' is known to be below 160), which gives retail's second test. */
                if (language <= 1) {
                    if (c >= 160) {
                        width += wide;
                        next++;
                    } else {
                        width += ascii;
                    }
                } else if (language == 2 || language == 3) {
                    if ((signed char)c >= 0) {
                        width += ascii;
                    } else if ((unsigned char)(c + 64) < 32 && (unsigned char)(text[next] - 128) < 64) {
                        width += wide;
                        next++;
                    } else if ((unsigned char)(c + 32) < 16 && (unsigned char)(text[next] - 128) < 64 &&
                               (unsigned char)(text[next + 1] - 128) < 64) {
                        width += wide;
                    skip2:
                        next += 2;
                    } else if ((unsigned char)(c + 16) < 8 && (unsigned char)(text[next] - 128) < 64 &&
                               (unsigned char)(text[next + 1] - 128) < 64 && (unsigned char)(text[next + 2] - 128) < 64) {
                        width += wide;
                        next += 3;
                    } else {
                        width += ascii;
                    }
                }
            }
            return width * scale;
        }
    } else if (text) return WINEgetStrWidth((const char *)text, strlen((const char *)text), scale, 0);
    return 0;
}
extern int str_width(const void *input, int scale);
extern int GetScreenSizeX(void), GetScreenSizeY(void);

/* TextDraw 0x46a5c, 168 bytes */
void TextDraw(const char * text, int x, int y, int color, int outline, int font, int align) {
    int width = str_width(text, font);
    int offset = RelPos.values[0];
    int other_width = str_width(text, font);
    int other_offset = RelPos.values[0];
    int top = RelPos.values[1];
    if (~ top + (y + Font0HSize) < 0) {
        return;
    }
    int height = GetScreenSizeY();
    if (y - top > height) {
        return;
    }
    int edge = x + ((2 - align) * other_width) / 2;
    int position = other_offset + 1;
    if (edge - position < 0) {
        return;
    }
    int screen = GetScreenSizeX();
    if (x - (align * width) / 2 - offset > screen) {
        return;
    }
    TextDrawFont(text, x, y, color, outline, 0, font, align);
}
/* Small leaves in ..0x70000. Guest types exist to match the
   original Thumb bodies; they are not a host ABI. */
extern void MakePacket(int arg, int kind);
extern void ClosePopup(void);
extern void MC_netSocketClose(int fd);
extern void MC_netClose(void);
extern void MC_knlFree(void *block);
extern void *MC_knlAlloc(int size);
extern void KeyUpgradeItem2(int key);
extern void KeyShortCut(int key);
extern void SetMenuStateVal(int value, int slot);
extern void FreeMainUI(void);
extern void KeyCellAuctionSetGold(int key);
extern void KeyChroItemBuy(int key);
extern void KeyMoveDungeon(int key);
extern void SetMapMovewithFade(int map, int a, int b, int c, int fade);
extern void KeyUseBag(int key);
extern void KeyMainMenuQuest(int key);
extern void KeySendItem(int key);
extern void KeySendGold(int key);
extern int GetTouchArea(int x, int y);
extern int getSubQuestCount(void);
extern int GetItemKindCount(int kind);
extern int GetItemSlotNum(int kind, int number);
extern void setAlpha(int value);
extern int nNetRequestDelay[4];
extern FileAllocation pTitleStr;
extern unsigned char Ani12[];
extern Image24 I_Info, I_Infobg, I_SHORTCUT[];
int png_read_int(const unsigned char *data, int offset);
int GetMagicGiveCount(const unsigned char *item);
void Free(FileAllocation *block);
void ImageFree(Image24 *image);

void TextDrawBold(const char *text, int x, int y, int color, int scale, int align) {
    TextDraw(text, x, y, color, 0xf81f, scale, align);
}
#ifndef C2R_PORT
typedef unsigned int size_t;
extern void *memset(void *, int, size_t);
#endif
/* Forced line breaks ("\r\n" or "/n") mark the line length with these
   values: one after text, one on an empty line. */
#define LINE_BREAK 10000
#define EMPTY_LINE_BREAK 10001
#define IS_LINE_BREAK(length) ((length) == LINE_BREAK || (length) == EMPTY_LINE_BREAK)
#define IS_DIGIT(c) ((c) >= '0' && (c) <= '9')
/* A UTF-8 continuation byte, 10xxxxxx. */
#define IS_UTF8_TRAIL(b) ((unsigned char)(b) >= 0x80 && (unsigned char)(b) < 0xc0)

/* TextDrawSentence 0x46b1c, 1620 bytes: draws text wrapped to width, one
   TextDraw per line, skipping lines outside the visible range, and returns
   the number of lines.  With center set to 1 the text is first measured so it
   can be centred on y as well as on x.  "|NN" colour codes are copied whole. */
int TextDrawSentence(char *text, int x, int y, int width, int lineHeight, int color,
                     int outline, int hideCode, int windowEnd, int windowOffset, int scale,
                     int center)
{
    char line[100];
    int textLength;
    int offset;
    int i;
    int length;
    int lines;
    int lineWidth;
    unsigned char c;

    textLength = str_len(text, 1);
    offset = 0;
    if (center == 1) {
        memset(line, 0, 100);
        lines = 0;
        length = 0;
        i = 0;
        while (i < textLength) {
            c = text[i];
            if ((c == '\r' && text[i + 1] == '\n') || (c == '/' && text[i + 1] == 'n')) {
                i += 2;
                if (length == 0)
                    length = EMPTY_LINE_BREAK;
                else
                    length = LINE_BREAK;
            } else if (i + 2 < textLength && c == '|' && IS_DIGIT(text[i + 1])
                       && IS_DIGIT(text[i + 2])) {
                line[length++] = text[i++];
                line[length++] = text[i++];
                line[length++] = text[i++];
            } else if (nLanguage == 0 || nLanguage == 1) {
                if (c > 160) {
                    line[length++] = text[i++];
                    line[length++] = text[i++];
                } else {
                    line[length++] = text[i++];
                }
            } else if (nLanguage == 2 || nLanguage == 3) {
                if (c & 0x80) {
                    if (c >= 0xc0 && c < 0xe0
                        && IS_UTF8_TRAIL(text[i + 1])) {
                        line[length++] = text[i++];
                        line[length++] = text[i++];
                    } else if (c >= 0xe0 && c < 0xf0
                               && IS_UTF8_TRAIL(text[i + 1]) && IS_UTF8_TRAIL(text[i + 2])) {
                        line[length++] = text[i++];
                        line[length++] = text[i++];
                        line[length++] = text[i++];
                    } else if (c >= 0xf0 && c < 0xf8
                               && IS_UTF8_TRAIL(text[i + 1]) && IS_UTF8_TRAIL(text[i + 2])
                               && IS_UTF8_TRAIL(text[i + 3])) {
                        line[length++] = text[i++];
                        line[length++] = text[i++];
                        line[length++] = text[i++];
                        line[length++] = text[i++];
                    } else {
                        line[length++] = text[i++];
                    }
                } else {
                    line[length++] = text[i++];
                }
            }
            lineWidth = str_width(line, scale);
            if (IS_LINE_BREAK(length) || lineWidth >= width - 15) {
                if (text[i] == '\r' && text[i + 1] == '\n' && !IS_LINE_BREAK(length))
                    i += 2;
                if (text[i] == ' ' || text[i] == '.' || text[i] == '?')
                    i++;
                if (lineWidth > 0)
                    lines++;
                memset(line, 0, 100);
                length = 0;
            }
        }
        if (length != 0)
            lines++;
        offset = lineHeight * lines / 2;
    }
    memset(line, 0, 100);
    lines = 0;
    length = 0;
    i = 0;
    if (nLanguage == 0 || nLanguage == 1) {
        while (i < textLength) {
            c = text[i];
            if ((c == '\r' && text[i + 1] == '\n') || (c == '/' && text[i + 1] == 'n')) {
                i += 2;
                if (length == 0)
                    length = EMPTY_LINE_BREAK;
                else
                    length = LINE_BREAK;
            } else if (i + 2 < textLength && c == '|' && IS_DIGIT(text[i + 1])
                       && IS_DIGIT(text[i + 2])) {
                line[length++] = text[i++];
                line[length++] = text[i++];
                line[length++] = text[i++];
            } else if (c > 160) {
                line[length++] = text[i++];
                line[length++] = text[i++];
            } else {
                line[length++] = text[i++];
            }
            lineWidth = str_width(line, scale);
            if (IS_LINE_BREAK(length) || lineWidth >= width - 15) {
                if (text[i] == '\r' && text[i + 1] == '\n' && !IS_LINE_BREAK(length))
                    i += 2;
                if (text[i] == ' ' || text[i] == '.' || text[i] == '?')
                    i++;
                if (windowEnd >= lines && lines + windowOffset >= 0 && hideCode != 999) {
                    if (center == 0)
                        TextDraw(line, x, y + lineHeight * lines - offset, getNormalColor(color),
                                 getNormalColor(outline), scale, 0);
                    else
                        TextDraw(line, x - lineWidth / 2, y + lineHeight * lines - offset,
                                 getNormalColor(color), getNormalColor(outline), scale, 0);
                }
                if (lineWidth > 0)
                    lines++;
                memset(line, 0, 100);
                length = 0;
            }
        }
    } else if (nLanguage == 2 || nLanguage == 3) {
        while (i < textLength) {
            c = text[i];
            if ((c == '\r' && text[i + 1] == '\n') || (c == '/' && text[i + 1] == 'n')) {
                i += 2;
                if (length == 0)
                    length = EMPTY_LINE_BREAK;
                else
                    length = LINE_BREAK;
            } else if (i + 2 < textLength && c == '|' && IS_DIGIT(text[i + 1])
                       && IS_DIGIT(text[i + 2])) {
                line[length++] = text[i++];
                line[length++] = text[i++];
                line[length++] = text[i++];
            } else if (c & 0x80) {
                if (c >= 0xc0 && c < 0xe0
                    && IS_UTF8_TRAIL(text[i + 1])) {
                    line[length++] = text[i++];
                    line[length++] = text[i++];
                } else if (c >= 0xe0 && c < 0xf0
                           && IS_UTF8_TRAIL(text[i + 1]) && IS_UTF8_TRAIL(text[i + 2])) {
                    line[length++] = text[i++];
                    line[length++] = text[i++];
                    line[length++] = text[i++];
                } else if (c >= 0xf0 && c < 0xf8
                           && IS_UTF8_TRAIL(text[i + 1]) && IS_UTF8_TRAIL(text[i + 2])
                           && IS_UTF8_TRAIL(text[i + 3])) {
                    line[length++] = text[i++];
                    line[length++] = text[i++];
                    line[length++] = text[i++];
                    line[length++] = text[i++];
                } else {
                    line[length++] = text[i++];
                }
            } else {
                line[length++] = text[i++];
            }
            lineWidth = str_width(line, scale);
            if (IS_LINE_BREAK(length) || lineWidth >= width - 15) {
                if (text[i] == '\r' && text[i + 1] == '\n' && !IS_LINE_BREAK(length))
                    i += 2;
                if (text[i] == ' ' || text[i] == '.' || text[i] == '?')
                    i++;
                if (windowEnd >= lines && lines + windowOffset >= 0 && hideCode != 999) {
                    if (center == 0)
                        TextDraw(line, x, y + lineHeight * lines - offset, getNormalColor(color),
                                 getNormalColor(outline), scale, 0);
                    else
                        TextDraw(line, x - lineWidth / 2, y + lineHeight * lines - offset,
                                 getNormalColor(color), getNormalColor(outline), scale, 0);
                }
                if (lineWidth > 0)
                    lines++;
                memset(line, 0, 100);
                length = 0;
            }
        }
    }
    if (length != 0) {
        if (windowEnd >= lines && lines + windowOffset >= 0 && hideCode != 999) {
            lineWidth = str_width(line, m_scale);
            if (center == 0)
                TextDraw(line, x, y + lineHeight * lines - offset, getNormalColor(color),
                         getNormalColor(outline), scale, 0);
            else
                TextDraw(line, x - lineWidth / 2, y + lineHeight * lines - offset,
                         getNormalColor(color), getNormalColor(outline), scale, 0);
        }
        lines++;
    }
    return lines;
}

/* TextDraw_OL 0x47170, 176 bytes */
void TextDraw_OL(const char * text, int x, int y, int color, int outline, unsigned char mode, int font, int align) {
    int width = str_width(text, font);
    int offset = RelPos.values[0];
    int other_width = str_width(text, font);
    int other_offset = RelPos.values[0];
    int top = RelPos.values[1];
    if (~ top + (y + Font0HSize) < 0) {
        return;
    }
    int height = GetScreenSizeY();
    if (y - top > height) {
        return;
    }
    int edge = x + ((2 - align) * other_width) / 2;
    int position = other_offset + 1;
    if (edge - position < 0) {
        return;
    }
    int screen = GetScreenSizeX();
    if (x - (align * width) / 2 - offset > screen) {
        return;
    }
    TextDrawFont(text, x, y, color, outline, mode, font, align);
}

void TextDraw_S(const char *text, int x, int y, int unused) {
    TextDraw_OL(text, x + RelPos.values[0], y + RelPos.values[1], 0xffff, 0xf81f, 0, 1, 0);
    (void)unused;
}
extern int FileOpen(const char *path, int mode);
extern int WMI_Decode(Byte *data, int unused, unsigned short **pixels, unsigned short **colors, unsigned short *width, unsigned short *height);

/* TextDraw_F 0x47254, 54 bytes */
void TextDraw_F(const char *x, int y, int text, int color, int color2, int extra, int tail) {
    int primary = getNormalColor(color);
    int secondary = getNormalColor(color2);
    TextDraw_OL(x, y, text, primary, secondary, 0, extra, tail);
}
extern int nSliceFlag, nSliceStPos, nSliceTimer, globalfontcolor;
extern void WINEsetGlobalColor(int);

/* TextDrawSlice 0x4728c, 1096 bytes: draws text that fits within width, or
   scrolls a too-long text through a width-wide window. nSliceStPos is the
   first character shown, nSliceFlag the direction (1 forward, 2 back) and
   nSliceTimer the frames since the last step. "|NN" colour codes before the
   window are kept so the visible part keeps its colour.
   The scan is one else-if chain (retail keeps the i > 0 / i > 1 tests of the
   stepping-back cases unsimplified). The scroll-timer tail is reached by goto,
   like the newline/append gotos of DrawDescriptA.
   Two things fix retail's tail layout at -Os. First the statement order of the
   labelled tails: done, clear, stepBack, timer. It numbers the tail blocks the
   way IRA then wants them, so the timer block keeps the cached nSliceFlag
   pointer in r2 and the step-back reloads nSliceStPos into r3. Second the
   shared direction store: both direction changes (2 from the drawn-frame path,
   1 from the step-back body) leave through the single
   `nSliceFlag = nextDirection;` at retail 0x47636, which has two entry points -
   the drawn-frame path branches to it with 2 already in r3, the step-back
   falls into it after setting nextDirection = 1. The changeDirection label
   sits on that store for that reason: with a separate label block GCC hoists
   the `movs r3,#1` in front of the nSliceStPos test and needs another register
   for the reload, which costs 6 bytes.
   Retail's exit block emits `movs r0,#0` before the stack check, so the
   original returns int 0 (no shared header declares this function). */
int TextDrawSlice(char *text, int x, int y, int width, int grade, int color, int scale)
{
    char line[100];
    int i;
    int length;
    unsigned char c, tens;
    int nextDirection;

    if (width - 14 <= str_width(text, scale)) {
        memset(line, 0, 100);
        if (nSliceFlag == 0) {
            nSliceFlag = 1;
            nSliceStPos = 0;
        }
        i = 0;
        length = 0;
        while (i < str_len(text, 1)) {
            if (nSliceStPos > i) {
                c = text[i];
                if (c == '|') {
                    tens = text[i + 1];
                    if (IS_DIGIT(tens) && IS_DIGIT(text[i + 2])) {
                        line[length++] = c;
                        line[length++] = tens;
                        line[length++] = text[i + 2];
                        i += 3;
                    } else {
                        line[length++] = '|';
                        i++;
                    }
                } else {
                    i++;
                }
            } else if (nSliceFlag == 1 && nSliceStPos == i && text[i] == '|' && IS_DIGIT(text[i + 1])
                       && IS_DIGIT(text[i + 2])) {
                line[length++] = text[i];
                line[length++] = text[i + 1];
                line[length++] = text[i + 2];
                i += 3;
            } else if (nSliceFlag == 2 && i > 1 && IS_DIGIT(text[i]) && IS_DIGIT(text[i - 1]) && text[i - 2] == '|') {
                line[length++] = text[i - 2];
                line[length++] = text[i - 1];
                line[length++] = text[i];
                i += 1;
            } else if (nSliceFlag == 2 && i > 0 && IS_DIGIT(text[i]) && text[i - 1] == '|' && IS_DIGIT(text[i + 1])) {
                line[length++] = text[i - 1];
                line[length++] = text[i];
                line[length++] = text[i + 1];
                i += 2;
            } else if (nSliceFlag == 2 && i > 1 && text[i] == '|' && IS_DIGIT(text[i + 1]) && IS_DIGIT(text[i + 2])) {
                line[length++] = text[i];
                line[length++] = text[i + 1];
                line[length++] = text[i + 2];
                i += 3;
            } else {
                if (nLanguage == 0 || nLanguage == 1) {
                    c = text[i];
                    if (c > 160) {
                        line[length++] = text[i++];
                        line[length++] = text[i++];
                    } else {
                        line[length++] = text[i++];
                    }
                } else if (nLanguage == 2 || nLanguage == 3) {
                    c = text[i];
                    if (c & 0x80) {
                        if (c >= 0xc0 && c < 0xe0
                            && IS_UTF8_TRAIL(text[i + 1])) {
                            line[length++] = text[i++];
                            line[length++] = text[i++];
                        } else if (c >= 0xe0 && c < 0xf0
                                   && IS_UTF8_TRAIL(text[i + 1]) && IS_UTF8_TRAIL(text[i + 2])) {
                            line[length++] = text[i++];
                            line[length++] = text[i++];
                            line[length++] = text[i++];
                        } else if (c >= 0xf0 && c < 0xf8
                                   && IS_UTF8_TRAIL(text[i + 1]) && IS_UTF8_TRAIL(text[i + 2])
                                   && IS_UTF8_TRAIL(text[i + 3])) {
                            line[length++] = text[i++];
                            line[length++] = text[i++];
                            line[length++] = text[i++];
                            line[length++] = text[i++];
                        } else {
                            line[length++] = text[i++];
                        }
                    } else {
                        line[length++] = text[i++];
                    }
                }
            }
            /* The original measures the line once and discards the result. */
            str_width(line, m_scale);
            if (length == LINE_BREAK || str_width(line, m_scale) >= width - 15) {
                TextDraw_F(line, x, y, grade, color, m_scale, 0);
                goto timer;
            }
        }
        if (length != 0) {
            TextDraw_F(line, x, y, grade, color, m_scale, 0);
            if (nSliceFlag == 1) {
                nSliceTimer = 0;
                nextDirection = 2;
                goto changeDirection;
            }
        }
        goto timer;
    } else {
        TextDraw_F(text, x, y, grade, color, m_scale, 0);
        nSliceFlag = nSliceStPos = 0;
    }
done:
    WINEsetGlobalColor(-1);
    globalfontcolor = -1;
    return 0;
clear:
    memset(line, 0, 100);
    goto done;
stepBack:
    if (nSliceStPos > 0) {
        if (nSliceStPos != 1 && text[nSliceStPos - 2] == '|' && IS_DIGIT(text[nSliceStPos - 1])
            && IS_DIGIT(text[nSliceStPos]))
            nSliceStPos -= 2;
        else
            nSliceStPos--;
        if (nSliceStPos != 0)
            goto clear;
        nextDirection = 1;
changeDirection:
        nSliceFlag = nextDirection;
        goto clear;
    } else {
        nSliceStPos = 0;
        nSliceFlag = 1;
    }
    goto clear;
timer:
    if (nSliceTimer < 10) {
        nSliceTimer++;
        goto clear;
    }
    nSliceTimer = 0;
    if (nSliceFlag == 1) {
        if (nSliceStPos < str_len(text, 1)) {
            if (nSliceStPos < str_len(text, 1) - 3
                && text[nSliceStPos] == '|'
                && IS_DIGIT(text[nSliceStPos + 1])
                && IS_DIGIT(text[nSliceStPos + 2]))
                nSliceStPos += 3;
            else
                nSliceStPos++;
        } else {
            nSliceStPos = 0;
        }
    } else if (nSliceFlag == 2)
        goto stepBack;
    goto clear;
}
#ifndef C2R_PORT
extern unsigned strlen(const char *text);
#endif
extern int WINEgetStrWidth(const char *text, unsigned length, int scale, int extra);

int str_widthA(char *text, int scale, int extra) {
    int width = 0;
    if (nMapFontFlag == 1) {
        width = str_width(text, scale);
    } else if (text != 0) {
        unsigned length = strlen(text);
        width = WINEgetStrWidth(text, length, scale, extra);
    }
    return width;
}

/* NextWord_width 0x4770c, 4 bytes */
int NextWord_width(const void *text, int scale) { return 0; }

/* TextDrawMultiLine 0x47710, 668 bytes: draws text wrapped to width, one
   TextDraw per line, and returns the number of lines drawn. */
int TextDrawMultiLine(char *text, int x, int y, int width, int lineHeight, int color,
                      int outline, unsigned char nextWordFactor, unsigned unusedArg, char center)
{
    char line[100];
    int i;
    int length;
    int lines;

    memset(line, 0, 100);
    lines = 0;
    i = 0;
    length = 0;
    for (;;) {
        if (i >= str_len(text, 1))
            break;
        unsigned char c;

        c = text[i];

        if ((c == '\r' && text[i + 1] == '\n') || (c == '/' && text[i + 1] == 'n')) {
            i += 2;
            length = LINE_BREAK;
        } else if (nLanguage == 0 || nLanguage == 1) {
            if (c > 160) {
                line[length++] = text[i++];
                line[length++] = text[i++];
            } else {
                line[length++] = text[i++];
            }
        } else if (nLanguage == 2 || nLanguage == 3) {
            if (c & 0x80) {
                if (c >= 0xc0 && c < 0xe0
                    && IS_UTF8_TRAIL(text[i + 1])) {
                    line[length++] = text[i++];
                    line[length++] = text[i++];
                } else if (c >= 0xe0 && c < 0xf0
                           && IS_UTF8_TRAIL(text[i + 1]) && IS_UTF8_TRAIL(text[i + 2])) {
                    line[length++] = text[i++];
                    line[length++] = text[i++];
                    line[length++] = text[i++];
                } else if (c >= 0xf0 && c < 0xf8
                           && IS_UTF8_TRAIL(text[i + 1]) && IS_UTF8_TRAIL(text[i + 2])
                           && IS_UTF8_TRAIL(text[i + 3])) {
                    line[length++] = text[i++];
                    line[length++] = text[i++];
                    line[length++] = text[i++];
                    line[length++] = text[i++];
                } else {
                    line[length++] = text[i++];
                }
            } else {
                line[length++] = text[i++];
            }
        }
        if (length == LINE_BREAK
            || str_width(line, m_scale) + nextWordFactor * NextWord_width(text + i + 1, m_scale) >= width - 15) {
            if (text[i] == '\r' && text[i + 1] == '\n' && length != LINE_BREAK)
                i += 2;
            if (text[i] == ' ' || text[i] == '.' || text[i] == '?')
                i++;
            if (center == 0)
                TextDraw(line, x, y + lineHeight * lines, color, outline, m_scale, 0);
            else
                TextDraw(line, x + width / 2, y + lineHeight * lines, color, outline, m_scale, 1);
            lines++;
            memset(line, 0, 100);
            length = 0;
        }
    }
    if (length != 0) {
        if (center == 0)
            TextDraw(line, x, y + lineHeight * lines, color, outline, m_scale, 0);
        else
            TextDraw(line, x + width / 2, y + 5 + lineHeight * lines, color, outline, m_scale, 1);
        lines++;
    }
    return lines;
}
#define UTF8_TRAIL(c) ((c) < 0 && (unsigned char)(c) < 0xc0)

/* Copy one display line; the caller supplies a zeroed output buffer. Languages 0/1 copy EUC-KR pairs
   (lead byte above 0xa0), languages 2/3 copy UTF-8 sequences. CR LF, a written backslash-n (one or two
   backslashes) and, in 2/3, "/n" end the line. */
char *getNextLine(const char *input, int width, char *output)
{
    const signed char *text = (const signed char *)input;
    char *line = output;
    int length = 0;
    int lineWidth, wordWidth;
    signed char c;
    if (text == 0)
        return 0;
    if (nLanguage == 0 || nLanguage == 1) {
        for (;;) {
            if (*text == 0)
                goto endText;
            c = *text;
            if (c == '\r') {
                if (text[1] == '\n')
                    goto afterLegacyCRLF;
            } else if (c == '\\') {
                if (text[1] == '\\') {
                    if (text[2] == 'n')
                        return (char *)text + 3;
                } else if (text[1] == 'n')
                    return (char *)text + 2;
            }
            if ((unsigned char)c > 160) {
                line[length++] = *text++;
                line[length++] = *text++;
            } else {
                text++;
                line[length] = c;
                length++;
            }
            lineWidth = str_width(line, m_scale);
            wordWidth = NextWord_width(text + 1, m_scale);
            if (lineWidth + wordWidth >= width)
                break;
        }
        if (*text == '\r') {
            if (text[1] == '\n')
                return (char *)text + 2;
            return (char *)text;
        }
        if (*text == '\\') {
            if (text[1] == '\\') {
                if (text[2] == 'n')
                    return (char *)text + 3;
                return (char *)text;
            }
            if (text[1] == 'n')
                return (char *)text + 2;
            return (char *)text;
        }
        switch (*text) {
        case ' ':
            text++;
            break;
        }
        return (char *)text;
    afterLegacyCRLF:
        return (char *)text + 2;
    } else if (nLanguage == 2 || nLanguage == 3) {
        while ((c = *text) != 0) {
            if (c == '\r') {
                if (text[1] == '\n') {
                lineBreak:
                    return (char *)text + 2;
                }
            } else if (c == '\\') {
                if (text[1] == '\\') {
                    if (text[2] == 'n')
                        return (char *)text + 3;
                } else if (text[1] == 'n')
                    return (char *)text + 2;
            } else if (c == '/') {
                if (text[1] == 'n')
                    return (char *)text + 2;
            }
            if (c >= 0) {
                line[length++] = *text++;
            } else {
                if ((unsigned char)c >= 0xc0 && (unsigned char)c < 0xe0
                    && UTF8_TRAIL(text[1])) {
                    line[length++] = *text++;
                    line[length++] = *text++;
                } else if ((unsigned char)c >= 0xe0 && (unsigned char)c < 0xf0
                           && UTF8_TRAIL(text[1]) && UTF8_TRAIL(text[2])) {
                    line[length++] = *text++;
                    line[length++] = *text++;
                    line[length++] = *text++;
                } else if ((unsigned char)c >= 0xf0 && (unsigned char)c < 0xf8
                           && UTF8_TRAIL(text[1]) && UTF8_TRAIL(text[2]) && UTF8_TRAIL(text[3])) {
                    line[length++] = *text++;
                    line[length++] = *text++;
                    line[length++] = *text++;
                    line[length++] = *text++;
                } else {
                    line[length++] = *text++;
                }
            }
            lineWidth = str_width(line, m_scale);
            wordWidth = NextWord_width(text + 1, m_scale);
            if (lineWidth + wordWidth >= width) {
                if (*text == '\r') {
                    if (text[1] == '\n')
                        goto lineBreak;
                    return (char *)text;
                }
                if (*text == '\\') {
                    if (text[1] == '\\') {
                        if (text[2] == 'n')
                            return (char *)text + 3;
                        return (char *)text;
                    }
                    if (text[1] == 'n')
                        return (char *)text + 2;
                    return (char *)text;
                }
                if (*text == '/') {
                    if (text[1] == 'n')
                        return (char *)text + 2;
                    return (char *)text;
                }
                if (*text == ' ')
                    text++;
                return (char *)text;
            }
        }
    }
endText:
    return length == 0 ? 0 : (char *)text;
}
/* PLT callers below . Callees stay external. */
#ifndef C2R_PORT
extern void *memset(void *dst, int value, unsigned size);
#endif

struct KsTable {
    void *data;
    int handle;
};


/* getLineCount 0x47bfc, 80 bytes */
int getLineCount(const char *text, int width) {
    char line[200];
    int count = 0;
    while (*text) {
        memset(line, 0, 200);
        text = getNextLine(text, width, line);
        count++;
    }
    return count;
}

/* getBottomletter 0x47c4c, 120 bytes */
int getBottomletter(unsigned char *text) {
    unsigned length = strlen((char *)text);
    unsigned char *end = text + length;
    unsigned char first = end[-2];
    unsigned char second = end[-1];
    int value;
    unsigned char shifted = (unsigned char)(first + 80);
    if (shifted > 24) {
        if (first == 164) goto constant;
        value = 0;
        goto mask;
    }
    {
        unsigned char wrapped = (unsigned char)(second + 95);
        if (wrapped > 93) goto constant;
        int row = (int)first - 176;
        unsigned short *base = getDPtr(KStbl.allocation);
        int sum = row * 94;
        sum += (int)second;
        sum -= 161;
        value = base[sum];
        goto mask;
    }
constant:
    value = 0x2020;
mask:
    {
        unsigned low = (unsigned)value & 31u;
        if (low <= 1u || low == 3u) return 0;
        if (((unsigned)value & 15u) == 6u) return 0;
        return (int)(low - 8u) != 0;
    }
}
