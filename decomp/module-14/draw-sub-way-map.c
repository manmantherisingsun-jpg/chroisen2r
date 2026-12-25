#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/wine-drawing.h"
#include "../include/world-map.h"
#include "../include/world-state.h"
#include "../include/quest.h"
#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/image.h"
#include "../include/frame-buffer.h"

extern void DrawSubWayMiniMap(void), DrawWorldMapIcon(int), DrawXion(int, int, int), FillRectShiftAll(int);
extern void TextDraw_F(char *, int, int, int, int, int, int);


extern void setAlpha(int value);
extern void getMapNameIndata(char *, int);
extern int str_width(const void *input, int scale);
#ifndef C2R_PORT
extern void *memset(void *, int, unsigned);
#endif

/* DrawSubWayMap: the subway map screen; a grid of stations (cell: map index, flags) with its links. */
void DrawSubWayMap(void) {
    int cellWidth = WMap.cellWidth;
    int cellHeight = WMap.cellHeight;
    int col, row;
    unsigned short map;
    unsigned kind;
    unsigned char flags;
    unsigned char *cell;

    FillRectShiftAll(128);
    for (row = 0; row < WMap.rows; row++) {
        for (col = 0; col < WMap.columns; col++) {
            cell = WMap.files[0].data + (row * WMap.columns + col) * 4 + 3;
            map = cell[0] + cell[1] * 256;
            if (map != 9999) {
                flags = cell[3];
                if (flags & 1) /* link to the right */
                    WINE_DrawLine(col * cellWidth - WMap.scrollX, row * cellHeight - WMap.scrollY,
                                  col * cellWidth + cellWidth - WMap.scrollX,
                                  row * cellHeight - WMap.scrollY, 0x9492, 255, getOffScreen());
                if (flags & 2) /* link downwards */
                    WINE_DrawLine(col * cellWidth - WMap.scrollX, row * cellHeight - WMap.scrollY,
                                  col * cellWidth - WMap.scrollX,
                                  row * cellHeight + cellHeight - WMap.scrollY, 0x9492, 255, getOffScreen());
            }
        }
    }
    for (row = 0; row < WMap.rows; row++) {
        for (col = 0; col < WMap.columns; col++) {
            cell = WMap.files[0].data + (row * WMap.columns + col) * 4 + 3;
            map = cell[0] + cell[1] * 256;
            if (map != 9999) {
                kind = (cell[3] & 31) >> 2;
                if (kind < 6)
                    WINE_DrawImage24Fastest(&I_MapUI24[kind],
                                            col * cellWidth - I_MapUI24[kind].width / 2 - WMap.scrollX,
                                            row * cellHeight - I_MapUI24[kind].height / 2 - WMap.scrollY,
                                            getOffScreen());
                setAlpha(255);
                memset(TEMPchar.text, 0, 255);
                getMapNameIndata(TEMPchar.text, map);
                if ((col & 1) == 0)
                    TextDraw_F(TEMPchar.text,
                               col * cellWidth + RelPos.values[0] - WMap.scrollX -
                                   str_width(TEMPchar.text, 1) / 2,
                               row * cellHeight + RelPos.values[1] - WMap.scrollY + 10, 1, 9, 1, 0);
                else
                    TextDraw_F(TEMPchar.text,
                               col * cellWidth + RelPos.values[0] - WMap.scrollX -
                                   str_width(TEMPchar.text, 1) / 2,
                               row * cellHeight + RelPos.values[1] - WMap.scrollY - 24, 1, 9, 1, 0);
                setAlpha(255);
                if (WMap.column == col &&WMap.row == row)
                    DrawXion(col * cellWidth - WMap.scrollX, row * cellHeight - WMap.scrollY, 1);
                else if (Quest.records[0].id != 0xffff && Quest.records[0].alternateMap == map)
                    WINE_DrawImage24Fastest(&I_Default24[68],
                                            col * cellWidth - I_MapUI24[kind].width / 2 - WMap.scrollX + 7,
                                            row * cellHeight - I_MapUI24[kind].height / 2 - WMap.scrollY - 3,
                                            getOffScreen());
            }
        }
    }
    nMapFontFlag = 0;
    DrawSubWayMiniMap();
    DrawWorldMapIcon(0);
}
