#include "../include/wine-drawing.h"
#include "../include/image.h"
#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/player.h"
#include "../include/popup.h"
extern int m_scale;
extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern void DrawUIBox24();
extern int DrawUIBox24Width(), DrawUIBox24WidthAlpha();
extern int DrawJobName(), DrawSkillDescrib(), DrawItemIcon();
extern int TextDraw(), TextDrawBold(), TextDraw_F(), SetTouchArea();
extern int WINESetCursor(), WINESetCursorTarget();


#include "../include/item-banks.h"
#include "../include/frame-buffer.h"
extern int DrawItemDescript();
/* DrawQuestPrizeSelectItem -- center the selectable reward icons and describe the selection. */
void DrawQuestPrizeSelectItem(void)
{
    int height = m_scale * 150;
    int x = GetHScreenSizeX() + m_scale * -120;
    int y = GetHScreenSizeY() - height / 2;
    int count = PopupState.values[1];
    int offset;
    int i;
    DrawUIBox24(&I_Default24[10],x,y,m_scale * 240,height,2);
    TextDraw_F(ppStr.rows[256],x + RelPos.values[0] + m_scale * 115,
               y + RelPos.values[1] + m_scale * 10,1,9,m_scale,1);
    offset = (1 - count) * 25;
    for (i = 0; i < count; i++) {
        WINE_DrawImage24Fastest(&I_Default24[39],x + m_scale * 120 - I_Default24[39].width / 2 + i * 50 * m_scale + offset * m_scale,
                                y + m_scale * 33,getOffScreen());
        if (PopupState.values[0] == i) {
            WINESetCursorTarget(x + m_scale * 120 + i * 50 * m_scale + offset * m_scale,y + m_scale * 52,170);
        }
        DrawItemIcon(
            &I_SelectedIcon[i], x + m_scale * 111 + i * 50 * m_scale + offset * m_scale, y + m_scale * 43, 0);
        SetTouchArea(x + m_scale * 120 - I_Default24[39].width / 2 + i * 50 * m_scale + offset * m_scale,
                     y + m_scale * 35,I_Default24[39].width,I_Default24[39].height,m_scale * 3,i);
    }
    DrawItemDescript(&SelectItem.records[PopupState.values[0]],x + m_scale * 5,y + m_scale * 70,1,0);
}
