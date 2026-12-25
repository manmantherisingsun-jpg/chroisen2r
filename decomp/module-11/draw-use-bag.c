#ifdef C2R_PORT
#include <stdio.h>
#endif

#include "../include/wine-drawing.h"
#include "../include/image.h"
#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/player.h"
#include "../include/popup.h"
#include "../include/frame-buffer.h"
extern int m_scale;
extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern void DrawUIBox24(), DrawUIBox24Width(), DrawUIBox24WidthAlpha();
extern void DrawJobName(), DrawSkillDescrib(), DrawItemIcon();
extern void TextDraw(), TextDrawBold(), TextDraw_F(), SetTouchArea();
extern void WINESetCursor(), WINESetCursorTarget();


#ifndef C2R_PORT
extern int sprintf(char *,const char *,...);
#endif
/* DrawUseBag -- choose a bag and confirm expanding it with the selected item. */
void DrawUseBag(void)
{
    int width = m_scale * 220;
    int height = m_scale * 135;
    int x = GetHScreenSizeX();
    int y = GetHScreenSizeY() - height / 2;
    int i;
    DrawUIBox24(&I_Default24[10],GetHScreenSizeX() - width / 2,
                GetHScreenSizeY() - height / 2,width,height,0);
    TextDrawBold(ppStr.rows[372],x + RelPos.values[0],y + m_scale * 8 + RelPos.values[1],65503,m_scale,1);
    for (i = 0; i < 5; i++) {
        WINE_DrawImage24Fastest(&I_Default24[52],x + m_scale * -98 + i * 42 * m_scale,
                                y + m_scale * 28,getOffScreen());
        if (Xion.record.bagCapacity[i]) {
            WINE_DrawImage24Fastest(&I_Default24[53],x + m_scale * -97 + i * 42 * m_scale,
                                    y + m_scale * 32,getOffScreen());
        }
        SetTouchArea(x + m_scale * -98 + i * 42 * m_scale,y + m_scale * 28,
                     I_Default24[52].width,I_Default24[52].height,m_scale * 3,i);
    }
    sprintf(TEMPchar.text,"%d%s     %s",Xion.record.bagCapacity[PopupState.values[0]],
            ppStr.rows[373],Xion.record.items[PopupState.values[1]].name);
    TextDraw(TEMPchar.text,x + RelPos.values[0],y + m_scale * 72 + RelPos.values[1],65503,10,m_scale,1);
    WINE_DrawImage24(&I_Default24[41],x + m_scale * -4,y + m_scale * 70,
                     I_Default24[41].width / 2,I_Default24[41].height,
                     I_Default24[41].width / 2,0,0,32,getOffScreen());
    WINESetCursor(x + m_scale * -82 + PopupState.values[0] * 42 * m_scale,y + m_scale * 47,170);
    DrawUIBox24(&I_Default24[8],x + m_scale * -85 + m_scale * 96,y + m_scale * 95,m_scale * 73,m_scale * 30,0);
    DrawUIBox24(&I_Default24[8],x + m_scale * -85,y + m_scale * 95,m_scale * 73,m_scale * 30,0);
    TextDraw_F(
        ppStr.rows[374], x + m_scale * -49 + RelPos.values[0], y + m_scale * 104 + RelPos.values[1], 1, 10,
        m_scale, 1);
    TextDraw_F(
        ppStr.rows[375], x + m_scale * 48 + RelPos.values[0], y + m_scale * 104 + RelPos.values[1], 1, 10,
        m_scale, 1);
    SetTouchArea(x + m_scale * -85 + m_scale * 96,y + m_scale * 95,m_scale * 73,m_scale * 30,5,5);
    SetTouchArea(x + m_scale * -85,y + m_scale * 95,m_scale * 73,m_scale * 30,5,6);
}
