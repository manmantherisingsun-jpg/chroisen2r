#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/world-tags.h"
#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"
enum { ENEMY_TOWN_DESTINATIONS = 17, TRAVEL_LABEL_LENGTH = 1000 };






extern int GetHScreenSizeX(void), GetHScreenSizeY(void), GetMenuStateVal(int), GetMenuStateVal2(int);
extern unsigned GetTag(const unsigned char *,int);
extern int GetEnemyTownTelePortGold(int);
extern void DrawSmallBase(int,int,int), DrawNpcMenuTitle(int,int), DrawScrollBar(int,int,int,int,int,int);
extern void DrawUIBox24Width(struct Image24 *,int,int,int), SetTouchArea(int,int,int,int,int,int), WINESetCursorTarget(int,int,int);
extern void TextDraw_F(const char *,int,int,int,int,int,int);
extern void TextDrawSentence(const char *,int,int,int,int,int,int,int,int,int,int,int);
#ifndef C2R_PORT
extern char *strcpy(char *,const char *);
extern int sprintf(char *,const char *,...);
#endif
/* DrawEnemyTownTelePortList 0x73a00, 1144 bytes */
void DrawEnemyTownTelePortList(void) {
    int x = GetHScreenSizeX() - m_scale * 120;
    int y = GetHScreenSizeY() - m_scale * 120;
    int page = GetMenuStateVal2(2);
    char labels[ENEMY_TOWN_DESTINATIONS][TRAVEL_LABEL_LENGTH];
    int i;
    strcpy(labels[0],ppStr.text+619000);
    strcpy(labels[1],ppStr1.text+619000);
    strcpy(labels[2],ppStr2.text+619000);
    strcpy(labels[3],ppStr3.text+619000);
    strcpy(labels[4],ppStr.text+620000);
    strcpy(labels[5],ppStr1.text+620000);
    strcpy(labels[6],ppStr2.text+620000);
    strcpy(labels[7],ppStr3.text+620000);
    strcpy(labels[8],ppStr1.text+621000);
    strcpy(labels[9],ppStr2.text+621000);
    strcpy(labels[10],ppStr3.text+621000);
    strcpy(labels[11],ppStr1.text+622000);
    strcpy(labels[12],ppStr2.text+622000);
    strcpy(labels[13],ppStr3.text+622000);
    strcpy(labels[14],ppStr1.text+623000);
    strcpy(labels[15],ppStr2.text+623000);
    strcpy(labels[16],ppStr3.text+623000);
    DrawSmallBase(0,240,0);
    DrawNpcMenuTitle(1,0);
    DrawScrollBar(x+m_scale*218,y+m_scale*65,m_scale*160,9,3,page);
    for (i = 0; i < 6; i++) {
        if (GetMenuStateVal2(2)*2+i < ENEMY_TOWN_DESTINATIONS) {
            int scale = m_scale;
            int column = (i % 2)*105;
            int top = y+scale*75;
            int row = (i / 2)*50;
            int slot;
            DrawUIBox24Width(&I_Default24[9],x+m_scale*31+column*m_scale,top+row*m_scale,m_scale*75);
            SetTouchArea(x+m_scale*31+column*m_scale,y+m_scale*75+row*m_scale,m_scale*75,I_Default24[9].height,m_scale*5,i);
            slot = i+page*2;
            if (GetTag(EnemyTownTelePortTag,slot)) {
                if (GetMenuStateVal(2)-GetMenuStateVal2(2)*2 == i) {
                    sprintf(TEMPchar.text,"%s/n|03%d Glod|",labels[slot],GetEnemyTownTelePortGold(slot));
                    TextDrawSentence(TEMPchar.text,x+m_scale*68+column*m_scale+RelPos.values[0],y+m_scale*92+row*m_scale+RelPos.values[1],150,22,2,10,0,255,255,m_scale,1);
                    WINESetCursorTarget(x+m_scale*68+column*m_scale,y+m_scale*100+row*m_scale,170);
                } else {
                    TextDrawSentence(labels[slot],x+m_scale*68+column*m_scale+RelPos.values[0],y+m_scale*92+row*m_scale+RelPos.values[1],150,22,1,10,0,255,255,m_scale,1);
                }
            } else {
                if (GetMenuStateVal(2)-GetMenuStateVal2(2)*2 == i) {
                    TextDraw_F("???",x+m_scale*68+column*m_scale+RelPos.values[0],y+m_scale*88+row*m_scale+RelPos.values[1],2,10,m_scale,1);
                    WINESetCursorTarget(x+m_scale*68+column*m_scale,y+m_scale*100+row*m_scale,170);
                } else {
                    TextDraw_F("???",x+m_scale*68+column*m_scale+RelPos.values[0],y+m_scale*88+row*m_scale+RelPos.values[1],1,10,m_scale,1);
                }
            }
        }
    }
}
