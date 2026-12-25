#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/wine-drawing.h"
#include "../include/selected-items.h"
#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/graphics-globals.h"
#include "../include/item.h"
#include "../include/popup.h"
#include "../include/image.h"
enum {
    GOLD_HINT_COLOR = 38034,
    GOLD_CARET_COLOR = 10585,
    GOLD_MAXIMUM_COLOR = 64128
};



struct NetworkData {
    unsigned char unk_0[214];
    char goldInput[16];
    unsigned char unk_e6[6];
};


extern struct NetworkData gNetData __attribute__((aligned(4)));



extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
#ifndef C2R_PORT
extern unsigned strlen(const char *);
extern int strcmp(const char *,const char *);
#endif
extern void DrawUIBox24(struct Image24 *,int,int,int,int,int), DrawUIBox24Width(struct Image24 *,int,int,int);
extern void DrawUIBox24WidthAlpha2(struct Image24 *,int,int,int,int,int,int);
extern void TextDraw_F(const char *,int,int,int,int,int,int), TextDrawBold(const char *,int,int,int,int,int);
extern void DrawItemName(struct Item *,int,int,int,int,int,int,int,int), DrawDigitPad(int,int,int), WINESetCursor(int,int,int);

/* DrawCellAuctionSetGold 0x6f758, 708 bytes */
void DrawCellAuctionSetGold(void) {
    int x = GetHScreenSizeX();
    int y = GetHScreenSizeY();
    int scale = m_scale;
    y -= scale*15;
    DrawUIBox24(&I_Default24[10],x-scale*100,y-scale*90,scale*200,scale*210,2);
    DrawUIBox24WidthAlpha2(&I_MainUI24[137],x-m_scale*95,y-m_scale*85,m_scale*190,25,255,0);
    TextDraw_F(ppStr.rows[612],x+RelPos.values[0],y+RelPos.values[1]-m_scale*75,9,10,m_scale,1);
    DrawItemName(pSelectedItem.items[0],x+RelPos.values[0],y+RelPos.values[1]-m_scale*40,999,0,1,0,0,0);
    y += m_scale*20;
    DrawUIBox24Width(&I_MainUI24[59],x-m_scale*70,y-m_scale*43,m_scale*142);
    if (!gNetData.goldInput[0]) {
        TextDrawBold(ppStr.rows[613],x+RelPos.values[0]-m_scale*60,y+RelPos.values[1]-m_scale*36,GOLD_HINT_COLOR,m_scale,0);
    } else {
        TextDrawBold(gNetData.goldInput,x+RelPos.values[0]-m_scale*60,y+RelPos.values[1]-m_scale*36,0,m_scale,0);
    }
    if (!PopupState.values[0]) {
        if ((unsigned short)(PopupFrame.value%10) < 5) {
            unsigned length = strlen(gNetData.goldInput);
            int scale = m_scale;
            int lineY = y-scale*37;
            ScreenImage *screen = getOffScreen();
            WINE_FillRect(x-scale*60+scale*6*length,lineY,scale*3,scale*14,GOLD_CARET_COLOR,255,screen);
        }
        WINESetCursor(0,0,0);
    }
    if (PopupState.values[0] > 0 && !strcmp(gNetData.goldInput,"100000")) {
        TextDrawBold("[MAX]",x+RelPos.values[0]-m_scale*22,y+RelPos.values[1]-m_scale*18,GOLD_MAXIMUM_COLOR,m_scale,0);
    }
    DrawDigitPad(x-m_scale*80,y-m_scale*12,1);
    PopupFrame.value++;
}
