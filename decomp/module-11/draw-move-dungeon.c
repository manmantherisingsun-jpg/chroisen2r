#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/primitive.h"
#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/image.h"
#include "../include/graphics-globals.h"
#include "../include/popup.h"

/* Dungeon teleport list: two columns, three rows per page, fourteen
   destinations. PopupState.values[0] is the selected destination and
   PopupState.values[1] the page. */
enum {
    DUNGEON_COUNT = 14,
    PAGE_SLOTS = 6
};

extern Image24 I_Default24[100];

extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern int GetDungeonTetleportTag(int);
extern void DrawSmallBase(int, int, int);
extern void DrawScrollBar(int, int, int, int, int, int);
extern void DrawUIBox24Width(Image24 *, int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);
extern void TextDraw_F(const char *, int, int, int, int, int, int);
extern void TextDrawBold(const char *, int, int, int, int, int);
extern void WINESetCursorTarget(int, int, int);
#ifndef C2R_PORT
extern char *strcpy(char *, const char *);
#endif

/* DrawMoveDungeon 0x4fa88, 1048 bytes */
void DrawMoveDungeon(void)
{
    int x = GetHScreenSizeX() - m_scale * 120;
    int y = GetHScreenSizeY() - m_scale * 120;
    int page = PopupState.values[1];
    char names[DUNGEON_COUNT][1000];
    int i;

    strcpy(names[0], ppStr.rows[409]);
    strcpy(names[1], ppStr1.rows[409]);
    strcpy(names[2], ppStr2.rows[409]);
    strcpy(names[3], ppStr3.rows[409]);
    strcpy(names[4], ppStr1.rows[410]);
    strcpy(names[5], ppStr2.rows[410]);
    strcpy(names[6], ppStr3.rows[410]);
    strcpy(names[7], ppStr1.rows[411]);
    strcpy(names[8], ppStr2.rows[411]);
    strcpy(names[9], ppStr3.rows[411]);
    strcpy(names[10], ppStr1.rows[412]);
    strcpy(names[11], ppStr2.rows[412]);
    strcpy(names[12], ppStr3.rows[412]);
    strcpy(names[13], ppStr1.rows[413]);
    DrawSmallBase(0, 240, 0);
    DrawUIBox24Width(&I_Default24[67], x + m_scale * 30, y + m_scale * 20, m_scale * 182);
    TextDrawBold(ppStr.rows[410], GetHScreenSizeX() + RelPos.values[0], y + RelPos.values[1] + m_scale * 31, 0x9b51, m_scale, 1);
    DrawScrollBar(x + m_scale * 218, y + m_scale * 65, m_scale * 160, 7, 3, page);
    for (i = 0; i < PAGE_SLOTS; i++) {
        if (PopupState.values[1] * 2 + i < DUNGEON_COUNT) {
            DrawUIBox24Width(&I_Default24[9], x + m_scale * 31 + i % 2 * 105 * m_scale, y + m_scale * 75 + i / 2 * 50 * m_scale, m_scale * 75);
            SetTouchArea(x + m_scale * 31 + i % 2 * 105 * m_scale, y + m_scale * 75 + i / 2 * 50 * m_scale, m_scale * 75, I_Default24[9].height, m_scale * 5, i);
            if (GetDungeonTetleportTag(page * 2 + i)) {
                if (PopupState.values[0] - PopupState.values[1] * 2 == i) {
                    TextDraw_F(names[page * 2 + i], x + m_scale * 68 + i % 2 * 105 * m_scale + RelPos.values[0], y + m_scale * 88 + i / 2 * 50 * m_scale + RelPos.values[1], 2, 10, m_scale, 1);
                    WINESetCursorTarget(x + m_scale * 68 + i % 2 * 105 * m_scale, y + m_scale * 100 + i / 2 * 50 * m_scale, 170);
                } else {
                    TextDraw_F(names[page * 2 + i], x + m_scale * 68 + i % 2 * 105 * m_scale + RelPos.values[0], y + m_scale * 88 + i / 2 * 50 * m_scale + RelPos.values[1], 1, 10, m_scale, 1);
                }
            } else {
                if (PopupState.values[0] - PopupState.values[1] * 2 == i) {
                    TextDraw_F("???", x + m_scale * 68 + i % 2 * 105 * m_scale + RelPos.values[0], y + m_scale * 88 + i / 2 * 50 * m_scale + RelPos.values[1], 2, 10, m_scale, 1);
                    WINESetCursorTarget(x + m_scale * 68 + i % 2 * 105 * m_scale, y + m_scale * 100 + i / 2 * 50 * m_scale, 170);
                } else {
                    TextDraw_F("???", x + m_scale * 68 + i % 2 * 105 * m_scale + RelPos.values[0], y + m_scale * 88 + i / 2 * 50 * m_scale + RelPos.values[1], 1, 10, m_scale, 1);
                }
            }
        }
    }
}
