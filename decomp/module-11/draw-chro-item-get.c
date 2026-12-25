#ifdef C2R_PORT
#include <stdio.h>
#endif

#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"

extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
#ifndef C2R_PORT
extern int sprintf(char *, const char *, ...);
#endif
extern void DrawUIBox24(Image24 *, int, int, int, int, int);
extern void TextDraw_F(const char *, int, int, int, int, int, int);
extern void SetTouchArea(int, int, int, int, int, int), WINESetCursorTarget(int, int, int);
extern int GetMenuStateVal(int);

/* One chrono-shop item record (268 bytes), as o69 modelled it. */
typedef struct ChroItem {
    int count;
    unsigned short ingredients[5];
    unsigned short unk_e;
    unsigned char kinds[5];
    unsigned char numbers[5];
    char name[40];
    char description[200];
} ChroItem;

typedef struct ChroShopAllocation {
    ChroItem *data;
    void *allocation;
    int size;
} ChroShopAllocation;

_Static_assert(sizeof(ChroItem) == 268, "chrono item stride");
_Static_assert(__builtin_offsetof(ChroItem, name) == 26, "chrono item name");

extern ChroShopAllocation pChroItem;

/* DrawChroItemGet 0x4f6f4, 600 bytes: the "item received" popup of the
   chrono shop, centred on the screen, with one OK button. Menu state 2 is
   the item, state 1 picks the message line. */
void DrawChroItemGet(void)
{
    int scale = m_scale;
    int height = scale * 120;
    int pad = scale * 10;
    int width = scale * 220;
    int x, y;
    int top;

    x = GetHScreenSizeX() - width / 2;
    y = GetHScreenSizeY();
    top = -height / 2;
    DrawUIBox24(&I_Default24[10], x, y + top, width, height, 0);
    sprintf(TEMPchar.text, "%s|15%s|", ppStr.rows[406], pChroItem.data[GetMenuStateVal(2)].name);
    TextDraw_F(TEMPchar.text, GetHScreenSizeX() + RelPos.values[0],
               GetHScreenSizeY() + top + 5 + pad + RelPos.values[1], 1, 9, m_scale, 1);
    if (GetMenuStateVal(1) == 0)
        sprintf(TEMPchar.text, ppStr.rows[407], pChroItem.data[GetMenuStateVal(2)].count);
    else
        sprintf(TEMPchar.text, ppStr.rows[408], pChroItem.data[GetMenuStateVal(2)].count);
    TextDraw_F(TEMPchar.text, GetHScreenSizeX() + RelPos.values[0],
               GetHScreenSizeY() + top + 5 + m_scale * 25 + pad + RelPos.values[1], 1, 9, m_scale, 1);
    DrawUIBox24(&I_Default24[8], GetHScreenSizeX() - m_scale * 36,
                GetHScreenSizeY() + (height / 2) - m_scale * 30 - pad, m_scale * 73, m_scale * 30, 0);
    TextDraw_F(ppStr.rows[205], GetHScreenSizeX() + RelPos.values[0],
               GetHScreenSizeY() + (height / 2) - m_scale * 21 - pad + RelPos.values[1], 1, 9, m_scale, 1);
    SetTouchArea(GetHScreenSizeX() - m_scale * 36, GetHScreenSizeY() + (height / 2) - m_scale * 30 - pad,
                 m_scale * 73, m_scale * 30, 5, 0);
    WINESetCursorTarget(GetHScreenSizeX(), GetHScreenSizeY() + (height / 2) - m_scale * 10 - pad, 170);
}
