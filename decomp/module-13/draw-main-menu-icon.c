#include "../include/wine-drawing.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"
#include "../include/frame-buffer.h"

extern unsigned short Blend[];
extern int GetHScreenSizeX(void), GetHScreenSizeY(void), GetMenuStateDepth(void);



extern void SetTouchArea(int, int, int, int, int, int);
extern void WINESetCursorTarget(int, int, int);

/* DrawMainMenuIcon: the six main-menu icons along the bottom-right edge; the selected one is lit. */
void DrawMainMenuIcon(int selected) {
    int x = GetHScreenSizeX() - m_scale * 120;
    int y = GetHScreenSizeY() - m_scale * 120;
    int i;

    for (i = 0; i < 6; i++) {
        if (i == selected) {
            WINE_DrawImage24Fastest(&I_MainUI24[6], x + selected * 40 * m_scale + m_scale * 5, y + m_scale * 3,
                                    getOffScreen());
            WINE_DrawImage24Effect(&I_MainUI24[i], x + selected * 40 * m_scale + m_scale * 9, y + m_scale * 8,
                                   I_MainUI24[i].width, I_MainUI24[i].height, 0, 0, 0, 32, (unsigned char *)(Blend + 0x1200),
                                   getOffScreen());
            if (i == 5)
                WINE_DrawImage24Fastest(&I_MainUI24[12],
                                        x + selected * 40 * m_scale + m_scale * 17 - I_MainUI24[12].width / 2,
                                        y + m_scale * 25, getOffScreen());
            else
                WINE_DrawImage24Fastest(&I_MainUI24[i + 7],
                                        x + selected * 40 * m_scale + m_scale * 20 - I_MainUI24[i + 7].width / 2,
                                        y + m_scale * 25, getOffScreen());
        } else {
            WINE_DrawImage24coloralpha(&I_MainUI24[6], x + i * 40 * m_scale + m_scale * 5, y + m_scale * 3,
                                       I_MainUI24[6].width, I_MainUI24[6].height, 0, 0, 0, 15, 16, 255,
                                       getOffScreen());
            WINE_DrawImage24Fastest(&I_MainUI24[i], x + i * 40 * m_scale + m_scale * 9, y + m_scale * 8,
                                    getOffScreen());
        }
        SetTouchArea(x + i * 40 * m_scale, y, m_scale * 40, m_scale * 32, 0, i);
    }
    if (GetMenuStateDepth() == 1)
        WINESetCursorTarget(GetHScreenSizeX() - m_scale * 100 + selected * 40 * m_scale,
                            GetHScreenSizeY() - m_scale * 100, 170);
}
