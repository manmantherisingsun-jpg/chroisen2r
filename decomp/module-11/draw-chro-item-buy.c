#ifdef C2R_PORT
#include <stdio.h>
#endif

#include "../include/primitive.h"
#include "../include/text.h"
#include "../include/geometry.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"
#include "../include/popup.h"

/* Shop row as LoadChroShop fills it (268-byte stride; same view as DrawChroShop). */
struct ChroShopItem {
    int unk_0;            /* price; shown as unk_0 / 100 "." unk_0 % 100 (signed: retail __divsi3) */
    unsigned short unk_4;
    unsigned short unk_6;
    unsigned short unk_8;
    unsigned short unk_a;
    unsigned short unk_c;
    unsigned short unk_e;
    unsigned char unk_10[10];
    char name[40];
    char description[200];
};

struct ChroShopAllocation {
    struct ChroShopItem *data;
    void *allocation;
    int size;
};

extern struct ChroShopAllocation pChroItem;

extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern int GetMenuStateVal(int);
extern int getBottomletter(const char *);
extern void DrawUIBox24(Image24 *, int, int, int, int, int);
extern void DrawSelectBox(int x, int y, int width, int height, signed char border, unsigned char shade, unsigned char alpha);
extern void TextDraw_F(const char *, int, int, int, int, int, int);
extern void TextDrawSentence(const char *, int, int, int, int, int, int, int, int, int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);
extern void WINESetCursorTarget(int, int, int);
#ifndef C2R_PORT
extern int sprintf(char *, const char *, ...);
#endif

/* DrawChroItemBuy 0x4f080, 1412 bytes: purchase confirmation for the selected cash-shop item (yes/no). */
void DrawChroItemBuy(void)
{
    int height = m_scale * 120;
    int width = m_scale * 220;
    int line = m_scale * 10;

    DrawUIBox24(&I_Default24[10], GetHScreenSizeX() - width / 2, GetHScreenSizeY() - height / 2, width, height, 2);
    TextDraw_F(ppStr.text + 395000, GetHScreenSizeX() + RelPos.values[0], GetHScreenSizeY() - height / 2 + 5 + line + RelPos.values[1], 1, 9, m_scale, 1);
    if (GetMenuStateVal(1) == 0) {
        if (getBottomletter(pChroItem.data[GetMenuStateVal(2)].name) == 0)
            sprintf(TEMPchar.text, "%s|03%s|%s%d.%d%s", ppStr.text + 400000, pChroItem.data[GetMenuStateVal(2)].name, ppStr1.text + 400000,
                    pChroItem.data[GetMenuStateVal(2)].unk_0 / 100, pChroItem.data[GetMenuStateVal(2)].unk_0 % 100, ppStr2.text + 400000);
        else
            sprintf(TEMPchar.text, "%s|03%s|%s%d.%d%s", ppStr.text + 401000, pChroItem.data[GetMenuStateVal(2)].name, ppStr1.text + 401000,
                    pChroItem.data[GetMenuStateVal(2)].unk_0 / 100, pChroItem.data[GetMenuStateVal(2)].unk_0 % 100, ppStr2.text + 401000);
    } else {
        if (getBottomletter(pChroItem.data[GetMenuStateVal(2)].name) == 0)
            sprintf(TEMPchar.text, "%s|03%s|%s%d%s", ppStr.text + 404000, pChroItem.data[GetMenuStateVal(2)].name, ppStr1.text + 404000,
                    pChroItem.data[GetMenuStateVal(2)].unk_0, ppStr2.text + 404000);
        else
            sprintf(TEMPchar.text, "%s|03%s|%s%d%s", ppStr.text + 405000, pChroItem.data[GetMenuStateVal(2)].name, ppStr1.text + 405000,
                    pChroItem.data[GetMenuStateVal(2)].unk_0, ppStr2.text + 405000);
    }
#ifdef C2R_PORT
    extern void port_game_pack_text(char *);
    if (!GetMenuStateVal(1) && GetMenuStateVal(2) < 6) port_game_pack_text(TEMPchar.text);
#endif
    TextDrawSentence(TEMPchar.text, GetHScreenSizeX() + RelPos.values[0], GetHScreenSizeY() - height / 2 + 5 + m_scale * 31 + line + RelPos.values[1],
                     width - 30, 24, 1, 9, 2, 255, 255, m_scale, 1);

    /* The yes/no row is DrawPopupConfirm's, with this box's height; line is already scaled, so the
       rows below scale it twice (retail formula). height is a multiple of 8, so height / 2 is a shift. */
    DrawSelectBox(GetHScreenSizeX() - m_scale * 85 + PopupState.values[0] % 2 * 96 * m_scale,
                  GetHScreenSizeY() + height / 2 - m_scale * 30 - line * m_scale, m_scale * 73, m_scale * 30, 0, 32, 255);
    DrawUIBox24(&I_Default24[8], GetHScreenSizeX() - m_scale * 85 + (1 - PopupState.values[0] % 2) * 96 * m_scale,
                GetHScreenSizeY() + height / 2 - m_scale * 30 - line * m_scale, m_scale * 73, m_scale * 30, 2);
    WINESetCursorTarget(GetHScreenSizeX() - m_scale * 49 + PopupState.values[0] % 2 * 96 * m_scale,
                        GetHScreenSizeY() + height / 2 - m_scale * 10 - line * m_scale, 170);
    TextDraw_F(ppStr.text + 203000, GetHScreenSizeX() - m_scale * 49 + RelPos.values[0],
               GetHScreenSizeY() + height / 2 - m_scale * 21 - line * m_scale + RelPos.values[1], 1, 10, m_scale, 1);
    TextDraw_F(ppStr1.text + 203000, GetHScreenSizeX() + m_scale * 48 + RelPos.values[0],
               GetHScreenSizeY() + height / 2 - m_scale * 21 - line * m_scale + RelPos.values[1], 1, 10, m_scale, 1);
    SetTouchArea(GetHScreenSizeX() - m_scale * 85, GetHScreenSizeY() + height / 2 - m_scale * 30 - line * m_scale,
                 m_scale * 73, m_scale * 30, 5, 0);
    SetTouchArea(GetHScreenSizeX() - m_scale * 85 + m_scale * 96, GetHScreenSizeY() + height / 2 - m_scale * 30 - line * m_scale,
                 m_scale * 73, m_scale * 30, 5, 1);
    WINESetCursorTarget(GetHScreenSizeX() - m_scale * 47 + PopupState.values[0] % 2 * 96 * m_scale,
                        GetHScreenSizeY() + height / 2 - m_scale * 23 - line, 170);
}
