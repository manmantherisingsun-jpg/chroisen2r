#ifdef C2R_PORT
#include <stdio.h>
#endif

#include "../include/wine-drawing.h"
#include "../include/image.h"
#include "../include/item-banks.h"
#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/frame-buffer.h"
/* Layout recovered by LoadChroShop: five counts, then ingredient kinds and numbers. */
typedef struct ChroShopItem {
    int price;
    unsigned short ingredientCounts[5];
    unsigned short unk_e;
    unsigned char ingredientKinds[5];
    unsigned char ingredientNumbers[5];
    char name[40];
    char description[200];
} ChroShopItem;
typedef struct ChroShopAllocation {
    ChroShopItem *data;
    void *allocation;
    int size;
} ChroShopAllocation;
_Static_assert(sizeof(ChroShopItem) == 268,"shop item stride");
/* Retail symbol size: 128 bytes, eight Image24 records (completes image.h's I_Chroshop24[]). */
extern Image24 I_Chroshop24[8];
extern ChroShopAllocation pChroItem;
extern int m_scale;
extern int str_width(const void *input, int scale);
extern int GetMenuStateVal(int), TextDrawSentence();
extern void TextDrawBold();

#ifndef C2R_PORT
extern int sprintf(char *,const char *,...);
#endif
/* DrawChroShopItemDescript -- price, ingredients and wrapped description of a shop row. */
void DrawChroShopItemDescript(int index,int x,int y)
{
    int i,textY,lineHeight;
    unsigned line = 0;
    int scale = m_scale;
    WINE_DrawRectFix(x,y,scale * 230,scale * 98,29252,255,getOffScreen());
    WINE_DrawImage24Fastest(&I_Chroshop24[4],x,y,getOffScreen());
    WINE_DrawImage24(&I_Chroshop24[4],x + m_scale * 230 - I_Chroshop24[4].width,
                     y + m_scale * 98 - I_Chroshop24[4].height,I_Chroshop24[4].width,I_Chroshop24[4].height,0,0,2,32,getOffScreen());
    if (GetMenuStateVal(1) == 0) {
        if (pChroItem.data[index].price > 0) {
            sprintf(TEMPchar.text,"$%d.%d",pChroItem.data[index].price / 100,pChroItem.data[index].price % 100);
#ifdef C2R_PORT
            if (index < 6) sprintf(TEMPchar.text,"Free");
#endif
            TextDrawBold(TEMPchar.text,x + m_scale * 217 + RelPos.values[0],y + m_scale * 84 + RelPos.values[1],65408,m_scale,2);
        }
    } else {
        sprintf(TEMPchar.text,"%d %s",pChroItem.data[index].price,ppStr.rows[394]);
        TextDrawBold(TEMPchar.text,x + m_scale * 217 + RelPos.values[0],y + m_scale * 84 + RelPos.values[1],65408,m_scale,2);
    }
    if (pChroItem.data[index].ingredientCounts[1] == 0) {
        TextDrawBold(pChroItem.data[index].name,x + m_scale * 10 + RelPos.values[0],y + m_scale * 3 + RelPos.values[1],65408,m_scale,0);
        lineHeight = m_scale * 15;
        textY = y + m_scale * 20 + RelPos.values[1];
        TextDrawSentence(pChroItem.data[index].description,x + m_scale * 5 + RelPos.values[0],textY,m_scale * 220,lineHeight,65535,0,0,10,0,m_scale,0);
    } else {
        TextDrawBold(pChroItem.data[index].name,x + m_scale * 10 + RelPos.values[0],y + m_scale * 3 + RelPos.values[1],65408,m_scale,0);
        for (i = 0; i < 5; i++) {
            if (pChroItem.data[index].ingredientCounts[i]) {
                sprintf(TEMPchar.text,"%s x%d",MartItem.records[i].name,pChroItem.data[index].ingredientCounts[i]);
                if (str_width(TEMPchar.text,m_scale) > 218 && (line & 1)) line++;
                TextDrawBold(TEMPchar.text,x + m_scale * 10 + ((line & 1) * m_scale * 110 + RelPos.values[0]),
                             y + m_scale * 18 + RelPos.values[1] + m_scale * 13 * ((int)line >> 1),62595,m_scale,0);
                if (str_width(TEMPchar.text,m_scale) > 218 && !(line & 1)) line++;
                line++;
            }
        }
        lineHeight = m_scale * 13;
        textY = y + m_scale * 18 + RelPos.values[1] + ((int)(line + 1) >> 1) * lineHeight;
        TextDrawSentence(pChroItem.data[index].description,x + m_scale * 5 + RelPos.values[0],textY,m_scale * 220,lineHeight,65535,0,0,10,0,m_scale,0);
    }
}
