#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/wine-drawing.h"
#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"
#include "../include/default-images.h"




extern int GetScreenSizeX(void), GetScreenSizeY(void);
extern void DrawUIBox24Width(struct Image24 *, int, int, int);

extern void TextDraw_F(const char *, int, int, int, int, int, int);
#ifndef C2R_PORT
extern char *strcpy(char *, const char *);
#endif
/* I_MapUI24 bound from the retail .dynsym size (128 / 16); image.h declares it incomplete.
   An incomplete array type drops the MEM_EXPR of element loads, so the scheduler cannot separate
   them from spill slots.
   I_Default24's bound comes from default-images.h. */
extern Image24 I_MapUI24[8];
/* DrawWorldMapIcon */
void DrawWorldMapIcon(int position) {
    int width = GetScreenSizeX();
    int height = GetScreenSizeY();
    char labels[6][1000];
    int i;
    int screenWidth;
    int screenHeight;
    int step;
    strcpy(labels[0], ppStr.rows[510]);
    strcpy(labels[1], ppStr1.rows[510]);
    strcpy(labels[2], ppStr2.rows[510]);
    strcpy(labels[3], ppStr3.rows[510]);
    strcpy(labels[4], ppStr1.rows[511]);
    strcpy(labels[5], ppStr2.rows[511]);
    screenWidth = GetScreenSizeX();
    screenHeight = GetScreenSizeY();
    if (screenWidth > screenHeight) {
        int right;
        step = height / 6;
        screenWidth = GetScreenSizeX();
        right = screenWidth - 100;
        for (i = 0; i < 6; i++) {
            int x;
            int y;
            int scale;
            DrawUIBox24Width(&I_Default24[9], screenWidth - 110,
                i * step + i * (step - I_Default24[9].height) / 5 + 1, m_scale * 55);
            x = screenWidth - 87 + (I_Default24[9].width - I_MapUI24[i].width) / 2;
            y = i * step + i * (step - I_Default24[9].height) / 5 +
                (I_Default24[9].height - I_MapUI24[i].height) / 2;
            scale = m_scale;
            WINE_DrawImage24Fastest(&I_MapUI24[i], x, y - scale * 6, getOffScreen());
            TextDraw_F(labels[i], right + I_Default24[9].width / 2 + RelPos.values[0] + 10,
                i * step + i * (step - I_Default24[9].height) / 5 + I_Default24[9].height / 2 + RelPos.values[1], 1, 9, m_scale, 1);
        }
    } else {
        int y = 0;
        if (position == 0) y = GetScreenSizeY() - I_Default24[9].height;
        step = width / 6;
        for (i = 0; i < 6; i++) {
            int x;
            int scale;
            WINE_DrawImage24Fastest(&I_Default24[9], i * step + i * (step - I_Default24[9].width) / 5 + 1, y, getOffScreen());
            x = i * step + i * (step - I_Default24[9].width) / 5 + (I_Default24[9].width - I_MapUI24[i].width) / 2;
            scale = m_scale;
            WINE_DrawImage24Fastest(&I_MapUI24[i], x, y + scale * 10 - 5, getOffScreen());
            scale = m_scale;
            TextDraw_F(labels[i], i * step + i * (step - I_Default24[9].width) / 5 + I_Default24[9].width / 2 + RelPos.values[0],
                y + scale * 22 + RelPos.values[1], 1, 9, scale, 1);
        }
    }
}
