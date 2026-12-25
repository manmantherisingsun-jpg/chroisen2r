#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"
enum { TELEPORT_DESTINATIONS = 7, TRAVEL_LABEL_LENGTH = 1000 };





extern unsigned char TelePortTag[];
extern int GetHScreenSizeX(void), GetHScreenSizeY(void), GetMenuStateVal(int), GetTag(unsigned char *,int), GetTelePortGold(int);
extern void DrawSmallBase(int,int,int), DrawNpcMenuTitle(int,int), DrawUIBox24Width(struct Image24 *,int,int,int);
extern void SetTouchArea(int,int,int,int,int,int), WINESetCursorTarget(int,int,int);
extern void TextDraw_F(const char *,int,int,int,int,int,int);
extern void TextDrawSentence(const char *,int,int,int,int,int,int,int,int,int,int,int);
#ifndef C2R_PORT
extern char *strcpy(char *,const char *);
extern int sprintf(char *,const char *,...);
#endif
/* DrawTelePortList 0x70c04, 924 bytes */
void DrawTelePortList(void) {
    int x = GetHScreenSizeX() - m_scale * 120;
    int y = GetHScreenSizeY() - m_scale * 120;
    char labels[TELEPORT_DESTINATIONS][TRAVEL_LABEL_LENGTH];
    int i;
    strcpy(labels[0],ppStr.rows[618]);
    strcpy(labels[1],ppStr1.rows[618]);
    strcpy(labels[2],ppStr2.rows[618]);
    strcpy(labels[3],ppStr3.rows[618]);
    strcpy(labels[4],ppStr1.rows[617]);
    strcpy(labels[5],ppStr2.rows[617]);
    strcpy(labels[6],ppStr3.rows[617]);
    DrawSmallBase(0,240,0);
    DrawNpcMenuTitle(1,0);
    for (i = 0; i < TELEPORT_DESTINATIONS; i++) {
        int scale = m_scale;
        int column = (i & 1) * 105;
        int row = (i >> 1) * 45;
        DrawUIBox24Width(&I_Default24[9],x+scale*31+column*scale,y+scale*60+row*scale,scale*75);
        SetTouchArea(x+m_scale*31+column*m_scale,y+m_scale*60+row*m_scale,m_scale*75,I_Default24[9].height,m_scale*5,i);
        if (GetTag(TelePortTag,i) || i == 0) {
            if (GetMenuStateVal(2) == i) {
                TextDraw_F(labels[i],x+m_scale*68+column*m_scale+RelPos.values[0],y+m_scale*66+row*m_scale+RelPos.values[1],2,10,m_scale,1);
                sprintf(TEMPchar.text,"%d Glod",GetTelePortGold(i));
                TextDraw_F(TEMPchar.text,x+m_scale*68+column*m_scale+RelPos.values[0],y+m_scale*80+row*m_scale+RelPos.values[1],3,10,m_scale,1);
                WINESetCursorTarget(x+m_scale*68+column*m_scale,y+m_scale*85+row*m_scale,170);
            } else {
                TextDrawSentence(labels[i],x+m_scale*68+column*m_scale+RelPos.values[0],y+m_scale*77+row*m_scale+RelPos.values[1],150,22,1,10,0,255,255,m_scale,1);
            }
        } else {
            if (GetMenuStateVal(2) == i) {
                TextDraw_F("???",x+m_scale*68+column*m_scale+RelPos.values[0],y+m_scale*73+row*m_scale+RelPos.values[1],2,10,m_scale,1);
                WINESetCursorTarget(x+m_scale*68+column*m_scale,y+m_scale*85+row*m_scale,170);
            } else {
                TextDraw_F("???",x+m_scale*68+column*m_scale+RelPos.values[0],y+m_scale*73+row*m_scale+RelPos.values[1],1,10,m_scale,1);
            }
        }
    }
}
